#!/usr/bin/env python3
"""dc03: compare retail case (case.py ORDER) with ours (work/dc03 objdis listing + range) with frame slots dropped, registers masked.
usage: cmp.py ORDER OURS_START_HEX OURS_END_HEX   (run from repo root after score.sh)"""
import sys, re, subprocess, difflib
order, a, b = sys.argv[1], int(sys.argv[2], 16), int(sys.argv[3], 16)
ret = subprocess.run(['.venv/bin/python', '-I', 'recon/program/tools_dc_skel/case.py', order], capture_output=True, text=True).stdout.splitlines()[1:]
r = [l.split(None, 1)[1].split(';')[0].strip() for l in ret if l.strip()]
o = []
for l in open('work/dc03/ours.txt'):
    m = re.match(r'\s*([0-9a-f]+)\s+(.*)', l)
    if m and a <= int(m.group(1), 16) < b: o.append(m.group(2).split(';')[0].strip())
REG = re.compile(r'\b(e?[abcd]x|e?[sd]i|[abcd][lh])\b')
def norm(x):
    if 'ebp' in x or 'esp' in x: return None
    x = re.sub(r'0x[0-9a-f]{6,}', 'ADDR', x); x = re.sub(r'(call|j\w+) .*', r'\1', x)
    return REG.sub('R', x)
R = [n for n in map(norm, r) if n]; O = [n for n in map(norm, o) if n]
# drop reg-reg movs
R = [x for x in R if x != 'mov R, R']; O = [x for x in O if x != 'mov R, R']
sm = difflib.SequenceMatcher(None, R, O, autojunk=False)
print('ratio', round(sm.ratio(), 3), len(R), len(O))
for t, i1, i2, j1, j2 in sm.get_opcodes():
    if t != 'equal': print(t, 'retail', R[i1:i2], '| ours', O[j1:j2])
