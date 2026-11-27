#!/usr/bin/env python3
# usage: make_parts.py  -> writes recon/program/code/aiManeuver_pN.cpp from the exact functions of aiManeuver.cpp (blocks start at '// 0xADDR')
import re, sys
R = '/home/olli/claude/transfer/linux_kit/starsiege/recon/program/code/'
INC = sys.argv[1] if len(sys.argv) > 1 else 'aiManeuver_p.h'
src = open(R + 'aiManeuver.cpp').read()
body = src.split('#include', 1)[1].split('\n', 1)[1]
blocks = {}
cur = None
for line in body.split('\n'):
    m = re.match(r'// 0x([0-9a-f]+)', line)
    if m:
        cur = m.group(1); blocks[cur] = []
    if cur: blocks[cur].append(line)
parts = [
 ('p1', ['425db4', '425e7c', '425eb0'], '0x425db4-0x425f7c'),
 ('p2', ['4260cc'], '0x4260cc-0x4260ec'),
 ('p3', ['4262a4'], '0x4262a4-0x426310'),
 ('p4', ['42659c', '4265e4', '426628', '426658', '4266b4'], '0x42659c-0x426710'),
 ('p5', ['429478', '4294b8'], '0x429478-0x4294e8'),
 ('p6', ['42a4b4'], '0x42a4b4-0x42a4f4'),
 ('p7', ['42af78'], '0x42af78-0x42af98'),
 ('p8', ['42b44c'], '0x42b44c-0x42b460'),
 ('p9', ['42d834'], '0x42d834-0x42d880'),
]
for name, addrs, rng in parts:
    out = ['// Reconstruction (partial file %s of aiManeuver.cpp, Starsiege-only AI pilot maneuver file). Retail 1.000 %s: exact run of %s.' % (name, rng, ', '.join('0x' + a for a in addrs)),
           '// Read aiManeuver.cpp for the file bounds, the evidence and the guessed names.', '#include "%s"' % INC, '']
    for a in addrs:
        out += [l for l in blocks[a]]
    open(R + 'aiManeuver_%s.cpp' % name, 'w').write('\n'.join(out).rstrip() + '\n')
print('ok')
