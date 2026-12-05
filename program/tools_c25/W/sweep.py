# C25 weight sweep (key W). Measures the weight of a probe pattern in units of one plain use (g1(v);) of a filler variable.
# 36 fillers of F plain uses each; probe A is placed FIRST (ties go to it: R iff weight >= F), probe B LAST (R iff weight > F).
# Binary search over F gives wA = max F with A registered, wB = max F with B registered: weight in (wB, wA+1) ; wA==wB+1 -> exactly wA.
# usage: sweep.py [name ...]   (patterns below; a pattern is the body after 'int v = mk(K);')
import sys, concurrent.futures as cf
sys.path.insert(0, '/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_c25/W')
import W
PRE = ('inline void inl(int x) { g1(x); g1(x); }\n')
def rep(s, n): return s * n
P = {}
for n in range(1, 7): P['plain%d' % n] = rep('g1(v);', n)
for n in range(1, 4):
    P['loop1_x%d' % n] = 'while (cond(0)) { %s }' % rep('g1(v);', n)
    P['loop2_x%d' % n] = 'while (cond(0)) { while (cond(1)) { %s } }' % rep('g1(v);', n)
    P['loop3_x%d' % n] = 'while (cond(0)) { while (cond(1)) { while (cond(2)) { %s } } }' % rep('g1(v);', n)
    P['dowhile_x%d' % n] = 'do { %s } while (cond(0));' % rep('g1(v);', n)
for n in range(1, 4):
    P['if_x%d' % n] = 'if (cond(0)) { %s }' % rep('g1(v);', n)
    P['else_x%d' % n] = 'if (cond(0)) g1(0); else { %s }' % rep('g1(v);', n)
    P['after_if_x%d' % n] = 'if (cond(0)) g1(0); %s' % rep('g1(v);', n)
    P['before_if_x%d' % n] = '%s if (cond(0)) g1(0);' % rep('g1(v);', n)
    P['ifif_x%d' % n] = 'if (cond(0)) { if (cond(1)) { %s } }' % rep('g1(v);', n)
    P['tern_x%d' % n] = 'N = cond(0) ? %s 0;' % ''.join('v + ' for _ in range(n))
    P['and_x%d' % n] = 'if (cond(0) && cond(%s)) g1(0);' % ' + '.join(['v'] * n)
    P['or_x%d' % n] = 'if (cond(0) || cond(%s)) g1(0);' % ' + '.join(['v'] * n)
    P['swcase_x%d' % n] = 'switch (cond(0)) { case 1: %s break; case 2: g1(0); break; }' % rep('g1(v);', n)
    P['arith_x%d' % n] = 'N = %s;' % ' + '.join(['v'] * n)
    P['def_x%d' % n] = rep('v = mk(5);', n) + 'g1(v);'
    P['inl_x%d' % n] = rep('inl(v);', n)
    P['hcall_x%d' % n] = rep('h(v, 0);', n)
for n in range(4, 7):
    P['if_x%d' % n] = 'if (cond(0)) { %s }' % rep('g1(v);', n)
    P['else_x%d' % n] = 'if (cond(0)) g1(0); else { %s }' % rep('g1(v);', n)
    P['after_if_x%d' % n] = 'if (cond(0)) g1(0); %s' % rep('g1(v);', n)
    P['swcase_x%d' % n] = 'switch (cond(0)) { case 1: %s break; case 2: g1(0); break; }' % rep('g1(v);', n)
for m in (1, 2, 3, 4, 6, 8, 12, 16, 24, 32, 48, 64):
    P['ifs_m%d' % m] = ''.join('if (cond(%d)) g1(v);' % i for i in range(m))
    P['ifs2_m%d' % m] = ''.join('if (cond(%d)) { g1(v); g1(v); }' % i for i in range(m))
    P['elses_m%d' % m] = ''.join('if (cond(%d)) g1(0); else g1(v);' % i for i in range(m))
    P['afters_m%d' % m] = ''.join('if (cond(%d)) g1(0); g1(v);' % i for i in range(m))
    P['ifp_m%d' % m] = 'if (cond(0)) { %s }' % ''.join('g1(v);' for i in range(m))
M = 32
def many(t): return ''.join(t.replace('@', str(i)) for i in range(M))
P['M_if'] = many('if (cond(@)) g1(v);')
P['M_ifelse_then'] = many('if (cond(@)) g1(v); else g1(0);')
P['M_ifelse_both'] = many('if (cond(@)) g1(v); else g1(v);')
P['M_else'] = many('if (cond(@)) g1(0); else g1(v);')
P['M_ifif'] = many('if (cond(@)) { if (cond(1)) g1(v); }')
P['M_ifelse_in_if'] = many('if (cond(@)) { if (cond(1)) g1(0); else g1(v); }')
P['M_elseif_in_else'] = many('if (cond(@)) g1(0); else { if (cond(1)) g1(v); }')
P['M_if_in_else_else'] = many('if (cond(@)) g1(0); else { if (cond(1)) g1(0); else g1(v); }')
P['M_ifelse_ifchain'] = many('if (cond(@)) g1(0); else if (cond(1)) g1(v);')
P['M_iffirst_chain'] = many('if (cond(@)) g1(v); else if (cond(1)) g1(0);')
P['M_if_in_loop'] = many('while (cond(@)) { if (cond(1)) g1(v); }')
P['M_else_in_loop'] = many('while (cond(@)) { if (cond(1)) g1(0); else g1(v); }')
P['M_loop_in_if'] = many('if (cond(@)) { while (cond(1)) g1(v); }')
P['M_loop'] = many('while (cond(@)) g1(v);')
P['M_for_body'] = many('for (N = 0; N < @; N++) g1(v);')
P['M_tern_then'] = many('N += cond(@) ? v : 0;')
P['M_tern_else'] = many('N += cond(@) ? 0 : v;')
P['M_and_rhs'] = many('if (cond(@) && cond(v)) g1(0);')
P['M_and_lhs'] = many('if (cond(v) && cond(@)) g1(0);')
P['M_or_rhs'] = many('if (cond(@) || cond(v)) g1(0);')
P['M_cond'] = many('if (cond(v + @)) g1(0);')
P['M_swcase1'] = many('switch (cond(@)) { case 1: g1(v); break; case 2: g1(0); break; }')
P['M_swdefault'] = many('switch (cond(@)) { case 1: g1(0); break; default: g1(v); break; }')
P['M_swcase_of3'] = many('switch (cond(@)) { case 1: g1(v); break; case 2: g1(0); break; case 3: g1(0); break; }')
P['M_swcase_nobreak'] = many('switch (cond(@)) { case 1: g1(v); case 2: g1(0); }')
P['M_hcall'] = many('h(v, @);')
P['M_hcall2'] = many('h(v, v);')
P['M_arith'] = many('N += v;')
P['M_inl'] = many('inl(v);')
P['M_defuse'] = many('v = h(v, @);')
P['M_not'] = many('g1(!v);')
P['M_ret_if'] = many('if (cond(@)) return v;')
P['M_goto'] = many('if (cond(@)) break;') + 'g1(v);'
P['addr1'] = 'g2(&v);'
P['addr1b'] = 'g1(v); g2(&v);'
def ok(F, probe, pre):
    cases = [probe] + ['g1(v);' * F] * 36 + [probe]
    r = W.run(cases, name='s_%d_%d' % (abs(hash(probe)) % 99999, F), pre=PRE + 'extern void g2(int*);\n' + pre)
    if r.startswith('COMPILEFAIL'): raise RuntimeError(r)
    return r[0], r[-1], r
def search(probe, pre='', hi=400):
    # monotone: A(F) true for F<=wA; find via binary search separately
    def bs(idx):
        lo, h = 0, hi    # lo: largest known R (0 = always, F=0 means weight>=0)
        while lo < h:
            m = (lo + h + 1) // 2
            r = ok(m, probe, pre)[idx]
            if r == 'R': lo = m
            else: h = m - 1
        return lo
    return bs(0), bs(1)
def one(name):
    # name may be 'k3:pattern' = 3 plain uses first (offset, to lift the pattern over the F>=2 floor); result printed minus the offset
    k = 0; base = name
    if ':' in name: ks, base = name.split(':', 1); k = int(ks[1:])
    try: a, b = search('g1(v);' * k + P[base]); return name, a - k, b - k
    except Exception as e: return name, 'ERR', str(e)[:60]
if __name__ == '__main__':
    names = sys.argv[1:] or list(P)
    names = [n for a in names for n in (['k%s:%s' % (a[1], a[3:])] if False else [a])]
    with cf.ThreadPoolExecutor(6) as ex:
        for name, a, b in ex.map(one, names):
            print('%-12s wA(>=)=%s wB(>)=%s   %s' % (name, a, b, P[name.split(':',1)[-1]][:70]), flush=True)
