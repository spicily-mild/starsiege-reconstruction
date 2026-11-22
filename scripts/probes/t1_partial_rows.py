#!/usr/bin/env python3
"""T1 check: status rows that lie partly in swapped code (WORK_PACKAGES T1 gate: none larger than one function).

usage (repo root): python3 -I scripts/probes/t1_partial_rows.py [work/m4/all.log]
Reads the SWAP text ranges of the last passing integration relink (merged where they touch, ends rounded to a dword, as
ssdiff.py sync_relink does) and tables/match_status.csv; prints how many non-lib rows are partly covered and how many are covered
whole but not `matching`, with the first ten of each. Measured 2026-11-22 on 487 swapped files: 14,137 rows, 0 partly covered,
0 covered but not matching (the sync's split at range edges, fifteenth session, already does T1's step 2)."""
import re, csv, sys
log = sys.argv[1] if len(sys.argv) > 1 else 'work/m4/all.log'
txt = open(log, errors='replace').read()
rng = sorted((int(m.group(2), 16), (int(m.group(3), 16) + 3) & ~3) for m in re.finditer(r'SWAP (\S+): text \[0x([0-9a-f]+), 0x([0-9a-f]+)\)', txt))
mg = []
for lo, hi in rng:
    if mg and lo <= mg[-1][1]: mg[-1] = (mg[-1][0], max(mg[-1][1], hi))
    else: mg.append((lo, hi))
st = [r for r in csv.DictReader(open('tables/match_status.csv')) if r['status'] != 'lib']
part, notm = [], []
for r in st:
    a = int(r['addr'], 16); e = a + int(r['size'])
    ov = sum(max(0, min(e, hi) - max(a, lo)) for lo, hi in mg)
    if 0 < ov < e - a: part.append((r['addr'], r['size'], ov, r['status']))
    if ov == e - a and r['status'] != 'matching': notm.append((r['addr'], r['size'], r['status']))
print('rows %d, partly covered %d, covered whole but not matching %d' % (len(st), len(part), len(notm)))
for x in part[:10]: print('  partly', x)
for x in notm[:10]: print('  not matching', x)
