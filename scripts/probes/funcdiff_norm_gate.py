"""Gate for the funcdiff.py -1 immediate normalisation (2026-11-30): runs the old (git HEAD) and the current funcdiff.py on the DIFF
functions of work/unplaced_gate/before.csv (tu_report rows, similarity >= 90) and prints the functions whose similarity changed.
usage: .venv/bin/python scripts/probes/funcdiff_norm_gate.py OLD_FUNCDIFF [N=80]   (OLD_FUNCDIFF: git show HEAD~:scripts/funcdiff.py saved under work/)"""
import csv, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
old, N = sys.argv[1], int(sys.argv[2]) if len(sys.argv) > 2 else 80
rows = [r for r in csv.DictReader(open(ROOT + '/work/unplaced_gate/before.csv')) if r['verdict'] == 'DIFF' and float(r['similarity']) >= 90 and r['retail_addr']]
def sim(script, r):
    o = subprocess.run([ROOT + '/.venv/bin/python', '-I', script, '%s/work/m4/%s.obj' % (ROOT, r['file']), r['symbol'], r['retail_addr'], r['retail_size']],
                       capture_output=True, text=True, cwd=ROOT).stdout
    m = re.search(r'similarity ([\d.]+)%', o); return float(m.group(1)) if m else None
chg = n = 0
for r in rows[:N]:
    a, b = sim(old, r), sim(ROOT + '/scripts/funcdiff.py', r); n += 1
    if a != b: chg += 1; print('%s %s: %s -> %s' % (r['file'], r['symbol'][:50], a, b))
print('%d functions, %d changed' % (n, chg))
