"""S5: who wins a register when long-lived q (T=3, live across a switch) meets case-local x,y with large weight. q use count / position varied."""
import sys; sys.path.insert(0, '/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_c25/C')
from c25lib import *
def gen(name, qpre=0, qpost=2, xu=30, yu=20, T=3, wrap=''):
    s = 'int __fastcall %s(int t)\n{\n' % name
    for i in range(T): s += ' int q%d = h(%d);\n' % (i, 900 + i)
    s += ''.join(' '.join('g1(q%d);' % i for _ in range(qpre)) for i in range(T))
    s += ' switch(t){\n case 0: { int x = h(100); int y = h(101); %s %s break; }\n case 1: { int x = h(102); int y = h(103); %s %s break; }\n }\n' % (' '.join('g1(x);' for _ in range(xu)), ' '.join('g1(y);' for _ in range(yu)), ' '.join('g1(x);' for _ in range(xu)), ' '.join('g1(y);' for _ in range(yu)))
    s += ''.join(' '.join('g1(q%d);' % i for _ in range(qpost)) for i in range(T)) + '\n return 0;\n}\n'
    return s
cfg = {'q1': dict(qpost=1), 'q2': dict(qpost=2), 'q8': dict(qpost=8), 'q1x3': dict(qpost=1, xu=3, yu=2), 'q1pre': dict(qpre=1, qpost=0), 'q8pre': dict(qpre=8, qpost=0), 'q2both': dict(qpre=2, qpost=2), 'x50': dict(qpost=1, xu=50, yu=50), 'q1x1': dict(qpost=1, xu=1, yu=1)}
V = {k: gen(k, **v) for k, v in cfg.items()}
out, log = build('s5', V)
for k, v in cfg.items():
    r = classify_raw(funcbytes('s5', k))
    print('%-8s' % k, 'q:', ' '.join(r.get(900 + i, '-') for i in range(3)), '| x,y:', ' '.join(r.get(i, '?') for i in (100,101,102,103)))
