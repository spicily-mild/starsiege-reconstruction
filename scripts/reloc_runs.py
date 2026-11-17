"""Boundaries of objects from retail .reloc order. Run: .venv/bin/python scripts/reloc_runs.py [exe]
Idea: objects are contiguous and linked in address order, and .reloc lists each page's fixups object by object, so a cut address c can be an
object boundary only if, on every page, no entry >= c comes before an entry < c.  Each inversion (earlier a_i > later a_j) forbids cuts in (a_j, a_i].
Output: tables/reloc_cuts.csv (allowed cut intervals) and a comparison with tables/split_map.csv."""
import sys, csv
sys.path.insert(0, 'scripts')
import delink
exe = sys.argv[1] if len(sys.argv) > 1 else 'data/builds/Starsiege_1000_retail.exe'
pe = delink.PE(exe)
order = sorted(pe.reloc_order, key=pe.reloc_order.get)
pages = {}
for a in order: pages.setdefault(a & ~0xfff, []).append(a)
forbid = []
for pg, l in pages.items():
    m = 0
    for a in l:
        if a < m: forbid.append((a + 1, m))      # cut c in [a+1, m] separates a_j (<c) from earlier larger entry
        m = max(m, a)
forbid.sort(); merged = []
for lo, hi in forbid:
    if merged and lo <= merged[-1][1] + 1: merged[-1][1] = max(merged[-1][1], hi)
    else: merged.append([lo, hi])
LO, HI = 0x401108, 0x6a6684
print('inversions', len(forbid), 'forbidden intervals', len(merged))
# allowed gaps in game range, only between consecutive entries (a cut needs to be after some entry)
allowed = []; cur = LO
for lo, hi in merged:
    if hi < LO or lo > HI: continue
    if lo > cur: allowed.append((cur, lo - 1))
    cur = max(cur, hi + 1)
if cur < HI: allowed.append((cur, HI))
print('allowed cut regions in game code:', len(allowed))
ents = sorted(pe.relocs)
import bisect
def cut_ok(c):
    i = bisect.bisect_right(merged, [c, 1 << 40]) - 1
    return not (i >= 0 and merged[i][0] <= c <= merged[i][1])
rows = list(csv.DictReader(open('tables/split_map.csv')))
tot = ok = 0; bad = []; byconf = {}
for r in rows:
    if r['section'] != '.text': continue
    s = int(r['start'], 16)
    if not LO < s < HI: continue
    k = cut_ok(s); tot += 1; ok += k
    c = byconf.setdefault(r['confidence'], [0, 0]); c[0] += 1; c[1] += k
    if not k: bad.append(r)
print('split_map cuts consistent with .reloc order: %d / %d' % (ok, tot))
for k, (n, g) in sorted(byconf.items()): print('  %-12s %4d  consistent %4d' % (k, n, g))
with open('tables/reloc_cuts.csv', 'w', newline='') as f:
    w = csv.writer(f, lineterminator='\n'); w.writerow(['lo', 'hi', 'width'])
    for lo, hi in allowed: w.writerow([hex(lo), hex(hi), hi - lo + 1])
print('first inconsistent:', [(r['tu'], r['start'], r['confidence']) for r in bad[:8]])
big = [a for a in allowed if a[1] - a[0] > 0]
print('allowed regions with a reloc entry inside gap-free? width>=1:', len(big))
