"""S4: a candidate inside the cap is spilled when 4 higher-ranked candidates are live over it. T top-level vars (live across the
whole function, weight high) + switch cases, each with x (ux uses) and y (uy uses) live together. Who gets the remaining registers?"""
import sys; sys.path.insert(0, '/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_c25/C')
from c25lib import *
def gen(name, T=3, topuse=8, cases=((5,3),(3,5),(4,4),(5,6)), loop=False, extra=''):
    s = 'int __fastcall %s(int t)\n{\n' % name
    for i in range(T): s += ' int q%d = h(%d);\n' % (i, 900 + i)
    s += ' switch(t){\n'
    for k, (ux, uy) in enumerate(cases):
        s += ' case %d: { int x = h(%d); int y = h(%d); %s %s break; }\n' % (k, 100 + 2*k, 101 + 2*k, ' '.join('g1(x);' for _ in range(ux)), ' '.join('g1(y);' for _ in range(uy)))
    s += ' }\n' + ''.join(' '.join('g1(q%d);' % i for _ in range(topuse)) for i in range(T)) + '\n return 0;\n}\n'
    return s
cfg = {'T0': dict(T=0), 'T2': dict(T=2), 'T3': dict(T=3), 'T4': dict(T=4), 'T3lowtop': dict(T=3, topuse=2), 'T3hightop': dict(T=3, topuse=30), 'T2_3': dict(T=2, cases=((5,3),(3,5),(4,4),(5,6)))}
V = {k: gen(k, **v) for k, v in cfg.items()}
out, log = build('s4', V)
for k, v in cfg.items():
    r = classify_raw(funcbytes('s4', k))
    cs = v.get('cases', ((5,3),(3,5),(4,4),(5,6)))
    print('%-10s' % k, 'q:', ' '.join(r.get(900 + i, '-') for i in range(v['T'])), '| ', '  '.join('x%d:%s y%d:%s' % (ux, r.get(100 + 2*j, '?'), uy, r.get(101 + 2*j, '?')) for j, (ux, uy) in enumerate(cs)))
