"""S6: effective weight of one use by context. Fillers q0..q2 (60 straight uses) take 3 regs; contenders A (declared first, 6 straight
uses at the end) and B (n uses in context KIND) are live together; one register left. For each KIND the smallest n for which B beats A
(strictly: ties go to the earlier-declared A) => weight(KIND use) ~ 6/n  (the true value lies between 6/n and 6/(n-1))."""
import sys; sys.path.insert(0, '/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_c25/C')
from c25lib import *
U = lambda v, n: ' '.join('g1(%s);' % v for _ in range(n))
KINDS = {
 'straight': lambda n: U('b', n),
 'if':       lambda n: 'if (cond(t)) { %s }' % U('b', n),
 'afterif':  lambda n: 'if (cond(t)) g1(7); %s' % U('b', n),
 'ifelse':   lambda n: 'if (cond(t)) { g1(7); } else { %s }' % U('b', n),
 'nested2':  lambda n: 'if (cond(t)) { if (cond(t+1)) { %s } }' % U('b', n),
 'loop':     lambda n: 'for (int j = 0; j < t; j++) { %s }' % U('b', n),
 'loopif':   lambda n: 'for (int j = 0; j < t; j++) { if (cond(j)) { %s } }' % U('b', n),
 'case':     lambda n: 'switch (t) { case 0: { %s break; } case 1: g1(7); break; }' % U('b', n),
 'ifelseThen': lambda n: 'if (cond(t)) { %s } else { g1(7); }' % U('b', n),
 'ifelseBoth': lambda n: 'if (cond(t)) { %s } else { %s }' % (U('b', n), U('b', n)),
 'cond':     lambda n: 'if (' + ' + '.join('b' for _ in range(n)) + ' > t) g1(7);',
 'ternary':  lambda n: 'g1(cond(t) ? ' + ' + '.join('b' for _ in range(n)) + ' : 0);',
 'andand':   lambda n: 'if (cond(t) && (' + ' + '.join('b' for _ in range(n)) + ' > 5)) g1(7);',
 'default':  lambda n: 'switch (t) { case 0: g1(7); break; default: { %s break; } }' % U('b', n),
 'while':    lambda n: 'while (cond(t)) { %s }' % U('b', n),
 'loop2':    lambda n: 'for (int j = 0; j < t; j++) { for (int k = 0; k < t; k++) { %s } }' % U('b', n),
}
NA = int(os.environ.get('NA', 6))
def gen(name, kind, n, nA=None):
    nA = nA or NA
    s = 'int __fastcall %s(int t)\n{\n' % name
    for i in range(3): s += ' int q%d = h(%d);\n' % (i, 900 + i)
    s += ' int a = h(100); int b = h(101);\n ' + ' '.join(U('q%d' % i, 60) for i in range(3)) + '\n'
    if os.environ.get('AFIRST'): s += ' ' + U('a', nA) + '\n ' + KINDS[kind](n) + '\n return 0;\n}\n'
    else: s += ' ' + KINDS[kind](n) + '\n ' + U('a', nA) + '\n return 0;\n}\n'
    return s
if __name__ == '__main__':
    NMAX = int(sys.argv[1]) if len(sys.argv) > 1 else 24
    SEL = os.environ.get('KINDS', '').split(',') if os.environ.get('KINDS') else list(KINDS)
    cfg = {'%s_%d' % (k, n): (k, n) for k in SEL for n in range(1, NMAX + 1)}
    out, log = build('s6', {nm: gen(nm, k, n) for nm, (k, n) in cfg.items()})
    for k in SEL:
        first = None; seq = ''
        for n in range(1, NMAX + 1):
            r = classify_raw(funcbytes('s6', '%s_%d' % (k, n)))
            w = r.get(101, '?')[0]; seq += 'B' if w == 'R' else 'a'
            if w == 'R' and first is None: first = n
        print('%-9s first n where B wins: %s   %s' % (k, first, seq))
