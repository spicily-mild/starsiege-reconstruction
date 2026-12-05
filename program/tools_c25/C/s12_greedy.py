"""S12: greedy-by-rank or best total? 3 heavy long-lived fillers leave ONE register. Y1 and Y2 are disjoint, X overlaps both.
X uses = xu, Y1 = Y2 = yu uses. Prints who got the register for xu = 4..14 (yu fixed)."""
import sys; sys.path.insert(0, '/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_c25/C')
from c25lib import *
U = lambda v, n: ' '.join('g1(%s);' % v for _ in range(n))
D = lambda v, i: 'int %s = h(%d);' % (v, i)
def gen(name, xu, yu):
    fill = ''.join(D('q%d' % i, 900 + i) for i in range(3))
    xa, xb = xu // 2, xu - xu // 2
    body = fill + D('y1', 101) + U('y1', yu - 2) + D('x', 102) + U('y1', 2) + U('x', xa) + D('y2', 103) + U('x', xb) + U('y2', yu) + ' '.join(U('q%d' % i, 60) for i in range(3))
    return 'int __fastcall %s(int t) { %s return 0; }' % (name, body)
YU = 6
cfg = {'x%d' % xu: xu for xu in range(4, 16)}
out, log = build('s12', {k: gen(k, xu, YU) for k, xu in cfg.items()})
print('yu=%d (y1,y2 each; X overlaps both)' % YU)
for k, xu in cfg.items():
    r = classify_raw(funcbytes('s12', k)); print('xu=%2d' % xu, 'y1:%-6s x:%-6s y2:%-6s' % (r.get(101), r.get(102), r.get(103)))
