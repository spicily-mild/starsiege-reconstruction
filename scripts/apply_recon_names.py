"""Apply tables/function_names_recon.csv (names established by reconstruction work, retail addresses) to
tables/function_names_retail.csv: best_name, method `recon:<evidence>` and confidence are set for each listed address
(a listed name wins over a carried 1.004 name; the old name is kept in the evidence if it differed). Run by
carry_names_retail.py at its end, so a regenerated table keeps them. usage (repo root): python3 -I scripts/apply_recon_names.py"""
import csv, os
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
T = ROOT + '/tables/function_names_retail.csv'; O = ROOT + '/tables/function_names_recon.csv'
ov = {int(r['addr'], 16): r for r in csv.DictReader(open(O))}
rows = list(csv.DictReader(open(T))); fields = list(rows[0].keys()); n = 0
for r in rows:
    o = ov.get(int(r['addr'], 16))
    if not o: continue
    old = r['best_name']; ev = o['evidence'] + ('; carried name was %s' % old if old and old != o['name'] else '')
    r.update(best_name=o['name'], method='recon:' + ev.replace(',', ';'), confidence=o['confidence']); n += 1
with open(T, 'w', newline='') as f:
    w = csv.DictWriter(f, fieldnames=fields, lineterminator='\n'); w.writeheader(); w.writerows(rows)
print('function_names_retail.csv: %d of %d recon names applied' % (n, len(ov)))
