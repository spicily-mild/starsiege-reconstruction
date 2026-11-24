"""Splits recon/program/tools_proj/projectile_all.txt (every function written so far, one file) into the swapped parts
recon/program/code/projectile_pN.cpp and the remainder recon/program/code/projectile.cpp. A block starts at a line '// 0xADDR'
(possibly several comment lines before the code); PARTS lists the addresses of each part (contiguous in retail)."""
import re, sys
ROOT = '/home/olli/claude/transfer/linux_kit/starsiege/'
src = open(ROOT + 'recon/program/tools_proj/projectile_all.txt').read()
head_end = src.index('// 0x')
head, body = src[:head_end], src[head_end:]
parts = re.split(r'\n(?=// 0x[0-9a-f]+)', body)
blocks = {}
for b in parts:
    m = re.match(r'// 0x([0-9a-f]+)', b)
    blocks[int(m.group(1), 16)] = b.rstrip() + '\n'
PARTS = [
 (1, [0x448b18]), (2, [0x448ce8, 0x448d3c, 0x448d60]), (3, [0x449338, 0x449468, 0x449478, 0x4495e0]), (4, [0x44a4e8, 0x44a5b4]), (5, [0x44a630, 0x44a6f0]),
 (6, [0x44ba74, 0x44bb58, 0x44bb70]), (7, [0x44cbd0, 0x44cc30]), (11, [0x4497ec, 0x449968]), (12, [0x44ed00, 0x44ed2c]), (8, [0x44cf60]), (9, [0x44d030, 0x44d038, 0x44d044]),
]
used = set()
for n, addrs in PARTS:
    txt = '// Reconstruction (partial file p%d of projectile, Starsiege-only): retail 1.000 %s. See projectile.cpp and projectile_p.h.\n#include "projectile_p.h"\n\n// (arm only) inline compare, see projectile.cpp\nstatic inline bool isPositive(float f)\n{\n   return f > 0.0f;\n}\n\n' % (n, ', '.join('0x%x' % a for a in addrs))
    txt += '\n'.join(blocks[a] for a in addrs)
    open(ROOT + 'recon/program/code/projectile_p%d.cpp' % n, 'w').write(txt)
    used.update(addrs)
rest = '\n'.join(blocks[a] for a in sorted(blocks) if a not in used)
open(ROOT + 'recon/program/code/projectile.cpp', 'w').write(head + rest)
print('parts', len(PARTS), 'remainder blocks', len(blocks) - len(used))
