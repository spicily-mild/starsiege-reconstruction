# C25 weight probe, nesting contexts (key W). Wraps the use g1(v); in a chain of contexts, repeated M times, and prints weight per use as an interval.
# contexts: T=if-then, Y=then of if/else, E=else, L=while loop, S=switch case, A=after an if (join), I=inline call, D=do-while, F=for loop
# usage: ctx.py M CHAIN [CHAIN ...]    chain written inner to outer, e.g. 'TT' = use inside then inside then.
import sys, concurrent.futures as cf
sys.path.insert(0, '/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_c25/W')
import sweep
W_ = {
 'T': lambda x: 'if (cond(1)) { %s }' % x,
 'Y': lambda x: 'if (cond(1)) { %s } else g1(0);' % x,
 'E': lambda x: 'if (cond(1)) g1(0); else { %s }' % x,
 'L': lambda x: 'while (cond(1)) { %s }' % x,
 'D': lambda x: 'do { %s } while (cond(1));' % x,
 'F': lambda x: 'for (N = 0; N < 5; N++) { %s }' % x,
 'S': lambda x: 'switch (cond(1)) { case 1: %s break; case 2: g1(0); break; }' % x,
 'A': lambda x: 'if (cond(1)) g1(0); %s' % x,
 'B': lambda x: '{ %s }' % x,
}
def pat(chain, M):
    u = 'g1(v);'
    for c in chain: u = W_[c](u)
    return ''.join(u.replace('cond(1)', 'cond(%d)' % (i + 1)) for i in range(M))
def go(a):
    chain, M = a
    hi = int(M * 4 ** (chain.count('L') + chain.count('F') + chain.count('D')) * 1.3) + 30
    pr = pat(chain, M)
    lo_, hi_ = sweep.search('g1(v);' * 0 + pr, hi=hi)
    return chain, M, lo_, hi_
if __name__ == '__main__':
    M = int(sys.argv[1]); chains = sys.argv[2:]
    with cf.ThreadPoolExecutor(6) as ex:
        for chain, M, a, b in ex.map(go, [(c, M) for c in chains]):
            # weight p in [b+? ... : p > b and p < a+1 ; and p <= b+1, p >= a
            lo = max(b, a - 1 + 1e-9) if False else b; hi = a + 1
            print('%-6s M=%d  per use in (%.4f, %.4f)  [A>=%d B>%d]' % (chain, M, lo / M, hi / M, a, b), flush=True)
