"""S2: what the 30-cap is made of. Variants of the 40-case switch (each case: its own local v=h(ID) used U times).
A params: 0..4 extra int params used 3x each. B rank: last 5 cases use U=10 (do they displace early ones?).
C type: v declared char/short/void*/int*. D frame: local array (ebp frame) / address-taken int. E: unused-ish vars declared at top (live across)."""
import sys; sys.path.insert(0, '/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_c25/C')
from c25lib import *
def gen(name, N=40, U=3, uses=None, ty='int', params=0, pre='', post='return 0;', extra=''):
    ps = ''.join(', int p%d' % i for i in range(params))
    s = 'int __fastcall %s(int t%s)\n{\n%s switch(t){\n' % (name, ps, pre)
    for k in range(N):
        u = uses(k) if uses else U
        conv = 'h' if ty == 'int' else '(%s)h' % ty
        s += ' case %d: { %s v = %s(%d); %s break; }\n' % (k, ty, conv, 100 + k, ' '.join('g1((int)v);' for _ in range(u)))
    pu = ' '.join('g1(p%d);' % i for i in range(params))
    return s + ' }\n %s %s\n}\n' % (pu, post)
V = {}
V['base'] = gen('base')
for p in (1, 2, 3, 4): V['par%d' % p] = gen('par%d' % p, params=p)
V['lastHi'] = gen('lastHi', uses=lambda k: 10 if k >= 35 else 3)
V['firstHi'] = gen('firstHi', uses=lambda k: 10 if k < 5 else 3)
V['lastLo'] = gen('lastLo', uses=lambda k: 1 if k >= 35 else 3)
for t in ('char', 'short', 'void*', 'int*', 'unsigned char'): V['ty_' + t.replace('*', 'P').replace(' ', '_')] = gen('ty_' + t.replace('*', 'P').replace(' ', '_'), ty=t)
V['arr'] = gen('arr', pre='char buf[16]; g1((int)buf);')
V['addr'] = gen('addr', pre='int z = 0; g1((int)&z);')
V['top5'] = gen('top5', pre=''.join('int q%d = h(%d); ' % (i, 900 + i) for i in range(5)), post='g1(q0);g1(q1);g1(q2);g1(q3);g1(q4); return 0;')
V['top5hi'] = gen('top5hi', pre=''.join('int q%d = h(%d); ' % (i, 900 + i) for i in range(5)), post=''.join('g1(q%d);' % i for i in range(5)) * 4 + 'return 0;')
out, log = build('s2', V)
print(log[-300:] if 'Error' in log else '')
for n in V:
    r = classify_raw(funcbytes('s2', n))
    cs = ''.join('R' if v[0] == 'R' else 'S' for k, v in sorted(r.items()) if k < 900)
    top = ''.join('R' if v[0] == 'R' else 'S' for k, v in sorted(r.items()) if k >= 900)
    print('%-10s cases R=%2d %s  top=%s' % (n, cs.count('R'), cs, top))
