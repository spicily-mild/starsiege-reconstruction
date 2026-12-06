"""c25_tiebreak.py - does BCC32 5.02 break a register tie by DECLARATION order (row C25 of docs/BORLAND_QUIRKS.md) or by FIRST USE?
Made 2026-12-06 (192nd run, outside-review doubt).  Prints one table (shape, locals, decl order, use order -> register of each local)
and a last line "RESULT: confirmed|refuted|partly|undecided (figures)".  confirmed = declaration order does NOT explain every row.
Method: one generated .cpp (every function a tiny test, locals va/vb/vc each initialised from its own constant h(101..103) so the
object tells which local got which of ebx/esi/edi/ebp or a stack slot), compiled with calibrate.compile_at(.., calibrate.BASE).
Shapes: straight code, inside a while loop, a call between the uses, a member function (this unused).  Each local has the same number
of uses (3), so equal weight by the C25 model (uses+1).  Patterns: 'int' = interleaved (p1 p2 .. p1 p2 .. ), 'nest' = two locals
p1 p2 p2 p2 p1 p1 (first use order and last use order differ).  Three locals: the six use orders, one declaration order.
CONTROLS: positive = a local with 5 uses against 3 must get the first register of the ranking in every shape and order;
negative = the identical source compiled a second time under another file name gives the identical table.  Also: use count of one
local varied by -1/+1 (shows where "equal weight" ends).  Loser counts: rows where a local got a stack slot or no assignment are
counted on the last line (nothing is dropped silently).
usage: python3 -I scripts/probes/c25_tiebreak.py       (scratch folder: $SS_WORK or work/t192/c25_tiebreak)
Gate/figures: see recon/notes/reports/toolfin_c25_tiebreak_2026-12-06.md"""
import sys, os, itertools
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c
SCR = os.environ.get('SS_WORK') or ROOT + '/work/t192/c25_tiebreak'
ID = {'va': 101, 'vb': 102, 'vc': 103}
HDR = 'extern void g1(int); extern int h(int); extern int cond(int);\nstruct K{int x; '
SHAPES = ['straight', 'loop', 'callbetween', 'member']

def body(shape, decl, seq):
    d = 'int ' + ','.join('%s=h(%d)' % (v, ID[v]) for v in decl) + ';'
    if shape == 'callbetween': u = ''.join('g1(%s);cond(0);' % v for v in seq)
    else: u = ''.join('g1(%s);' % v for v in seq)
    if shape == 'loop': u = 'while(cond(0)){' + u + '}'
    return d + u

def pattern(vs, pat, n=3):
    if pat == 'int': return list(vs) * n
    a, b = vs; return [a, b, b, b, a, a]          # nest, 3 uses each

def func(fid, shape, decl, seq):
    if shape == 'member': return 'void K::m%d(){%s}\n' % (fid, body(shape, decl, seq)), 'm%d' % fid
    return 'void f%d(){%s}\n' % (fid, body(shape, decl, seq)), 'f%d' % fid

def build():
    cases = []   # (kind, shape, decl, desc, seq, fid, name)
    funcs = []
    def add(kind, shape, decl, desc, seq):
        fid = len(cases); src, nm = func(fid, shape, decl, seq)
        cases.append((kind, shape, decl, desc, seq, fid, nm)); funcs.append(src)
    for sh in SHAPES:
        for decl in ('ab', 'ba'):
            for pat in ('int', 'nest'):
                for use in ('ab', 'ba'):
                    add('eq2', sh, ['v' + x for x in decl], '%s use=%s' % (pat, use), pattern(['v' + x for x in use], pat))
        for perm in itertools.permutations('abc'):
            add('eq3', sh, ['va', 'vb', 'vc'], 'int use=%s' % ''.join(perm), pattern(['v' + x for x in perm], 'int'))
        for decl in ('ab', 'ba'):
            for use in ('ab', 'ba'):
                for heavy in ('va', 'vb'):                  # positive control: the heavy local has 5 uses, the other 3
                    vs = ['v' + x for x in use]; seq = []
                    cnt = {v: (5 if v == heavy else 3) for v in vs}
                    for r in range(5):
                        for v in vs:
                            if r < cnt[v]: seq.append(v)
                    add('pos', sh, ['v' + x for x in decl], 'int use=%s heavy=%s' % (use, heavy), seq)
        for delta in (-1, 1):                               # where equal weight ends: vb has 3+delta uses, va 3
            for decl in ('ab', 'ba'):
                for use in ('ab', 'ba'):
                    vs = ['v' + x for x in use]; seq = []
                    cnt = {'va': 3, 'vb': 3 + delta}
                    for r in range(5):
                        for v in vs:
                            if r < cnt[v]: seq.append(v)
                    add('var', sh, ['v' + x for x in decl], 'int use=%s vb=%d uses' % (use, 3 + delta), seq)
    return cases, funcs

def read(obj, cases):
    pubs, segs, fix, names = c.parse_omf(obj)
    ft = {}
    for si, sn in names.items():
        if sn != '_TEXT': continue
        lst = sorted((o, n) for n, (s, o) in pubs.items() if s == si)
        for k, (off, nm) in enumerate(lst):
            end = lst[k + 1][0] if k + 1 < len(lst) else len(segs[si])
            ft[nm] = bytes(segs[si][off:end])
    regs = {0xd8: 'ebx', 0xf0: 'esi', 0xf8: 'edi', 0xe8: 'ebp'}
    out = {}
    for kind, shape, decl, desc, seq, fid, nm in cases:
        b = None
        for k, v in ft.items():
            if k.startswith('@' + nm + '$') or k.startswith('@K@' + nm + '$'): b = v
        res = {}
        if b is not None:
            for i in range(len(b) - 12):
                if b[i] == 0xb8 and b[i + 5] == 0xe8:
                    idv = int.from_bytes(b[i + 1:i + 5], 'little')
                    if 100 <= idv < 200:
                        op, m = b[i + 10], b[i + 11]
                        if op == 0x8b and m in regs: res[idv] = regs[m]
                        elif op in (0x89, 0x8b): res[idv] = 'S'
        out[fid] = {v: res.get(ID[v], '?') for v in ID if v in seq}
    return out

def compile_all(name, text):
    os.makedirs(SCR + '/code', exist_ok=True)
    p = SCR + '/code/' + name + '.cpp'; open(p, 'w').write(text)
    return c.compile_at(p, SCR + '/out_' + name, c.BASE)

def main():
    cases, funcs = build()
    meths = ''.join('void m%d();' % cs[5] for cs in cases if cs[1] == 'member')
    text = HDR + meths + '};\n' + ''.join(funcs)
    o1 = compile_all('t1', text); o2 = compile_all('t2', text)
    if not o1 or not o2:
        print('COMPILE-ERROR, see', SCR + '/out_t1/t1.log'); print('RESULT: undecided (compile error)'); return
    r1 = read(o1, cases); r2 = read(o2, cases)
    RK = ['ebx', 'esi', 'edi', 'ebp']
    # register ranking learned from the positive control with 3 locals would need more code; use the fixed order ebx<esi<edi<ebp
    # and CHECK it with the positive control (heavy local must hold the first register of those used).
    print('%-12s %-4s %-6s %-22s %s' % ('shape', 'kind', 'decl', 'order', 'assignment (+ rule columns D=decl F=first use L=last use)'))
    bad = {'S': 0, '?': 0}; fails = {'pos': 0, 'neg': 0}; expl = {'decl': 0, 'first': 0, 'last': 0}; n_eq = 0; unexpl = []
    for kind, shape, decl, desc, seq, fid, nm in cases:
        a = r1[fid]
        for v, g in a.items():
            if g in bad: bad[g] += 1
        regs = [g for g in a.values() if g in RK]
        tag = ''
        if kind in ('eq2', 'eq3'):
            vs = [v for v in decl]
            first = sorted(vs, key=lambda v: seq.index(v)); last = sorted(vs, key=lambda v: -(len(seq) - 1 - seq[::-1].index(v)))
            # a rule predicts the better (lower ebx<esi<edi<ebp) register for its earlier variable; the table row is explained by a rule when
            # the observed registers are in the rule's order for every pair
            def ok(order):
                gs = [a[v] for v in order]
                if any(g not in RK for g in gs): return None
                return all(RK.index(gs[i]) < RK.index(gs[j]) for i in range(len(gs)) for j in range(i + 1, len(gs)))
            D, F, L = ok(decl), ok(first), ok(last)
            n_eq += 1
            for k, v in (('decl', D), ('first', F), ('last', L)): expl[k] += 1 if v else 0
            tag = ' D=%s F=%s L=%s' % tuple('?' if x is None else 'y' if x else 'n' for x in (D, F, L))
            if not D: unexpl.append((shape, ''.join(x[1] for x in decl), desc))
        elif kind == 'pos':
            hv = desc.split('heavy=')[1]; other = [v for v in a if v != hv][0]
            good = a[hv] in RK and a[other] in RK and RK.index(a[hv]) < RK.index(a[other])
            fails['pos'] += 0 if good else 1; tag = ' heavy=%s first-register:%s' % (hv, 'yes' if good else 'NO')
        elif kind == 'var':
            tag = ''
        neg = 'same' if r2[fid] == a else 'DIFF'
        if neg == 'DIFF': fails['neg'] += 1
        print('%-12s %-4s %-6s %-22s %s%s rerun=%s' % (shape, kind, ''.join(x[1] for x in decl), desc, ' '.join('%s=%s' % (v, a[v]) for v in sorted(a)), tag, neg))
    npos = sum(1 for cs in cases if cs[0] == 'pos'); nneg = len(cases)
    print('CONTROL positive (heavier local holds the first register): %d of %d' % (npos - fails['pos'], npos))
    print('CONTROL negative (identical source, second compile, same assignment): %d of %d' % (nneg - fails['neg'], nneg))
    print('equal-weight rows: %d; explained by decl order %d, first use %d, last use %d' % (n_eq, expl['decl'], expl['first'], expl['last']))
    print('rows not explained by decl order: ' + (str(unexpl[:12]) if unexpl else 'none'))
    print('dropped/left out: locals on a stack slot %d, locals not found in the object %d, compile failures 0' % (bad['S'], bad['?']))
    if fails['pos'] or fails['neg']: print('RESULT: undecided (controls failed: pos %d neg %d)' % (fails['pos'], fails['neg'])); return
    if expl['decl'] == n_eq: print('RESULT: refuted (declaration order explains %d of %d equal-weight rows; first use %d, last use %d)' % (n_eq, n_eq, expl['first'], expl['last']))
    elif expl['first'] == n_eq: print('RESULT: confirmed (first use explains %d of %d, declaration order %d)' % (n_eq, n_eq, expl['decl']))
    else: print('RESULT: confirmed (declaration order explains %d of %d equal-weight rows; first use %d, last use %d; neither explains all)' % (expl['decl'], n_eq, expl['first'], expl['last']))
main()
