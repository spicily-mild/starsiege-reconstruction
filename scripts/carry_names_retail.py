"""Carry the 1.004 function names over to retail 1.000 and attach retail-native facts.

usage: python3 -I scripts/carry_names_retail.py <out1000 dir>        (run from the repo root)
reads  tables/function_names_master.csv   (1.004 names; method/confidence as recorded there)
       tables/crossbuild_1004_1000.csv    (1.004 addr -> retail addr)
       <out1000>/functions.csv            (analyze_binary.py on the retail exe: start, size)
       <out1000>/class_vtables.csv        (extract_rtti.py on the retail exe: class, slot, func)
writes tables/function_names_retail.csv, one row per retail function start:
  addr, size, best_name, method, confidence, addr_1004, pair_method, retail_vtable
`method` is the 1.004 method prefixed `carried:`; confidence is unchanged (the pairing's own method is
in pair_method). `retail_vtable` = Class#slot taken from the retail exe's own RTTI, which is evidence that
does not depend on 1.004.  Functions with no 1.004 pair keep an empty name (size and vtable only).
These are guesses, not recovered source: names are only as good as the 1.004 table and the pairing."""
import sys, csv, os, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
o = sys.argv[1]
T = lambda f: ROOT + '/tables/' + f
master = {r['addr']: r for r in csv.DictReader(open(T('function_names_master.csv'), encoding='utf-8', errors='replace'))}
pair = {int(r['addr_B'], 16): (r['addr_A'], r['method']) for r in csv.DictReader(open(T('crossbuild_1004_1000.csv')))}
funcs = list(csv.DictReader(open(o + '/functions.csv')))
vt = collections.defaultdict(list)
for r in csv.DictReader(open(o + '/class_vtables.csv')):
    if not r['inherited_from']: vt[int(r['func'], 16)].append('%s#%s' % (r['class'], r['slot']))
n_named = n_vt = 0
with open(T('function_names_retail.csv'), 'w', newline='') as fh:
    w = csv.writer(fh, lineterminator='\n')
    w.writerow(['addr', 'size', 'best_name', 'method', 'confidence', 'addr_1004', 'pair_method', 'retail_vtable'])
    for f in funcs:
        a = int(f['start'], 16)
        p = pair.get(a); m = master.get(p[0].lower()) if p else None
        v = ';'.join(sorted(set(vt.get(a, []))))
        n_named += bool(m); n_vt += bool(v)
        w.writerow([f['start'], f['size'], m['best_name'] if m else '', 'carried:' + m['method'] if m else '',
                    m['confidence'] if m else '', p[0] if p else '', p[1] if p else '', v])
print('%d retail functions; %d carry a 1.004 name; %d are in a retail-RTTI vtable (own slot)' % (len(funcs), n_named, n_vt))
import subprocess as _sp   # names from reconstruction work win over carried ones (tables/function_names_recon.csv)
_sp.run([sys.executable, '-I', os.path.join(ROOT, 'scripts', 'apply_recon_names.py')], check=True)
