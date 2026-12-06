"""Write tables/functional.csv with two more columns, name and size, to a scratch copy (2026-12-06, finishing the tool item of the 192nd run).
usage: python3 -I scripts/probes/functional_columns.py [IN.csv] [OUT.csv]   (default IN tables/functional.csv, OUT work/t192/functional_tbl/functional.csv)
Column ORDER: addr,file,reason,checked,name,size. The two new columns are LAST because scripts/parallel_wrap.py appends rows by position
([addr, file, reason, checked]); every other reader of the table reads by header name (see the report). The four old cells and the row order are kept.
name = best_name of tables/function_names_master.csv for the address, else name of tables/function_names_recon.csv (the order draft_classes.py uses), else
best_name of tables/function_names_retail.csv, else the name of tables/match_status.csv; a name that is only a class label there ("class:X") is written as
it stands and printed as CLASS-ONLY (it names the class, not the function); an address with none stays empty and is printed as NO-NAME;
size = tables/match_status.csv `size` (the function table the status figures and calibrate.retail_sizes() use).
Rows it cannot fill are printed (NO-NAME / NO-SIZE); the last line counts them. Writes only OUT; never the real table."""
import csv, os, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
a = sys.argv[1:]
src = a[0] if a else ROOT + '/tables/functional.csv'
dst = a[1] if len(a) > 1 else ROOT + '/work/t192/functional_tbl/functional.csv'
names = {}
for f, k in (('function_names_master.csv', 'best_name'), ('function_names_recon.csv', 'name'), ('function_names_retail.csv', 'best_name'), ('match_status.csv', 'name')):
    for r in csv.DictReader(open(ROOT + '/tables/' + f, newline='')):
        if r[k]: names.setdefault(r['addr'], r[k])
sizes = {r['addr']: r['size'] for r in csv.DictReader(open(ROOT + '/tables/match_status.csv', newline='')) if (r['size'] or '0') != '0'}
rows = list(csv.DictReader(open(src, newline='')))
hdr = ['addr', 'file', 'reason', 'checked', 'name', 'size']
miss = cls = 0
os.makedirs(os.path.dirname(os.path.abspath(dst)), exist_ok=True)
with open(dst, 'w', newline='') as f:
    w = csv.writer(f, lineterminator='\n'); w.writerow(hdr)
    for r in rows:
        nm, sz = names.get(r['addr'], ''), sizes.get(r['addr'], '')
        if not nm: print('NO-NAME', r['addr'], r['file']); miss += 1
        elif nm.startswith('class:'): print('CLASS-ONLY', r['addr'], nm, r['file']); cls += 1
        if not sz: print('NO-SIZE', r['addr'], r['file']); miss += 1
        w.writerow([r['addr'], r['file'], r['reason'], r['checked'], nm, sz])
print('wrote %s: %d rows, %d cells not filled, %d names that are a class label only' % (os.path.relpath(dst, ROOT), len(rows), miss, cls))
