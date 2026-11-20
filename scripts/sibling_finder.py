"""Sibling finder (token saver): unstarted functions of tables/match_status.csv that have a BSim-similar function already `matching`
(from tools/bsim_similar -> work/bsim/similar.csv). A near-twin's reconstructed source is the starting point: same shape, other names/offsets.
usage: python3 -I scripts/sibling_finder.py [MIN_SIM=0.9] [--csv OUT] [--top N]"""
import csv, sys, collections
arg = lambda k, d: sys.argv[sys.argv.index(k) + 1] if k in sys.argv else d
MIN = float(sys.argv[1]) if len(sys.argv) > 1 and not sys.argv[1].startswith('--') else 0.9
st = {int(r['addr'], 16): r for r in csv.DictReader(open('tables/match_status.csv', newline='', encoding='utf-8', errors='replace'))}
best = {}
for r in csv.DictReader(open('work/bsim/similar.csv')):
    a, m, s = int(r['addr'], 16), int(r['match_addr'], 16), float(r['similarity'])
    if s < MIN or a not in st or m not in st or st[a]['status'] != 'unstarted' or st[m]['status'] != 'matching': continue
    if a not in best or s > best[a][0]: best[a] = (s, m, float(r['significance']), int(r['size']))   # Ghidra's function size: a table row can hold several functions
rows = sorted(((v[3], a) + v[:3] for a, v in best.items()), reverse=True)
tot = sum(r[0] for r in rows); print('%d unstarted functions (%d B) have a matching near-twin at similarity >= %.2f' % (len(rows), tot, MIN))
print('by size: <=64 B: %d B in %d | 65-256: %d B in %d | >256: %d B in %d' % tuple(x for lo, hi in ((0, 64), (65, 256), (257, 1 << 30)) for x in (sum(r[0] for r in rows if lo <= r[0] <= hi), sum(1 for r in rows if lo <= r[0] <= hi))))
print('by class run:'); c = collections.Counter(); [c.update({st[r[1]]['tu'][:48]: r[0]}) for r in rows]
for k, v in c.most_common(int(arg('--top', 8))): print('  %7d B  %s' % (v, k))
if '--csv' in sys.argv:
    w = csv.writer(open(arg('--csv', ''), 'w', newline='')); w.writerow('addr size tu twin_addr twin_name similarity significance'.split())
    for sz, a, s, m, sg in rows: w.writerow(['%#x' % a, sz, st[a]['tu'], '%#x' % m, st[m]['name'], s, sg])
