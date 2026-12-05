"""S11b: `this` as a candidate: member function using m (this->m) 6x (declared first, `this` is the param) vs local b (n uses). Also with this used via a copy."""
import sys; sys.path.insert(0, '/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_c25/C')
from c25lib import *
U = lambda v, n: ' '.join('g1(%s);' % v for _ in range(n))
NS = list(range(2, 13))
for flavor in ('m', 'self'):
    H = HDR + 'struct M { int m; ' + ' '.join('int tt_%d(int);' % n for n in NS) + ' };\n'
    V = {}
    for n in NS:
        fill = ''.join('int q%d = h(%d);' % (i, 900 + i) for i in range(3))
        use = U('m', 6) if flavor == 'm' else ' '.join('g1(this->m + (int)this);' for _ in range(3))
        body = fill + 'int b = h(101);' + ' '.join(U('q%d' % i, 60) for i in range(3)) + use + U('b', n)
        V['tt_%d' % n] = 'int M::tt_%d(int t) { %s return 0; }' % (n, body)
    out, log = build('s11b_' + flavor, V, H)
    print(log[-300:] if 'Error' in log else '')
    seq = ''
    for n in NS:
        r = classify_raw(funcbytes('s11b_' + flavor, 'tt_%d' % n) or b''); seq += 'B' if r.get(101, '?')[0] == 'R' else ('a' if r else '?')
    print(flavor, 'local n=2..12 wins as B:', seq)
