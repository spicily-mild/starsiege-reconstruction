#!/usr/bin/env python3
"""Gate of scripts/record_run.py, on scripts/probes/record_run_fixture_shields.md (the shields run's records block, transcribed from the
hand-written rows of 2026-11-25). Writes nothing. Three tests since 2026-11-27 (existing rows are skipped, only a contradiction refuses):
  1 the fixture as it is: its 6 records are in the tables, every cell equal (ids, found date and the token suffix of `runs` aside)
    -> 6 skipped, 0 contradictions, 0 new rows
  2 one cell changed in each record (not the key): the start is still skipped (any row at the address says the same), the other 5 are
    contradictions and each message holds both rows -> 1 skipped, 5 contradictions
  3 the key changed in each record -> 6 new rows, 0 skipped, 0 contradictions
Until 2026-11-27 this gate compared 32 fields and counted 6 refusals; the field comparison is now record_run.build's own `same` test.
usage: python3 -I scripts/probes/record_run_gate.py"""
import copy, os, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); os.chdir(ROOT); sys.path.insert(0, ROOT + '/scripts')
import record_run as R
R.token_suffix = lambda name: ''                       # the gate does not read session transcripts
recs = R.parse('scripts/probes/record_run_fixture_shields.md')
def count(rs):
    new, quirk, log, bad, skip = R.build(rs, 'shields')
    return sum(len(v) for v in new.values()) + bool(quirk) + bool(log), len(skip), bad
ok = True
n, s, bad = count(recs); t1 = (n, s, len(bad)) == (0, 6, 0); ok &= t1
print('1 fixture as it is: %d new, %d skipped, %d contradictions (want 0, 6, 0): %s' % (n, s, len(bad), 'ok' if t1 else 'FAIL'))
for b in bad: print('   ' + b[:300])
CELL = {'start': 'evidence', 'blocker': 'what_differs', 'class_run': 'left', 'workaround': 'evidence', 'quirk': 'files', 'log': 'text'}
ch = copy.deepcopy(recs)
for key, d, _ in ch: d[CELL[key]] = d[CELL[key]] + ' (changed by the gate)'
n, s, bad = count(ch); two = all('the report says' in b and 'the table has' in b for b in bad); t2 = (n, s, len(bad)) == (0, 1, 5) and two; ok &= t2
print('2 one cell changed: %d new, %d skipped, %d contradictions, both rows named: %s (want 0, 1, 5, True): %s' % (n, s, len(bad), two, 'ok' if t2 else 'FAIL'))
KEY = {'start': ('addr', '0x7ffffff0'), 'blocker': ('blocker_addr', '0x7ffffff0'), 'class_run': ('runs', 'gate 1999-01-01'), 'workaround': ('what', 'gate: no such workaround'),
       'quirk': ('text', '**Gate: no such quirk in the table, fifty characters at least.** x'), 'log': ('text', '**Gate: no such log entry, sixty characters at least are needed here.** x')}
nk = copy.deepcopy(recs)
for key, d, _ in nk: d[KEY[key][0]] = KEY[key][1]
n, s, bad = count(nk); t3 = (n, s, len(bad)) == (6, 0, 0); ok &= t3
print('3 keys changed: %d new, %d skipped, %d contradictions (want 6, 0, 0): %s' % (n, s, len(bad), 'ok' if t3 else 'FAIL'))
print('gate: %s' % ('3 of 3 tests pass' if ok else 'FAILED'))
sys.exit(0 if ok else 1)
