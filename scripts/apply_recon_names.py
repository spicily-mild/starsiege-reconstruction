"""Apply tables/function_names_recon.csv (names established by reconstruction work, retail addresses) to
tables/function_names_retail.csv: best_name, method `recon:<evidence>` and confidence are set for each listed address
(a listed name wins over a carried 1.004 name; the old name is kept in the evidence if it differed). Run by
carry_names_retail.py at its end, so a regenerated table keeps them. usage (repo root): python3 -I scripts/apply_recon_names.py
Since 2026-11-25 (three rows had gone unapplied for days and were sorted out by hand): two rows for one address are reported and
the higher confidence wins whatever the row order; every row that finds no function start is printed with the row that covers it
and what that usually means (an address a few bytes late, or a start the table lacks) and the command that settles it."""
import bisect, csv, os
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
T = ROOT + '/tables/function_names_retail.csv'; O = ROOT + '/tables/function_names_recon.csv'
def conf(r):
    try: return float(r['confidence'] or 0)
    except ValueError: return 0.0
ov = {}; dup = set()
for r in csv.DictReader(open(O)):
    a = int(r['addr'], 16)
    if a in ov:
        dup.add(a)
        if conf(r) < conf(ov[a]): continue             # the higher confidence wins; equal: the later row, as before
    ov[a] = r
rows = list(csv.DictReader(open(T))); fields = list(rows[0].keys()); n = 0; seen = set()
for r in rows:
    o = ov.get(int(r['addr'], 16))
    if not o: continue
    seen.add(int(r['addr'], 16))
    old = r['best_name']; ev = o['evidence'] + ('; carried name was %s' % old if old and old != o['name'] else '')
    r.update(best_name=o['name'], method='recon:' + ev.replace(',', ';'), confidence=o['confidence']); n += 1
with open(T, 'w', newline='') as f:
    w = csv.DictWriter(f, fieldnames=fields, lineterminator='\n'); w.writeheader(); w.writerows(rows)
print('function_names_retail.csv: %d of %d recon names applied' % (n, len(ov)))
for a in sorted(dup):
    print('  TWO ROWS for 0x%x in function_names_recon.csv (applied: %s, confidence %s): remove the stale one' % (a, ov[a]['name'], ov[a]['confidence']))
starts = sorted((int(r['addr'], 16), int(r['size'] or 0)) for r in rows)
for a in sorted(set(ov) - seen):
    i = bisect.bisect_right(starts, (a, 1 << 30)) - 1
    s0, z = starts[i] if i >= 0 else (0, 0)
    if i >= 0 and s0 < a < s0 + z and a - s0 <= 16:
        hint = 'the row 0x%x starts %d B earlier: probably a wrong address in the recon comment; `.venv/bin/python -I scripts/retdis.py 0x%x 0x14`, then fix the address' % (s0, a - s0, s0 - 4)
    elif i >= 0 and s0 < a < s0 + z:
        hint = ('inside the row 0x%x (+%d of %d B): probably a function start the table lacks; `.venv/bin/python -I scripts/retdis.py 0x%x 0x14` '
                '(ret and padding before it?), then a recon_reported row in tables/function_starts_extra.csv and names_sizes_sync.py' % (s0, a - s0, z, a - 4))
    else:
        hint = 'in no row of the table: check the address'
    print('  NOT APPLIED 0x%x %s: %s' % (a, ov[a]['name'], hint))
