"""S1: cap vs number of candidates. switch of N cases, each its own local v=h(ID) used U times by g1(v). Prints registered count per N,U."""
import sys; sys.path.insert(0, '/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_c25/C')
from c25lib import *
def gen(N, U, name):
    s = 'int __fastcall %s(int t)\n{\n switch(t){\n' % name
    for k in range(N):
        s += ' case %d: { int v = h(%d); %s break; }\n' % (k, 100 + k, ' '.join('g1(v);' for _ in range(U)))
    return s + ' }\n return 0;\n}\n'
cfg = [(N, U) for U in (3, 6) for N in (4, 8, 16, 24, 28, 32, 36, 40, 60)]
funcs = {'f%d' % i: gen(N, U, 'f%d' % i) for i, (N, U) in enumerate(cfg)}
out, log = build('s1', funcs)
for i, (N, U) in enumerate(cfg):
    r = classify_raw(funcbytes("s1", "f%d" % i))
    s = ''.join('R' if v[0] == 'R' else 'S' for k, v in sorted(r.items()))
    print('N=%2d U=%d registered=%2d  %s' % (N, U, s.count('R'), s))
