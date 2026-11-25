#!/usr/bin/env python3
"""Gate of scripts/record_run.py: builds the rows from scripts/probes/record_run_fixture_shields.md (the shields run's records block, transcribed
from the hand-written rows) and compares them field by field with the existing rows of function_starts_extra, blockers, class_runs, workarounds
(ids, found date and the token suffix of `runs` aside), the quirk C77 and the PROGRESS_LOG entry. Writes nothing.
usage: python3 -I scripts/probes/record_run_gate.py"""
import os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); os.chdir(ROOT); sys.path.insert(0, ROOT + '/scripts')
import record_run as R
recs = R.parse('scripts/probes/record_run_fixture_shields.md')
new, quirk, log, bad = R.build(recs, 'shields')
fields = ok = 0
def cmp(label, mine, theirs):
    global fields, ok
    for i, (a, b) in enumerate(zip(mine, theirs)):
        fields += 1; ok += a == b
        if a != b: print('DIFF %s field %d: %r != %r' % (label, i, a[:60], b[:60]))
    if len(mine) != len(theirs): print('DIFF %s: %d fields vs %d' % (label, len(mine), len(theirs))); fields += 1
old = {k: R.rows_of(p) for k, p in R.T.items()}
cmp('start', new['starts'][0], [r for r in old['starts'] if r[0] == new['starts'][0][0]][0])
cmp('blocker', new['blockers'][0], [r for r in old['blockers'] if r[0] == new['blockers'][0][0]][0])
r = [r for r in old['runs'] if R.BASE.sub('', r[2]) == R.BASE.sub('', new['runs'][0][2])][0]; cmp('class_run', [R.BASE.sub('', c) for c in new['runs'][0]], r)
w = [r for r in old['work'] if r[0] == 'W-021'][0]; cmp('workaround', new['work'][0][1:9] + [''], w[1:9] + [w[9]])   # id aside; found = today = 2026-11-25
q = [l for l in open(R.QUIRKS, encoding='utf-8') if l.startswith('| C77 |')][0].rstrip('\n'); cmp('quirk', [re.sub(r'^\| C\d+', '| C77', quirk)], [q])
L = re.sub(r'\n  +', ' ', open(R.LOG, encoding='utf-8').read()); cmp('log', [log], [l for l in L.split('\n') if l.startswith('- 52nd: **S1 class run, HUD meters part 3')])
print('gate: %d of %d fields equal; refusals on existing rows: %s' % (ok, fields, '; '.join(bad)))
sys.exit(0 if ok == fields and len(bad) == 6 else 1)
