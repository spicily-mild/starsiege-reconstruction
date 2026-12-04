#!/usr/bin/env python3
"""dc_skel 2026-12-03: splits the stub cases of datCC/ into <= 6 batches of about 5 KB (retail bytes), source order, the vehicle twins newTank/newDrone/newFlyer in ONE batch.
usage (repo root): python3 -I recon/program/tools_dc_skel/batches.py"""
import csv, glob, re
rows = {}
for r in csv.reader(open('recon/notes/datplug_cases_2026-12-03.csv')):
    if r[2].isdigit(): rows[int(r[2])] = r
stubs = []
for f in sorted(glob.glob('recon/program/code/datCC/*.inc')):
    if open(f).readline().startswith('// stub:'):
        o = int(re.match(r'.*/(\d+)_', f).group(1)); stubs.append(o)
fam = [o for o in stubs if rows[o][1] in ('newDrone', 'newTank', 'newFlyer')]
rest = [o for o in stubs if o not in fam]
tot = sum(int(rows[o][4]) for o in stubs)
print(len(stubs), 'stubs', tot, 'B', file=__import__('sys').stderr)
target = (tot - sum(int(rows[o][4]) for o in fam)) / 5.0 * 1.12
B = [fam[:]]; cur = sum(int(rows[o][4]) for o in fam); bi = 0
out = [[o for o in fam]]; sizes = [cur]
cur_list = []; cur_sz = 0
for o in rest:
    s = int(rows[o][4])
    if cur_sz + s > target and cur_list and len(out) < 6:
        out.append(cur_list); sizes.append(cur_sz); cur_list = []; cur_sz = 0
    cur_list.append(o); cur_sz += s
out.append(cur_list); sizes.append(cur_sz)
for i, (b, sz) in enumerate(zip(out, sizes)):
    print('dc%02d %d' % (i + 1, sz))
    print('; '.join('order %d id %s %s at %s (%s B)' % (o, rows[o][0].replace(',', '/'), rows[o][1], rows[o][3], rows[o][4]) for o in sorted(b)))
