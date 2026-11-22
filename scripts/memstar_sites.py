#!/usr/bin/env python3
"""Map every patch site of the community mem.dll (memstar source) to the retail 1.000 function it lies in.

usage (repo root): python3 -I scripts/memstar_sites.py [MEMSTAR_DIR] [--out tables/memstar_sites_retail.csv]
  MEMSTAR_DIR  a clone of github.com/PlagueDog/memstar (default data/github/PlagueDog_memstar; MIT; untrusted data, only read)
Reads the root source files (not zlib/, Lib/, NOVA_CLIENT_PACKER/): every `MultiPointer(name, v1000, v1002, v1003, v1004)` and
every `CodePatch name = { 0xADDR, ...` with a literal address (taken as a 1.004 address: memstar dropped 1.003r in 2025-05), with
its source line and the nearest heading comment above it (a heuristic: commented-out code is skipped).
For a 1.004 code address: the containing 1.004 function (starts of data/ghidra_export/index.tsv, the 1.004 names table and the
cross-build pairs together: the export alone misses some starts), its retail 1.000 partner
(tables/crossbuild_1004_1000.csv) and that function's name, file and status (tables/match_status.csv, function_names_retail.csv).
Data addresses (outside .text of the 1.004 exe) are marked `data` and not mapped. A 1.000 value memstar gives itself is kept.
Writes one row per site and prints a table per memstar source file. For the work AFTER the byte-identical goal
(docs/AFTER_RECONSTRUCTION.md): it shows where each community fix would be made in the reconstructed source. Reference only.
GATE (2026-11-22): the containing 1.004 function must agree with tables/memstar_function_pairs.csv (made by hand in an early
session, 128 functions): printed as `gate: N of M names agree`; measured 2026-11-22: 332 of 338 (one of the six is a name memstar defines twice, the
other five lie in functions whose start none of the three lists has, so their function is the one before). Two rounds, stopped.
"""
import bisect, collections, csv, os, re, struct, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
a = sys.argv[1:]
out = ROOT + '/tables/memstar_sites_retail.csv'
if '--out' in a:
    i = a.index('--out'); out = a[i + 1]; del a[i:i + 2]
src = a[0] if a else ROOT + '/data/github/PlagueDog_memstar'
SKIP = {'hunzip.cpp', 'hunzip.h', 'hzip.cpp', 'hzip.h', 'dirent.h', 'SHA.h', 'Originals.h', 'GLOpcodes.h'}

def text_range(exe):
    d = open(exe, 'rb').read(4096)
    pe = struct.unpack_from('<I', d, 0x3c)[0]
    so = pe + 24 + struct.unpack_from('<H', d, pe + 20)[0]
    base = struct.unpack_from('<I', d, pe + 52)[0]
    vsz, rva = struct.unpack_from('<II', d, so + 8)
    return base + rva, base + rva + vsz

T0, T1 = text_range(ROOT + '/data/builds/Starsiege_1004_19990813_actionpack.exe')
starts = sorted(int(l.split('\t')[0], 16) for l in open(ROOT + '/data/ghidra_export/index.tsv') if l.startswith('0x'))
starts = sorted(set(starts) | {int(r['addr_A'], 16) for r in csv.DictReader(open(ROOT + '/tables/crossbuild_1004_1000.csv', newline=''))}
                | {int(r['addr'], 16) for r in csv.DictReader(open(ROOT + '/tables/function_names_master.csv', newline=''))})
pair = {int(r['addr_A'], 16): (int(r['addr_B'], 16), r['method']) for r in csv.DictReader(open(ROOT + '/tables/crossbuild_1004_1000.csv', newline=''))}
ms = {int(r['addr'], 16): r for r in csv.DictReader(open(ROOT + '/tables/match_status.csv', newline=''))}
fn = {int(r['addr'], 16): r for r in csv.DictReader(open(ROOT + '/tables/function_names_retail.csv', newline=''))}

def num(s):
    try: return int(s.strip(), 0)
    except ValueError: return 0

mp = re.compile(r'^\s*MultiPointer\s*\(\s*(\w+)\s*,([^,]+),([^,]+),([^,]+),([^)]+)\)\s*;?\s*(?://\s*(.*))?')
cp = re.compile(r'^\s*(?:static\s+)?CodePatch\s+(\w+)\s*=\s*\{\s*(0x[0-9A-Fa-f]+)\s*,(.*)')
rows = []
for f in sorted(os.listdir(src)):
    if f in SKIP or f.rsplit('.', 1)[-1] not in ('cpp', 'h', 'c') or not os.path.isfile(os.path.join(src, f)):
        continue
    head, head_line = '', -99
    for n, l in enumerate(open(os.path.join(src, f), encoding='latin-1'), 1):
        s = l.strip()
        if s.startswith('//'):
            c = s.lstrip('/').strip()
            if c and not re.search(r'MultiPointer|CodePatch|[;{}]\s*$|^\w+\s*\(|=|\bmov\b|\bjmp\b|\bcall\b', c):
                head, head_line = c, n
            continue
        m = mp.match(l)
        if m and m.group(1) != '__name__':
            v = [num(m.group(i)) for i in range(2, 6)]
            rows.append(dict(name=m.group(1), file=f, line=n, kind='multipointer', v1000=v[0], v1002=v[1], v1003=v[2], v1004=v[3],
                             note=(m.group(6) or '').strip(), heading=head if n - head_line <= 40 else ''))
            continue
        m = cp.match(l)
        if m:
            rows.append(dict(name=m.group(1), file=f, line=n, kind='literal', v1000=0, v1002=0, v1003=0, v1004=num(m.group(2)),
                             note='', heading=head if n - head_line <= 40 else ''))
for r in rows:
    r.update(where='', fn_1004='', off='', fn_retail='', pair_method='', retail_name='', retail_tu='', retail_status='')
    v = r['v1004']
    if not v:
        r['where'] = 'no 1.004 address'; continue
    if not (T0 <= v < T1):
        r['where'] = 'data'; continue
    r['where'] = 'code'
    k = bisect.bisect_right(starts, v) - 1
    if k < 0: continue
    f4 = starts[k]; r['fn_1004'] = '0x%x' % f4; r['off'] = '0x%x' % (v - f4)
    if f4 in pair:
        fr, how = pair[f4]
        r['fn_retail'] = '0x%x' % fr; r['pair_method'] = how
        s = ms.get(fr, {})
        r['retail_name'] = s.get('name') or fn.get(fr, {}).get('best_name', '')
        r['retail_tu'] = s.get('tu', ''); r['retail_status'] = s.get('status', '')
cols = ['name', 'file', 'line', 'kind', 'heading', 'note', 'v1000', 'v1002', 'v1003', 'v1004', 'where', 'fn_1004', 'off', 'fn_retail',
        'pair_method', 'retail_name', 'retail_tu', 'retail_status']
with open(out, 'w', newline='') as fh:
    w = csv.writer(fh, lineterminator='\n'); w.writerow(cols)
    for r in rows:
        w.writerow([('0x%x' % r[c] if r[c] else '') if c.startswith('v1') else r[c] for c in cols])
# gate
want = {}
for r in csv.DictReader(open(ROOT + '/tables/memstar_function_pairs.csv', newline='')):
    for nm in r['memstar_pointer_names'].split():
        want[nm] = r['addr_1004'].lower()
got = {r['name']: r['fn_1004'] for r in rows if r['fn_1004']}
chk = [nm for nm in want if nm in got]
print('gate: %d of %d names agree with tables/memstar_function_pairs.csv (%d of its names are not code sites here)' % (
    sum(got[nm] == want[nm] for nm in chk), len(chk), len(want) - len(chk)))
print('%-28s %5s %5s %5s %6s | retail function: %8s %9s %10s %4s' % ('memstar file', 'sites', 'code', 'data', 'paired', 'matching', 'unstarted', 'functional', 'lib'))
tot = collections.Counter()
for f in sorted({r['file'] for r in rows}, key=lambda f: -sum(1 for r in rows if r['file'] == f)):
    rs = [r for r in rows if r['file'] == f]
    c = collections.Counter(r['retail_status'] for r in rs if r['fn_retail'])
    line = (len(rs), sum(r['where'] == 'code' for r in rs), sum(r['where'] == 'data' for r in rs), sum(bool(r['fn_retail']) for r in rs),
            c['matching'], c['unstarted'], c['functional'], c['lib'])
    for i, x in enumerate(line): tot[i] += x
    print('%-28s %5d %5d %5d %6d | %25d %9d %10d %4d' % ((f,) + line))
print('%-28s %5d %5d %5d %6d | %25d %9d %10d %4d' % (('total',) + tuple(tot[i] for i in range(8))))
fr = {r['fn_retail']: r['retail_status'] for r in rows if r['fn_retail']}
print('%d sites written to %s; %d distinct retail functions, %d of them matching (in the relink or exact)' % (
    len(rows), os.path.relpath(out, ROOT), len(fr), sum(v == 'matching' for v in fr.values())))
