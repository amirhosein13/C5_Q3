#!/usr/bin/env python3
"""Runs every solution in solutions.json on every test (tests/ + tests/mapping from `tps gen`),
computes a verdict per subtask and compares it with the expected verdict.
usage: tools/check_solutions.py [solution.cpp ...]   (default: all)
Verdict of a subtask: correct (all OK), time_limit (some TLE, no WA/RE), incorrect (some WA, no TLE/RE),
runtime_error, or a '+'-joined mix."""
import json, os, subprocess, sys, time, resource
from concurrent.futures import ThreadPoolExecutor
T = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TL = json.load(open(f"{T}/problem.json"))["time_limit"]
HARD = TL * 2 + 0.5
B = f"{T}/sandbox/check"; os.makedirs(B, exist_ok=True)
sols = json.load(open(f"{T}/solutions.json"))
subs = json.load(open(f"{T}/subtasks.json"))["subtasks"]
mp = {}
for line in open(f"{T}/tests/mapping"):
    s, t = line.split(); mp.setdefault(s, []).append(t)
tests = sorted({t for v in mp.values() for t in v})
names = sys.argv[1:] or list(sols)
def comp(s):
    exe = f"{B}/{s[:-4]}"
    subprocess.check_call(["g++", "-std=gnu++17", "-O2", "-static", "-I", f"{T}/grader/cpp", "-o", exe, f"{T}/grader/cpp/grader.cpp", f"{T}/solution/{s}"])
    return exe
def lim():
    resource.setrlimit(resource.RLIMIT_AS, (256 << 20, 256 << 20))
    resource.setrlimit(resource.RLIMIT_STACK, (resource.RLIM_INFINITY, resource.RLIM_INFINITY))
def run(exe, t):
    st = time.time()
    try:
        with open(f"{T}/tests/{t}.in") as fi:
            p = subprocess.run([exe], stdin=fi, capture_output=True, timeout=HARD, preexec_fn=lim)
    except subprocess.TimeoutExpired:
        return "TLE", HARD
    el = time.time() - st
    if p.returncode != 0: return "RE", el
    if el > TL: return "TLE", el
    ok = p.stdout.decode().split() == open(f"{T}/tests/{t}.out").read().split()
    return ("OK" if ok else "WA"), el
def sv(rs):
    k = {r for r in rs if r != "OK"}
    if not k: return "correct"
    m = {"WA": "incorrect", "TLE": "time_limit", "RE": "runtime_error"}
    return "+".join(sorted(m[x] for x in k))
bad = 0
par = int(os.environ.get("PAR", "3"))
for s in names:
    exe = comp(s)
    with ThreadPoolExecutor(par) as ex:
        res = dict(zip(tests, ex.map(lambda t: run(exe, t), tests)))
    info = sols[s]; base = info["verdict"]; exc = info.get("except", {})
    line = []
    for sub in sorted(subs, key=lambda x: subs[x]["index"]):
        got = sv([res[t][0] for t in mp[sub]])
        exp = exc.get(sub, "correct" if base == "model_solution" else base)
        flag = "" if got == exp else "  <-- MISMATCH (expected %s)" % exp
        bad += bool(flag)
        mt = max(res[t][1] for t in mp[sub])
        line.append(f"   {sub:9s} {got:22s} max {mt:5.2f}s{' (killed)' if mt >= HARD else ''}{flag}")
    mx = max(res.values(), key=lambda x: x[1] if x[0] != "TLE" else -1)
    print(f"{s}: max time on non-TLE tests {mx[1]:.2f}s")
    print("\n".join(line)); sys.stdout.flush()
    if os.environ.get("DETAIL"):
        for t in tests: print("     ", t, *res[t])
print("MISMATCHES:", bad)
sys.exit(1 if bad else 0)
