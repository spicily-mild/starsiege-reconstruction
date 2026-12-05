"""S11: (a) min uses to be a register candidate; (b) ebp-frame functions (local object with dtor / alloca-like array); (c) param and this vs local weight.
(c): fillers q0..q2 (60 uses), contenders: param P (nP uses) declared first vs local b (n uses). First n for b to win."""
import sys; sys.path.insert(0, '/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_c25/C')
from c25lib import *
U = lambda v, n: ' '.join('g1(%s);' % v for _ in range(n))
D = lambda v, i: 'int %s = h(%d);' % (v, i)
H = HDR + 'struct Dt { int x; ~Dt(); }; struct M { int m; virtual void v(); void f(int); };\n'
V = {}
# (a) 6 live vars with uses 1..6 but only 6 regs? no: 6 vars, 4 regs; use 8 vars with 1,2,3 uses: no pressure => 4 regs; so one var alone at a time
for n in range(1, 5): V['one%d' % n] = 'int __fastcall one%d(int t) { %s %s %s return 0; }' % (n, D('a', 100), U('a', n), 'g1(t);')
# (b) ebp frame by local object with dtor
V['dtor6'] = 'int __fastcall dtor6(int t) { Dt d; %s return 0; }' % (' '.join(D('a%d' % i, 100 + i) for i in range(6)) + ' '.join(U('a%d' % i, 3) for i in range(6)))
V['plain6'] = 'int __fastcall plain6(int t) { %s return 0; }' % (' '.join(D('a%d' % i, 100 + i) for i in range(6)) + ' '.join(U('a%d' % i, 3) for i in range(6)))
V['alloca6'] = 'int __fastcall alloca6(int t) { char buf[0x2000]; g1((int)buf); %s return 0; }' % (' '.join(D('a%d' % i, 100 + i) for i in range(6)) + ' '.join(U('a%d' % i, 3) for i in range(6)))
out, log = build('s11a', V, H)
print(log[-300:] if 'Error' in log else '')
for k in V:
    r = classify_raw(funcbytes('s11a', k)); print('%-8s' % k, ' '.join('%d:%s' % (i, v) for i, v in sorted(r.items())), out[k].splitlines()[1:3])
# (c) param / this contest
def gen(name, nP, n, kind):
    fill = ''.join(D('q%d' % i, 900 + i) for i in range(3))
    body = fill + D('b', 101) + ' '.join(U('q%d' % i, 60) for i in range(3)) + U('P', nP) if kind == 'param' else fill + D('b', 101) + ' '.join(U('q%d' % i, 60) for i in range(3)) + ' '.join('g1(m);' for _ in range(nP))
    body += U('b', n)
    if kind == 'param': return 'int __fastcall %s(int P) { %s return 0; }' % (name, body)
    return 'int __fastcall M::%s(int t) { %s return 0; }' % (name, body)
for kind in ('param', 'this'):
    cfg = {'%s_%d_%d' % (kind, 6, n): (6, n) for n in range(2, 12)}
    V3 = {k: gen(k.replace('param', 'pp').replace('this', 'tt'), a, b, kind) for k, (a, b) in cfg.items()}
    if kind == 'this': V3 = {k: v.replace('M::' + k.split('_')[0] if False else 'M::', 'M::') for k, v in V3.items()}
    # rename keys to function names used
    names = {k: k.replace('param', 'pp').replace('this', 'tt') for k in V3}
    out3, log = build('s11c_' + kind, {names[k]: v for k, v in V3.items()}, H)
    seq = ''
    for k in V3:
        try: bb = funcbytes('s11c_' + kind, names[k]) or b''
        except Exception: bb = b''
        r = classify_raw(bb); seq += 'B' if r.get(101, '?')[0] == 'R' else ('a' if r else '?')
    print(kind, 'contest (param/this uses 6 declared first vs local n=2..11):', seq)
