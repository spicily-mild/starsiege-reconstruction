"""Where the confirmed twin matches sit in retail order, for integration (STATUS Next 2).

usage: python3 -I scripts/twin_runs.py [--all]
A run = consecutive retail functions (tables/match_status.csv order) that are all twin SAME-SHAPE (last row per
address in work/twins/results.csv). For each run: its bytes, the status of the function before and after, and the tu
of the neighbours. A run touching a 'matching' neighbour can extend that swapped file (or its partial file); a run
between two unstarted functions needs a new partial file of its own. Made 2026-11-20.
"""
import csv, sys
last = {}
for r in csv.DictReader(open('work/twins/results.csv')):
    last[int(r['addr'], 16)] = r
same = {a: r for a, r in last.items() if r['verdict'] == 'SAME-SHAPE'}
rows = list(csv.DictReader(open('tables/match_status.csv')))
rows.sort(key=lambda r: int(r['addr'], 16))
idx = {int(r['addr'], 16): i for i, r in enumerate(rows)}
missing = [hex(a) for a in same if a not in idx]
runs, i = [], 0
while i < len(rows):
    if int(rows[i]['addr'], 16) in same:
        j = i
        while j + 1 < len(rows) and int(rows[j + 1]['addr'], 16) in same:
            j += 1
        runs.append((i, j)); i = j + 1
    else:
        i += 1
def nb(k):
    if 0 <= k < len(rows):
        r = rows[k]; return f"{r['status'][:5]}:{(r['tu'] or '-')[:22]}"
    return '-'
out = []
for i, j in runs:
    b = sum(int(rows[k]['size']) for k in range(i, j + 1))
    st = {rows[k]['status'] for k in range(i, j + 1)}
    out.append((b, rows[i]['addr'], j - i + 1, '/'.join(sorted(st)), nb(i - 1), nb(j + 1), same[int(rows[i]['addr'], 16)]['guessed_name'][:30]))
out.sort(key=lambda t: -t[0])
adj = [o for o in out if o[4].startswith('match') or o[5].startswith('match')]
print(f"{len(same)} SAME-SHAPE, {len(missing)} not in the status table; {len(out)} runs, {sum(o[0] for o in out)} B; "
      f"{len(adj)} runs ({sum(o[0] for o in adj)} B) touch a matching function")
print(f"{'bytes':>6} {'first':>9} {'n':>3} {'status':12} {'before':30} {'after':30} name")
for o in (out if '--all' in sys.argv else out[:25]):
    print(f"{o[0]:6} {o[1]:>9} {o[2]:3} {o[3]:12} {o[4]:30} {o[5]:30} {o[6]}")
if missing: print('not in table:', ' '.join(missing[:20]))
