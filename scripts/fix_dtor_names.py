"""Find destructors that tables/verified_matches.csv names as constructors, and optionally rename them.

usage: python3 -I scripts/fix_dtor_names.py <ghidra_export_dir> [--apply | --sync-master]
  --sync-master: only copy the recorded renames (tables/ctor_dtor_renames.csv) into tables/function_names_master.csv

Why: the IDA names carry no '~', so `X::~X` became `X::X` and a class's ctor and dtor ended up as two
addresses with the same name.  Evidence used (all from the 1.004 decompile in data/ghidra_export):
a Borland destructor takes the deleting flag in the 2nd argument and ends with
`if (this != 0) { ...; if ((flags & 1) != 0) operator_delete(this); }`.
A row named like a constructor (`X::X`) whose body has that shape is renamed `X::~X`.
Written: tables/ctor_dtor_renames.csv (addr, old, new, evidence) every time; verified_matches.csv with --apply
(only `source_name`; `list_name` is the IDA name and stays).  Names remain guesses until the bytes match."""
import sys, os, re, csv, glob

d = sys.argv[1]; apply_ = '--apply' in sys.argv

def sync_master(byaddr):
    """Rename the same addresses in tables/function_names_master.csv (best_name of `verified` rows still `X::X`)."""
    M = ROOT + '/tables/function_names_master.csv'
    mrows = list(csv.DictReader(open(M, encoding='utf-8', errors='surrogateescape', newline='')))
    mf = list(mrows[0].keys()); k = 0
    for r in mrows:
        new = byaddr.get(r['addr'])
        if new and r['method'] == 'verified' and r['best_name'] == new.replace('::~', '::'):
            r['best_name'] = new; k += 1
    with open(M, 'w', newline='', encoding='utf-8', errors='surrogateescape') as fh:
        w = csv.DictWriter(fh, fieldnames=mf, lineterminator='\n'); w.writeheader(); w.writerows(mrows)
    print('renamed %d rows in function_names_master.csv' % k)

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
T = ROOT + '/tables/verified_matches.csv'

if '--sync-master' in sys.argv:
    sync_master({r['addr_1004']: r['new_name'] for r in csv.DictReader(open(ROOT + '/tables/ctor_dtor_renames.csv'))})
    sys.exit(0)
body = {}
for fn in glob.glob(d + '/ss_*.c'):
    for blk in open(fn, encoding='utf-8', errors='replace').read().split('\n// ==== ')[1:]:
        m = re.match(r'\S+ @ 0x([0-9A-Fa-f]+)', blk)
        if m: body[int(m.group(1), 16)] = blk

flag = re.compile(r'\(\s*param_2\s*&\s*1\s*\)\s*!=\s*0|\(\s*\w*\s*&\s*1\s*\)\s*!=\s*0')
def dtor_shape(txt):
    return bool(flag.search(txt)) and re.search(r'param_1\s*!=\s*0|param_1\s*==\s*0', txt) is not None

ENC = 'utf-8'
rows = list(csv.DictReader(open(T, encoding=ENC)))
fields = list(rows[0].keys())
ctor = lambda n: (lambda p: len(p) > 1 and p[-1] == p[-2])(n.split('::'))
out = []
for r in rows:
    if r['status'] != 'name_match' or not ctor(r['source_name']): continue
    a = int(r['addr'], 16)
    txt = body.get(a)
    if txt is None: continue
    if dtor_shape(txt):
        p = r['source_name'].split('::'); new = '::'.join(p[:-1] + ['~' + p[-1]])
        out.append((r['addr'], r['source_name'], new, 'deleting-flag shape in 1.004 decompile', r))

if out:   # a re-run after the rename finds nothing; keep the recorded list then
    with open(ROOT + '/tables/ctor_dtor_renames.csv', 'w', newline='') as fh:
        w = csv.writer(fh, lineterminator='\n'); w.writerow(['addr_1004', 'old_name', 'new_name', 'evidence'])
        for a, o, n, ev, _ in out: w.writerow([a, o, n, ev])
n_ctor = sum(1 for r in rows if r['status'] == 'name_match' and ctor(r['source_name']))
print('%d ctor-named rows, %d have the destructor shape' % (n_ctor, len(out)))
if apply_:
    for a, o, n, ev, r in out: r['source_name'] = n
    with open(T, 'w', newline='', encoding=ENC) as fh:
        w = csv.DictWriter(fh, fieldnames=fields, lineterminator='\n'); w.writeheader(); w.writerows(rows)
    print('renamed %d rows in verified_matches.csv' % len(out))
    sync_master({x[0]: x[2] for x in out})
