# C25 tie-break probe (key W): 29 fillers of weight 5, then one case declaring a and b of EQUAL weight 5: only one gets the 30th slot.
# Result string positions: entries 0..28 fillers, then a, b (in the order of their mk() calls = declaration order).
import sys
sys.path.insert(0, '/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_c25/W')
import W
fill = ['int v = mk(1); ' + 'g1(v);' * 5] * 29
U = lambda x, n: ('g1(%s);' % x) * n
T = {
 'decl a,b; use a x5 then b x5': 'int a = mk(1); int b = mk(2); ' + U('a', 5) + U('b', 5),
 'decl a,b; use b x5 then a x5': 'int a = mk(1); int b = mk(2); ' + U('b', 5) + U('a', 5),
 'decl a,b; interleaved a,b':    'int a = mk(1); int b = mk(2); ' + (U('a', 1) + U('b', 1)) * 5,
 'decl a,b; interleaved b,a':    'int a = mk(1); int b = mk(2); ' + (U('b', 1) + U('a', 1)) * 5,
 'decl b first (order swapped)': 'int b = mk(2); int a = mk(1); ' + U('a', 5) + U('b', 5),
 'a x5, b x6 (b heavier, decl later)': 'int a = mk(1); int b = mk(2); ' + U('a', 5) + U('b', 6),
 'a x6, b x5': 'int a = mk(1); int b = mk(2); ' + U('a', 6) + U('b', 5),
 'a decl+use late (b decl first, unused-before)': 'int b = mk(2); g1(1); int a = mk(1); ' + U('a', 5) + U('b', 5),
 'a x5, b x5, a also has an unconditional x0 + ... same': 'int a = mk(1); int b = mk(2); ' + U('a', 3) + U('b', 5) + U('a', 2),
}
for k, body in T.items():
    cases = fill + [body]
    r = W.run(cases, name='tie', decl='')
    print('%-48s fillers=%s probes=%s' % (k, r[:29].count('R'), r[29:]))
