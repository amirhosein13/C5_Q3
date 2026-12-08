#!/usr/bin/env python3
"""Builds cms_upload/ (everything to upload by hand in the CMS admin panel) from the TPS task.
Run after `tps gen`.  usage: tools/make_cms.py"""
import json, os, re, shutil, zipfile
T = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
O = f"{T}/cms_upload"
shutil.rmtree(O, ignore_errors=True); os.makedirs(f"{O}/attachments"); os.makedirs(f"{O}/managers")
prob = json.load(open(f"{T}/problem.json")); subs = json.load(open(f"{T}/subtasks.json"))["subtasks"]
mp = {}
for line in open(f"{T}/tests/mapping"):
    s, t = line.split(); mp.setdefault(s, []).append(t)
def cname(t):  # TPS "4-07" -> CMS "04-07"
    a, b = t.split("-"); return "%02d-%s" % (int(a), b)
tests = sorted({t for v in mp.values() for t in v})
with zipfile.ZipFile(f"{O}/tests.zip", "w", zipfile.ZIP_DEFLATED) as z:
    for t in tests:
        z.write(f"{T}/tests/{t}.in", cname(t) + ".in"); z.write(f"{T}/tests/{t}.out", cname(t) + ".out")
# the same tests split into several small zips (each <= LIMIT bytes), tests in name order, .in/.out kept together
LIMIT = 6_000_000
os.makedirs(f"{O}/tests_parts")
def mkpart(k, P):
    fn = f"{O}/tests_parts/tests_part{k:02d}.zip"
    with zipfile.ZipFile(fn, "w", zipfile.ZIP_DEFLATED) as z:
        for t in P:
            z.write(f"{T}/tests/{t}.in", cname(t) + ".in"); z.write(f"{T}/tests/{t}.out", cname(t) + ".out")
    return os.path.getsize(fn)
parts, cur = [], []
for t in sorted(tests, key=cname):
    if cur and mkpart(99, cur + [t]) > LIMIT: parts.append(cur); cur = []
    cur.append(t)
if cur: parts.append(cur)
os.remove(f"{O}/tests_parts/tests_part99.zip")
for k, P in enumerate(parts, 1):
    sz = mkpart(k, P); assert sz <= LIMIT, (k, sz)
    print("tests_part%02d.zip  %5.2f MB  %d tests  %s .. %s" % (k, sz / 1e6, len(P), cname(P[0]), cname(P[-1])))
NPARTS = len(parts)
# GroupMin parameters: one group per subtask, regex over the prefix (subtask where a test is defined)
groups = []
for s in sorted(subs, key=lambda x: subs[x]["index"]):
    pre = sorted({cname(t)[:2] for t in mp[s]})
    rx = "^(" + "|".join(pre) + ")-[0-9]+$" if len(pre) > 1 else "^" + pre[0] + "-[0-9]+$"
    groups.append([subs[s]["score"], rx])
st = json.dumps(groups)
open(f"{O}/score_type.txt", "w").write(st + "\n")
json.dump({s: sorted(cname(t) for t in mp[s]) for s in mp}, open(f"{O}/expected_groups.json", "w"), indent=1)
shutil.copy(f"{T}/statement/statement-en.pdf", f"{O}/statement.pdf")
shutil.copy(f"{T}/statement/statement-fa.pdf", f"{O}/statement-fa.pdf")
for f in ["grader.cpp", "topsort.h"]: shutil.copy(f"{T}/grader/cpp/{f}", f"{O}/managers/{f}")
# attachments for contestants
pub = ["cpp/grader.cpp", "cpp/topsort.h", "cpp/topsort.cpp", "cpp/compile_cpp.sh", "cpp/run_cpp.sh"]
with zipfile.ZipFile(f"{O}/attachments/topsort.zip", "w", zipfile.ZIP_DEFLATED) as z:
    for f in pub: z.write(f"{T}/public/{f}", "topsort/" + os.path.basename(f))
    for f in sorted(os.listdir(f"{T}/public/examples")): z.write(f"{T}/public/examples/{f}", "topsort/examples/" + f)
for f in pub: shutil.copy(f"{T}/public/{f}", f"{O}/attachments/")
for f in sorted(os.listdir(f"{T}/public/examples")): shutil.copy(f"{T}/public/examples/{f}", f"{O}/attachments/sample-{f}")
shutil.copy(f"{T}/tools/verify_regex.py", f"{O}/verify_regex.py")
tl = prob["time_limit"]; ml = prob["memory_limit"]
open(f"{O}/task_settings.txt", "w").write(f"""CMS admin panel settings for task "{prob['name']}"
=====================================================
Task
  Name (short name, used in URLs)  : {prob['name']}
  Title                            : {prob['title']}
  Submission format                : {prob['name']}.%l        (contestants submit {prob['name']}.cpp)
  Score mode                       : Use the sum over subtasks of the best result for that subtask across submissions (IOI style, "max_subtask")
  Score precision                  : 0
  Feedback level                   : Restricted   (or Full if you want contestants to see per-test details)
  Tokens                           : Token mode = Disabled   (no tokens: all tests are public, IOI style full feedback)
  Max submissions / interval       : optional (e.g. 50 submissions, 1 minute between submissions)
Statements
  Language code "en"  -> statement.pdf
  Language code "fa"  -> statement-fa.pdf          (set "Primary statements" to: ["en", "fa"] or ["fa"])
Attachments
  topsort.zip  (and/or the loose files in attachments/)
Dataset
  Time limit                       : {tl} (seconds)
  Memory limit                     : {ml}   (the panel field is in MiB; CMS <=1.4 that stores bytes: {ml*1024*1024})
  Task type                        : Batch
    Compilation                    : Compilation with grader  ("Submissions are compiled with a grader")
    I/O (input / output file name) : leave BOTH EMPTY  -> stdin / stdout
    Output evaluation              : Outputs compared with white diff ("Outputs are compared using the default comparator" / white-diff)
                                     -> NO checker is needed: the answer is a unique integer.
  Managers (upload both)           : grader.cpp , topsort.h     (from managers/)
  Score type                       : GroupMin
  Score type parameters            : {st}
Testcases
  Upload tests.zip with "Add multiple testcases":
    Input template                 : *.in
    Output template                : *.out
  Expected number of testcases     : {len(tests)}
  (if the upload is too large: upload tests_parts/tests_part01.zip ... tests_part{NPARTS:02d}.zip one after another,
   each <= 6 MB, same templates; together they are exactly the same {len(tests)} tests)
  Make all testcases public        : yes (recommended; then contestants see per-subtask feedback)
""")
print("cms_upload built:", len(tests), "tests;", st)
