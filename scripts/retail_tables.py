"""Retail-address copies of the tables that hold 1.004 addresses. For each listed table, every listed column gets a column
`<col>_retail` beside it; the result is tables/<name>_retail.csv (the original stays as it is).
Mapping: the 1.004 function holding the address (tables/function_names_master.csv starts) is paired to retail with
tables/crossbuild_1004_1000.csv; the address keeps its offset in the function. A function start is accepted as paired; a site
inside a function only if its first byte equals the 1.004 byte (unpatched Action Pack 1.004 exe). Otherwise the cell is empty.
usage (repo root): python3 -I scripts/retail_tables.py"""
import bisect, csv, os, re, struct, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); sys.path.insert(0, ROOT + '/scripts')
import calibrate as c
TABLES = {   # table: columns with 1.004 addresses (checked 2026-11-18: 60-100% of the values are 1.004 function starts)
    'console_commands': ['register_func', 'call_site'], 'script_callbacks': ['addr'], 'code_analysis_names': ['addr'],
    'command_handlers': ['dispatcher', 'case_addr'], 'ctor_dtor_candidates': ['func'], 'definition_ctors': ['addr'],
    'definition_fields': ['case_addr'], 'definition_reads': ['func'], 'event_dispatch': ['processEvent', 'case_addr', 'first_call'],
    'missing_functions': ['addr'], 'mission_classes': ['version_func', 'read_func'], 'persist_classes': ['read_func'],
    'tag_refs': ['func', 'insn'], 'ted_commands': ['handler', 'call_site'],
}
def load(path):
    d = open(path, 'rb').read(); pe = struct.unpack_from('<I', d, 0x3c)[0]
    n = struct.unpack_from('<H', d, pe + 6)[0]; opt = struct.unpack_from('<H', d, pe + 20)[0]; ib = struct.unpack_from('<I', d, pe + 52)[0]
    return d, [(ib + struct.unpack_from('<I', d, pe + 24 + opt + 40 * i + 12)[0], max(struct.unpack_from('<II', d, pe + 24 + opt + 40 * i + 8)),
                struct.unpack_from('<I', d, pe + 24 + opt + 40 * i + 20)[0]) for i in range(n)]
ret = c.load_exe(); v4 = load(ROOT + '/data/builds/Starsiege_1004_19990813_actionpack.exe')
pair = {int(r['addr_A'], 16): int(r['addr_B'], 16) for r in csv.DictReader(open(ROOT + '/tables/crossbuild_1004_1000.csv'))}
starts = sorted(int(r['addr'], 16) for r in csv.DictReader(open(ROOT + '/tables/function_names_master.csv')))
def to_retail(x):
    k = bisect.bisect_right(starts, x) - 1
    if k < 0: return None
    f = starts[k]; r = pair.get(f)
    if r is None: return None
    if x == f: return r
    a = c.retail_bytes(ret, r + (x - f), 1); b = c.retail_bytes(v4, x, 1)
    return r + (x - f) if a and a == b else None
for name, cols in TABLES.items():
    p = '%s/tables/%s.csv' % (ROOT, name)
    if not os.path.exists(p): print('%s: missing' % name); continue
    rows = list(csv.DictReader(open(p, errors='replace'))); f0 = list(rows[0].keys()); fields = []
    for f in f0: fields += [f, f + '_retail'] if f in cols else [f]
    got = {c_: [0, 0] for c_ in cols}
    for r in rows:
        if None in r: r[f0[-1]] = ','.join([r[f0[-1]] or ''] + r.pop(None))   # row longer than the header: keep the overflow
        for c_ in cols:
            v = (r.get(c_) or '').strip(); m = re.fullmatch(r'0x[0-9a-fA-F]+', v)
            if not m: r[c_ + '_retail'] = ''; continue
            y = to_retail(int(v, 16)); got[c_][1] += 1; got[c_][0] += y is not None
            r[c_ + '_retail'] = '%#x' % y if y is not None else ''
    with open('%s/tables/%s_retail.csv' % (ROOT, name), 'w', newline='') as fh:
        w = csv.DictWriter(fh, fieldnames=fields, lineterminator='\n'); w.writeheader(); w.writerows(rows)
    print('%-22s ' % name + ', '.join('%s %d/%d' % (k, a, b) for k, (a, b) in got.items()))
# 133rd (2026-11-30): command_id is the 1.004 id; the 1.000 id column is read from retail's addCommand calls (needs capstone)
import subprocess
_py = ROOT + '/.venv/bin/python'
if os.path.exists(_py):
    subprocess.run([_py, '-I', ROOT + '/scripts/command_ids_retail.py', '--write'])
else: print('NOTE: run .venv/bin/python -I scripts/command_ids_retail.py --write (column command_id_retail)')
