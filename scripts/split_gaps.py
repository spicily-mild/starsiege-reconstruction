"""Split map stage B: cut the `unknown` gaps of tables/split_map.csv into class-based ranges.

usage: python3 -I scripts/split_gaps.py <out1000 dir>        (run after scripts/split_text.py; repo root)
reads  tables/split_map.csv, tables/function_names_retail.csv, tables/starsiege_only_classes.csv,
       <out1000>/functions.csv, calls.csv, datarefs.csv
rewrites tables/split_map.csv and tables/link_order.txt (anchored and lib rows are kept as they are).

Method (labels are guesses, not source file names):
  1. Every function that carries a class (carried 1.004 name, or its own slot in a retail-RTTI vtable) gets that class.
  2. Within a gap, consecutive classified functions with the same class form one run; where the class changes, the cut
     goes at the position with the fewest *local* calls (callee with <= 15 callers) crossing it, window 8 functions.
  3. Adjacent runs are merged back when >= 3 local calls cross the cut in a 16-function window (same TU is likely).
  4. Functions before the first / after the last classified function of a gap stay `unknown` (no evidence).
Measured on the anchored (known-file) part of the retail exe, treating the files as unknown (see docs/SPLIT_MAP.md):
  segments pure (one source file) 97%; true file switches that fall on a cut 92%; merge rule recovers 40/132
  over-split boundaries and wrongly merges 2/56 true file switches.
Rows: tu `class:A` or `class:A+B`, kind `game` (class listed in starsiege_only_classes.csv) else `engine`,
confidence `class-run` (one class) or `class-merged`."""
import sys, os, csv, bisect, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
o = sys.argv[1]
rd = lambda f: list(csv.DictReader(open(f, encoding='latin-1')))
fs = [(int(r['start'], 16), int(r['size'])) for r in rd(o + '/functions.csv')]
st = [a for a, _ in fs]; idx = {a: i for i, a in enumerate(st)}; n = len(st)
calls = []; fanin = collections.Counter()
for r in rd(o + '/calls.csv'):
    a, b = idx.get(int(r['caller'], 16)), idx.get(int(r['callee'], 16))
    if a is not None and b is not None and a != b: calls.append((a, b)); fanin[b] += 1
byfn = collections.defaultdict(list)
for a, b in calls:
    if fanin[b] <= 15: byfn[a].append(b); byfn[b].append(a)
def cut(i, W):   # local calls crossing the boundary between function i-1 and i
    return sum(1 for x in range(max(0, i - W), i) for y in byfn.get(x, ()) if i <= y < i + W)
cls = {}
for r in rd(ROOT + '/tables/function_names_retail.csv'):
    c = (r['best_name'].split('::')[0] if '::' in r['best_name'] else '') or \
        (r['retail_vtable'].split('#')[0].split(';')[0] if r['retail_vtable'] else '')
    if c: cls[idx[int(r['addr'], 16)]] = c
only = {r['class'] for r in rd(ROOT + '/tables/starsiege_only_classes.csv')}

def segment(lo, hi):
    lab = [i for i in range(lo, hi) if i in cls]
    if not lab: return []
    cuts = [lab[0]]
    for p, q in zip(lab, lab[1:]):
        if cls[p] != cls[q]: cuts.append(min(range(p + 1, q + 1), key=lambda i: (cut(i, 8), -i)))
    cuts.append(lab[-1] + 1)
    segs = [[a, b, [cls[next(i for i in range(a, b) if i in cls)]]] for a, b in zip(cuts, cuts[1:])]
    out = [segs[0]]                       # merge rule
    for s in segs[1:]:
        if cut(s[0], 16) >= 3 and s[0] == out[-1][1]: out[-1][1] = s[1]; out[-1][2] += [c for c in s[2] if c not in out[-1][2]]
        else: out.append(s)
    return out

old = rd(ROOT + '/tables/split_map.csv')
new = []; stat = collections.Counter()
for r in old:
    s, e = int(r['start'], 16), int(r['end'], 16)
    if r['kind'] != 'unknown' or not r['tu'].startswith('?gap'): new.append(r); continue
    lo, hi = bisect.bisect_left(st, s), bisect.bisect_left(st, e)
    segs = segment(lo, hi); pos = s
    def row(tu, a, b, kind, conf, note): return {'tu': tu, 'section': '.text', 'start': hex(a), 'end': hex(b), 'kind': kind, 'confidence': conf, 'note': note}
    for a, b, names in segs:
        sa, sb = st[a], (st[b] if b < n else e)
        if sa > pos: new.append(row('?gap', pos, sa, 'unknown', 'none', 'no class evidence (before/between runs); inside %s' % r['tu']))
        kind = 'game' if any(c in only for c in names) else 'engine'
        new.append(row('class:' + '+'.join(names), sa, sb, kind, 'class-run' if len(names) == 1 else 'class-merged', '%d functions' % (b - a)))
        pos = sb
    if pos < e: new.append(row('?gap', pos, e, 'unknown', 'none', 'no class evidence after the last run; inside %s' % r['tu']))
new.sort(key=lambda r: int(r['start'], 16))
chk = [(int(r['start'], 16), int(r['end'], 16)) for r in new]
assert all(chk[i][1] == chk[i + 1][0] for i in range(len(chk) - 1)), 'overlap or hole'
with open(ROOT + '/tables/split_map.csv', 'w', newline='') as fh:
    w = csv.DictWriter(fh, fieldnames=['tu', 'section', 'start', 'end', 'kind', 'confidence', 'note'], lineterminator='\n'); w.writeheader(); w.writerows(new)
with open(ROOT + '/tables/link_order.txt', 'w') as fh:
    for r in new: fh.write('%s  %s-%s  %s\n' % (r['tu'], r['start'], r['end'], r['kind']))
by = collections.Counter(); cf = collections.Counter()
for r in new:
    L = int(r['end'], 16) - int(r['start'], 16); by[r['kind']] += L; cf[r['confidence']] += L
tot = sum(by.values())
print('%d ranges; bytes by kind: ' % len(new) + ', '.join('%s %d (%.1f%%)' % (k, v, 100 * v / tot) for k, v in by.most_common()))
print('by confidence: ' + ', '.join('%s %.1f%%' % (k, 100 * v / tot) for k, v in cf.most_common()))
