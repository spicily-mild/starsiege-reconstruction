"""Make work/out1000/function_list.csv for the retail exe, so the 1.004 pipeline passes can run on it.

usage: python3 -I scripts/make_retail_function_list.py <out1000 dir>     (run from the repo root)
IDA-style list: name,start,length,end,locals,extra.  A retail function gets the IDA list name of its paired
1.004 function (tables/function_names_master.csv `list_name`, via crossbuild_1004_1000.csv); every other
function is `sub_XXXXXX` like IDA's unnamed ones.  Names are carried guesses (see carry_names_retail.py)."""
import sys, csv, os
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
o = sys.argv[1]
master = {r['addr']: r['list_name'] for r in csv.DictReader(open(ROOT + '/tables/function_names_master.csv', encoding='utf-8', errors='replace'))}
pair = {int(r['addr_B'], 16): r['addr_A'].lower() for r in csv.DictReader(open(ROOT + '/tables/crossbuild_1004_1000.csv'))}
n = k = 0
with open(o + '/function_list.csv', 'w', newline='') as fh:
    w = csv.writer(fh, lineterminator='\n'); w.writerow(['name', 'start', 'length', 'end', 'locals', 'extra'])
    for f in csv.DictReader(open(o + '/functions.csv')):
        a = int(f['start'], 16); sz = int(f['size'])
        nm = master.get(pair.get(a, ''), '')
        if not nm or nm.startswith('sub_'): nm = 'sub_%X' % a
        else: k += 1
        n += 1
        w.writerow([nm, '%#x' % a, '%#x' % sz, '%#x' % (a + sz), '', ''])
print('%d functions, %d with a carried IDA name' % (n, k))
