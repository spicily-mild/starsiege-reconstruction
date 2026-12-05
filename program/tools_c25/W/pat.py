# C25 weight probe: arbitrary pattern templates (key W). usage: pat.py M 'template with @ for the repeat index and cond(@)' ...
# prints the per-use weight interval of v (repeated M times).
import sys, concurrent.futures as cf
sys.path.insert(0, '/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_c25/W')
import sweep
def go(a):
    t, M, hi = a
    pr = ''.join(t.replace('@', str(i)) for i in range(M))
    uses = t.count('v')  # rough: number of 'v' tokens per repeat (templates must not use the letter v elsewhere)
    A, B = sweep.search(pr, hi=hi)
    return t, M, A, B, uses
if __name__ == '__main__':
    M = int(sys.argv[1]); hi = int(sys.argv[2]); ts = sys.argv[3:]
    with cf.ThreadPoolExecutor(6) as ex:
        for t, M, a, b, u in ex.map(go, [(t, M, hi) for t in ts]):
            print('per repeat in (%.3f, %.3f)  [A>=%d B>%d]  %s' % (b / M, (a + 1) / M, a, b, t), flush=True)
