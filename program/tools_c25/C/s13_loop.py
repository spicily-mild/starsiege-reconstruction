"""S13: code shape of a loop pointer p that is (a) a spilled candidate (4 heavier live-across vars), (b) a non-candidate (address taken)."""
import sys; sys.path.insert(0, '/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_c25/C')
from c25lib import *
H = HDR + 'struct N { N *next; int a, b; };\n'
U = lambda v, n: ' '.join('g1(%s);' % v for _ in range(n))
fill = ''.join('int q%d = h(%d);' % (i, 900 + i) for i in range(4))
fu = ' '.join(U('q%d' % i, 30) for i in range(4))
V = {}
V['spilled'] = 'int __fastcall spilled(N *head) { %s N *p = head; while (p) { g1(p->a); g1(p->b); p = p->next; } %s return 0; }' % (fill, fu)
V['plain'] = 'int __fastcall plain(N *head) { %s N *p = head; g2((int)&p, 0); while (p) { g1(p->a); g1(p->b); p = p->next; } %s return 0; }' % (fill, fu)
V['spilled5'] = 'int __fastcall spilled5(N *head) { %s for (N *p = head; p; p = p->next) { g1(p->a); g1(p->b); } %s return 0; }' % (fill, fu)
out, log = build('s13', V, H)
print(log[-300:] if 'Error' in log else '')
for k in V:
    print('==', k); L = out[k].splitlines(); print('\n'.join(L[5:36]))
