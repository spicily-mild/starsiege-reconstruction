"""S14: cap with other layouts: 40 sequential top-level vars (disjoint live ranges), 40 simultaneously live vars (all heavy-ish), 40 in if-blocks."""
import sys; sys.path.insert(0, '/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_c25/C')
from c25lib import *
U = lambda v, n: ' '.join('g1(%s);' % v for _ in range(n))
D = lambda v, i: 'int %s = h(%d);' % (v, i)
N = 40
V = {}
V['seq'] = 'int __fastcall seq(int t) { ' + ' '.join(D('v%d' % i, 100 + i) + U('v%d' % i, 3) for i in range(N)) + ' return 0; }'
V['live'] = 'int __fastcall live(int t) { ' + ' '.join(D('v%d' % i, 100 + i) for i in range(N)) + ' '.join(U('v%d' % i, 3) for i in range(N)) + ' return 0; }'
V['ifs'] = 'int __fastcall ifs(int t) { ' + ' '.join('if (cond(t+%d)) { %s %s }' % (i, D('v%d' % i, 100 + i), U('v%d' % i, 3)) for i in range(N)) + ' return 0; }'
V['loops'] = 'int __fastcall loops(int t) { ' + ' '.join('for (int j%d = 0; j%d < t; j%d++) { %s %s }' % (i, i, i, D('v%d' % i, 100 + i), U('v%d' % i, 3)) for i in range(N)) + ' return 0; }'
out, log = build('s14', V)
print(log[-300:] if 'Error' in log else '')
for k in V:
    r = classify_raw(funcbytes('s14', k)); s = ''.join('R' if v[0] == 'R' else 'S' for _, v in sorted(r.items()))
    print('%-6s R=%d of %d  %s' % (k, s.count('R'), len(s), s))
