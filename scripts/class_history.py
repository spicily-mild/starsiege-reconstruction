"""Class size and vtable length of a class in every game build, in date order (RTTI from scripts/extract_rtti.py).
usage (repo root): python3 -I scripts/class_history.py [CLASS ...]     (needs work/rtti/<build>/classes.csv; make them with
  `for f in data/builds/*.exe; do python3 -I scripts/extract_rtti.py $f work/rtti/$(basename $f .exe); done`)
Without CLASS: fills column `history` of tables/differences_1999.csv for its (layout)/(vtable) rows and prints them.
History format: `size/slots` per build where it changes, e.g. `0147:1336/52 0183:1344/52 1000:1344/52 1004:1352/52`
(build labels: the version number in the file name; 1000 = retail; `-` = class absent)."""
import csv, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ORDER = ['Starsiege_0040_19980121', 'Starsiege_0064_19980206', 'Starsiege_0147_19980721', 'Starsiege_atr2_19980803',
         'Starsiege_0183_19980918', 'Starsiege_0198_19981007', 'Starsiege_0215_19981026', 'Starsiege_0230_19981112',
         'Starsiege_0249_19981210', 'Starsiege_0263_19990108', 'Starsiege_1000_retail', 'Starsiege_demo_19990326',
         'Starsiege_1004_19990813_actionpack', 'Tribes_tdemo_19990809']   # tdemo: the Tribes demo exe (another game on the shared
         # engine, data/inbox_picks/tribes_demo; RTTI: extract_rtti.py ... work/rtti/Tribes_tdemo_19990809; added 2026-11-20)
label = lambda b: b.split('_')[1]
slots = lambda s: (re.findall(r'\((\d+)\)', s or '') or ['?'])[0]
data = {}
for b in ORDER:
    p = '%s/work/rtti/%s/classes.csv' % (ROOT, b)
    if os.path.exists(p): data[b] = {r['name']: '%s/%s' % (r['size'], slots(r['vtables'])) for r in csv.DictReader(open(p, errors='replace'))}
def history(cls):
    out, last = [], None
    for b in ORDER:
        if b not in data: continue
        v = data[b].get(cls, '-')
        if v != last or b in ('Starsiege_1000_retail', 'Starsiege_1004_19990813_actionpack'): out.append('%s:%s' % (label(b), v))
        last = v
    return ' '.join(out)
if sys.argv[1:]:
    for c in sys.argv[1:]: print(c, history(c))
    sys.exit()
T = ROOT + '/tables/differences_1999.csv'; rows = list(csv.DictReader(open(T))); f = list(rows[0].keys())
if 'history' not in f: f.append('history')
for r in rows:
    m = re.match(r'([\w:]+) \((layout|vtable)\)', r['symbol'])
    r['history'] = history(m.group(1)) if m else r.get('history', '')
    if m: print('%-26s %s' % (m.group(1), r['history']))
with open(T, 'w', newline='') as fh:
    w = csv.DictWriter(fh, fieldnames=f, lineterminator='\n'); w.writeheader(); w.writerows(rows)
