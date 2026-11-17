"""Compile-coverage probe (plan §9 step 3): compile the Tribes TUs with the most verified functions using the calibrated flags, and
classify the first error of each failure.

usage: .venv/bin/python scripts/compile_coverage.py [N=72] [-j 4]     -> work/cov/<set>/*.obj|log, tables/compile_coverage.csv, summary
Candidates = the N .cpp TUs with the most usable verified functions (same ranking as calibrate.py's probe; .h entries skipped)."""
import sys, os, re, csv, collections
from concurrent.futures import ThreadPoolExecutor
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c
N = int(next((a for a in sys.argv[1:] if a.isdigit()), 72)); J = int(sys.argv[sys.argv.index('-j') + 1]) if '-j' in sys.argv else 4
c.WORK = ROOT + '/work/cov'
allt = c.load_targets([], 50, 10**9, False)
cnt = collections.Counter(t['file'].split('darkstar/', 1)[-1] for t in allt)
cand = [f for f, _ in cnt.most_common() if f.lower().endswith('.cpp')][:N]   # headers (inline code credited to a .h) can't compile alone
with ThreadPoolExecutor(J) as ex: objs = list(ex.map(lambda tu: c.compile_tu('cov', c.SETS['base'], tu), cand))
rows = []; cls = collections.Counter()
for tu, obj in zip(cand, objs):
    log = open('%s/cov/%s.log' % (c.WORK, os.path.basename(tu)[:-4])).read()
    errs = [l for l in log.splitlines() if l.startswith(('Error', 'Fatal'))]
    first = re.sub(r'^(Error|Fatal) [^:]*?\d+: ', '', errs[0]) if errs else ('' if obj else 'no object, no error line')
    kind = 'OK' if obj else re.sub(r"'[^']*'", 'X', first)[:70]
    cls[kind] += 1
    rows.append([tu, cnt[tu], 'ok' if obj else 'fail', len(errs), first[:160]])
os.makedirs(ROOT + '/tables', exist_ok=True)
with open(ROOT + '/tables/compile_coverage.csv', 'w', newline='') as fh:
    w = csv.writer(fh, lineterminator='\n'); w.writerow(['tu', 'verified_funcs', 'status', 'errors', 'first_error']); w.writerows(rows)
print('compiled %d of %d' % (sum(1 for r in rows if r[2] == 'ok'), len(rows)))
for k, n in cls.most_common(25): print('%4d  %s' % (n, k))
