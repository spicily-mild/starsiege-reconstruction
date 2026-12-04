#!/usr/bin/env python3
"""Makes recon/program/code/DatPlugin_cc.cpp and the stub .inc files of datCC/ (cc_skel, 2026-12-03).
usage (repo root): python3 -I recon/program/tools_dc_skel/gen_skel.py [--force]
Existing .inc files are NEVER overwritten (written bodies stay); --force only rewrites DatPlugin_cc.cpp's case list (always rewritten).
Source: recon/notes/datplug_cases_2026-12-03.csv (source_order, start, bytes) and the addCommand(id,"name") calls of DatPlugin_p1.cpp."""
import csv, os, re
R = os.path.dirname(os.path.abspath(__file__)) + '/../../'
names = {int(i, 0): n for i, n in re.findall(r'addCommand\((0x[0-9a-fA-F]+|\d+), "([^"]+)"', open(R + 'program/code/DatPlugin_p1.cpp').read())}
rows = list(csv.DictReader(open(R + 'notes/datplug_cases_2026-12-03.csv')))
k = list(rows[0].keys())
rows.sort(key=lambda r: int(r[k[2]]))
D = R + 'program/code/datCC/'
os.makedirs(D, exist_ok=True)
body = []
for r in rows:
    o = int(r[k[2]]); ids = [int(x) for x in r[k[0]].split(',')]
    nm = re.sub(r'\W', '_', names[ids[0]])
    fn = '%03d_%s.inc' % (o, nm)
    if not os.path.exists(D + fn):
        open(D + fn, 'w').write('// stub: order %03d, retail %s, %s B\nbreak;\n' % (o, r[k[3]], r[k[4]]))
    labs = ''.join('      case %d:\n' % i for i in ids)
    body.append('      // order %03d: %s (ids %s) retail %s, %s B\n%s#include "code/datCC/%s"\n' % (
        o, names[ids[0]], r[k[0]], r[k[3]], r[k[4]], labs, fn))
head = open(R + 'program/tools_dc_skel/head.txt').read()
open(R + 'program/code/DatPlugin_cc.cpp', 'w').write(head.replace('@CASES@', ''.join(body)))
