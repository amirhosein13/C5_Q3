#!/usr/bin/env python3
"""Checks that every GroupMin regex in score_type.txt selects exactly the intended testcases of tests.zip.
usage: python3 verify_regex.py   (run inside cms_upload/)"""
import json, re, sys, zipfile, os
D = os.path.dirname(os.path.abspath(__file__))
groups = json.load(open(f"{D}/score_type.txt"))
exp = json.load(open(f"{D}/expected_groups.json"))
names = zipfile.ZipFile(f"{D}/tests.zip").namelist()
ins = sorted(n[:-3] for n in names if n.endswith(".in")); outs = sorted(n[:-4] for n in names if n.endswith(".out"))
ok = ins == outs and len(names) == 2 * len(ins)
print("tests.zip: %d inputs, %d outputs, paired: %s" % (len(ins), len(outs), ins == outs))
order = sorted(exp, key=lambda s: (s != "samples", s))
assert len(order) == len(groups), "number of groups differs from number of subtasks"
tot = 0
for (score, rx), sub in zip(groups, order):
    for f in (re.match, re.search, re.fullmatch):  # anchored regex: all CMS versions agree
        sel = sorted(n for n in ins if f(rx, n))
        good = sel == sorted(exp[sub]); ok &= good
    tot += score
    print("%-9s score %3d  regex %-26s -> %3d tests  %s" % (sub, score, rx, len(sel), "OK" if good else "MISMATCH"))
print("total score:", tot); ok &= tot == 100
print("ALL OK" if ok else "PROBLEMS FOUND"); sys.exit(0 if ok else 1)
