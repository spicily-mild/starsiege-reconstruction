"""Gate for the funcdiff.py padding fix (2026-12-03: never strip a fixup byte at a function's end; retail stripped only down to the
compiled length). Runs the old copy and the current funcdiff.py on the DIFF rows and every k-th EXACT row of work/unplaced_gate/before.csv
(tu_report rows with a retail address) and prints each function whose similarity or identical-verdict changed, then the counts.
usage: .venv/bin/python -I scripts/probes/funcdiff_pad_gate.py OLD_FUNCDIFF [N_EXACT=2000] [N_DIFF=all]"""
import csv, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
old = sys.argv[1]; NE = int(sys.argv[2]) if len(sys.argv) > 2 else 2000; ND = int(sys.argv[3]) if len(sys.argv) > 3 else 10**9
rows = [r for r in csv.DictReader(open(ROOT + '/work/unplaced_gate/before.csv')) if r['retail_addr'] and r['retail_size']
        and os.path.exists('%s/work/m4/%s.obj' % (ROOT, r['file']))]
ex = [r for r in rows if r['verdict'] == 'EXACT']; ex = ex[::max(1, len(ex) // NE)][:NE]
df = [r for r in rows if r['verdict'] == 'DIFF'][:ND]
def run(script, r):
    o = subprocess.run([ROOT + '/.venv/bin/python', '-I', script, '%s/work/m4/%s.obj' % (ROOT, r['file']), r['symbol'], r['retail_addr'],
                        r['retail_size']], capture_output=True, text=True, cwd=ROOT).stdout
    m = re.search(r'similarity ([\d.]+)%', o); return (float(m.group(1)) if m else None, 'identical' in o)
def both(r): return r, run(old, r), run(ROOT + '/scripts/funcdiff.py', r)
cnt = {}
with ThreadPoolExecutor(12) as tp:
    for r, a, b in tp.map(both, ex + df):
        k = (r['verdict'], 'same' if a == b else 'up' if (b[0] or 0) > (a[0] or 0) or (b[1] and not a[1]) else 'DOWN')
        cnt[k] = cnt.get(k, 0) + 1
        if a != b: print('%s %s %s %s: %s -> %s' % (k[1], r['verdict'], r['file'], r['symbol'][:50], a, b))
print(sorted(cnt.items()))
