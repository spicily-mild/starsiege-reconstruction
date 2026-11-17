"""Compare RTTI classes of retail 1.000 (work/out1000/classes.csv) with 1.004 (tables/rtti_classes.csv).

usage: python3 -I scripts/class_diff_retail.py <out1000 dir>      (run from the repo root)
writes tables/class_diff_retail_1004.csv: class, status (retail-only|1.004-only|changed|same), size_retail,
size_1004, vslots_retail, vslots_1004 (primary vtable slot count).  Names that are not C++ identifiers
(RTTI false positives, present in both builds) are skipped."""
import sys, csv, re, os
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ok = re.compile(r'^[A-Za-z_]\w*(::[A-Za-z_]\w*)*$')
rd = lambda f: {x['name']: x for x in csv.DictReader(open(f, encoding='utf-8', errors='replace')) if ok.match(x['name']) and len(x['name']) > 2}
r, n = rd(sys.argv[1] + '/classes.csv'), rd(ROOT + '/tables/rtti_classes.csv')
slots = lambda s: [int(x) for x in re.findall(r'\((\d+)\)', s or '')][:1]
rows = []
for k in sorted(set(r) | set(n)):
    a, b = r.get(k), n.get(k)
    st = 'retail-only' if not b else '1.004-only' if not a else ('same' if (a['size'], slots(a['vtables'])) == (b['size'], slots(b['vtables'])) else 'changed')
    rows.append([k, st, a['size'] if a else '', b['size'] if b else '', (slots(a['vtables']) or [''])[0] if a else '', (slots(b['vtables']) or [''])[0] if b else ''])
with open(ROOT + '/tables/class_diff_retail_1004.csv', 'w', newline='') as fh:
    w = csv.writer(fh, lineterminator='\n'); w.writerow(['class', 'status', 'size_retail', 'size_1004', 'vslots_retail', 'vslots_1004']); w.writerows(rows)
import collections
print(collections.Counter(x[1] for x in rows))
