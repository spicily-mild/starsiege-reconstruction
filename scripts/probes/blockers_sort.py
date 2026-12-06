#!/usr/bin/env python3
"""Sort the open rows of tables/blockers.csv with fewer than two rounds into STALE / SPELL / PLACE / OTHER (186th, 2026-12-05).

usage (repo root): python3 -I scripts/probes/blockers_sort.py [--max-rounds N]   (default 2: rows whose rounds_spent starts with 0 or 1)
STALE: the text says RESOLVED/DONE, or the blocker function's status in tables/match_status.csv is matching (only as fresh as the last
full check). PLACE: the text names a link or data cause (literals, contiguous, pin, relink, layout, UNRESOLVED, _DATA, vtable, not
written). SPELL: the text names a code difference (register, spill, reload, thread, a percentage) and the function is not matching.
OTHER: none of these. Rows whose rounds_spent has no leading number are left out (counted on the last line).
Keyword sorting is a first cut: the lead reads every SPELL row before it becomes an agent item (no gate is claimed for the keywords).
"""
import csv, re, sys
MAXR = int(sys.argv[sys.argv.index('--max-rounds') + 1]) if '--max-rounds' in sys.argv else 2
ms = {}
for r in csv.DictReader(open('tables/match_status.csv', newline='', encoding='utf-8', errors='replace')):
    ms[int(r['addr'], 16)] = r
rows = list(csv.DictReader(open('tables/blockers.csv', newline='', encoding='utf-8')))
left_out = 0
out = []
for r in rows:
    m = re.match(r'\s*(\d+)', r['rounds_spent'] or '')
    if not m:
        left_out += 1; continue
    if int(m.group(1)) >= MAXR: continue
    t = (r['what_differs'] or '') + ' ' + (r['blocker'] or '') + ' ' + r['file']
    a = re.match(r'0x([0-9a-fA-F]+)', r['blocker_addr'] or '')
    st = ms.get(int(a.group(1), 16)) if a else None
    status = (st['status'] + ' ' + st['size'] + 'B') if st else '?'
    b = re.match(r'\d+', r['exact_bytes_waiting'] or ''); b = int(b.group()) if b else 0
    if re.search(r'RESOLVED|DONE', t) or (st and st['status'] == 'matching'):
        k = 'STALE'
    elif re.search(r'literal|contiguous|\bpin|relink|layout|UNRESOLVED|_DATA|vtable|not written|nothing to write|not linked|data, not code|short of a part', t, re.I):
        k = 'PLACE'
    elif re.search(r'register|spill|reload|thread|\d+(\.\d+)?%|zero-register|C25|C117', t, re.I):
        k = 'SPELL'
    else:
        k = 'OTHER'
    out.append((k, b, r['file'][:38], r['blocker_addr'][:10], status, (r['what_differs'] or '')[:90]))
order = {'SPELL': 0, 'OTHER': 1, 'PLACE': 2, 'STALE': 3}
out.sort(key=lambda x: (order[x[0]], -x[1]))
for k, b, f, a, s, w in out:
    print(f'{k:5} {b:5} {f:38} {a:10} {s:16} {w}')
from collections import defaultdict
tot = defaultdict(lambda: [0, 0])
for k, b, *_ in out: tot[k][0] += 1; tot[k][1] += b
print(' | '.join(f'{k} {n} rows {b} B' for k, (n, b) in sorted(tot.items(), key=lambda x: order[x[0]])),
      f'| left out (no leading round count): {left_out} rows')
