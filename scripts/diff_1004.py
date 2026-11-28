"""Fill the 1.004 columns of tables/differences_1999.csv: does the Aug 1999 build (unpatched 1.004, Action Pack exe) still show
what retail 1.000 shows? Writes columns in_1004 and in_1004_evidence (and renames retail_1999 to retail_1000).
- layout/vtable rows: RTTI size and vtable length, retail vs 1.004 (tables/class_diff_retail_1004.csv);
- code rows (first retail address): the function's instructions compared with its 1.004 pair (tables/crossbuild_1004_1000.csv),
  absolute addresses and branch/call targets masked. Values: `same` (as 1.000: every instruction equal, direct jump targets
  equal as offsets, so no extra 1.004 code is reachable), `differs` (form not decided), `unknown`. The size column of the evidence
  is informational (the 1.004 function list has gaps and extra starts).
A `differs` says only that 1.004 changed the code; whether it took the Tribes form needs a look (then write `Tribes form` by hand).
A rerun never turns a `same`/`differs` row back into `unknown` (since 2026-11-21: after new function starts the pairing loses pairs).
usage (repo root): .venv/bin/python -I scripts/diff_1004.py"""
import csv, os, re, struct, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); sys.path.insert(0, ROOT + '/scripts')
try: import capstone                    # plain python3 has no capstone: run this tool again under .venv (2026-11-28)
except ImportError:
    import os as _os, sys as _sys
    _d = _os.path.dirname(_os.path.abspath(__file__)); _v = [p for p in (_d + '/../.venv/bin/python', _d + '/../../.venv/bin/python') if _os.path.exists(p)]
    if not _v or _sys.prefix != _sys.base_prefix: raise
    _os.execv(_v[0], [_v[0]] + (['-I'] if _sys.flags.isolated else []) + _sys.argv)
import calibrate as c, capstone
T = ROOT + '/tables/differences_1999.csv'
def load(path):
    d = open(path, 'rb').read(); pe = struct.unpack_from('<I', d, 0x3c)[0]
    n = struct.unpack_from('<H', d, pe + 6)[0]; opt = struct.unpack_from('<H', d, pe + 20)[0]; ib = struct.unpack_from('<I', d, pe + 52)[0]
    secs = []
    for i in range(n):
        o = pe + 24 + opt + 40 * i; vs, va, rs, rp = struct.unpack_from('<IIII', d, o + 8)
        secs.append((ib + va, max(vs, rs), rp))
    return d, secs
ret = c.load_exe(); v4 = load(ROOT + '/data/builds/Starsiege_1004_19990813_actionpack.exe')
to1004 = {int(r['addr_B'], 16): (int(r['addr_A'], 16), r['method']) for r in csv.DictReader(open(ROOT + '/tables/crossbuild_1004_1000.csv'))}
size = {int(r['addr'], 16): int(r['size']) for r in csv.DictReader(open(ROOT + '/tables/match_status.csv'))}
cls = {r['class']: r for r in csv.DictReader(open(ROOT + '/tables/class_diff_retail_1004.csv'))}
starts4 = sorted(int(r['addr'], 16) for r in csv.DictReader(open(ROOT + '/tables/function_names_master.csv')))   # 1.004 function starts
import bisect
def size4(a):
    k = bisect.bisect_right(starts4, a)
    return starts4[k] - a if k < len(starts4) and starts4[k - 1] == a else None
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
def norm(exe, a, n):
    out = []
    for i in md.disasm(c.retail_bytes(exe, a, n), a):
        if i.mnemonic.startswith('j') and re.fullmatch(r'0x[0-9a-f]+', i.op_str):    # direct jump: target as offset in the function
            op = 'J%+d' % (int(i.op_str, 16) - a)
        elif i.mnemonic in ('call', 'jmp') or i.mnemonic.startswith('j'): op = 'T'
        else: op = i.op_str
        out.append(i.mnemonic + ' ' + re.sub(r'0x[0-9a-f]{6,}', 'A', op))
        if i.mnemonic == 'ret' and i.address + i.size >= a + n - 3: break
    return out
_pref = {}
def find_pair(f0, n, k=24):
    A = norm(ret, f0, n)[:k]
    if len(A) < 8: return None                                   # too short to be unique
    if not _pref:
        for a in starts4: _pref[a] = None
    hits = [a for a in starts4 if norm(v4, a, 8 * k)[:len(A)] == A]
    return hits[0] if len(hits) == 1 else None
rows = list(csv.DictReader(open(T))); fields = list(rows[0].keys()); kept = 0
fields = ['retail_1000' if f == 'retail_1999' else f for f in fields if f not in ('in_1004', 'in_1004_evidence')] + ['in_1004', 'in_1004_evidence']
for r in rows:
    if 'retail_1999' in r: r['retail_1000'] = r.pop('retail_1999')
    if r.get('in_1004', '').startswith('Tribes form'): continue          # set by hand
    sym = r['symbol']; res, ev = 'unknown', ''
    m = re.match(r'([\w:]+) \((layout|vtable)\)', sym)
    a = re.search(r'0x[0-9a-f]{5,6}', r['retail_addr'] or '')
    if m:
        k = cls.get(m.group(1))
        if k:
            same = k['size_retail'] == k['size_1004'] and k['vslots_retail'] == k['vslots_1004']
            res = 'same' if same else 'differs'
            ev = 'RTTI size %s/%s, vtable %s/%s slots (1.000/1.004)' % (k['size_retail'], k['size_1004'], k['vslots_retail'], k['vslots_1004'])
        else: ev = 'class not in class_diff_retail_1004.csv'
    elif a:
        ra = int(a.group(0), 16)
        f0 = max((x for x in size if x <= ra), default=None)      # the function holding the address
        if f0 is not None and f0 in to1004:
            pa, meth = to1004[f0]; n = size[f0]
            A, B = norm(ret, f0, n), norm(v4, pa, n + 64)[:len(norm(ret, f0, n))]
            n4 = size4(pa); szok = n4 is None or (n4 + 3) // 4 == (n + 3) // 4
            res = 'same' if A == B else 'differs'   # jump targets compared as offsets: equal = same control flow
            ev = 'function %#x vs 1.004 %#x (%s): %s, size %d/%s' % (f0, pa, meth.split(' ')[0], 'instructions equal' if A == B else 'instructions differ', n, n4 if n4 is not None else '?')
        elif f0 is not None:                                       # no table pair: a unique 1.004 function with the same first 24 instructions
            pa = find_pair(f0, size[f0])
            if pa:
                n = size[f0]; A = norm(ret, f0, n); B = norm(v4, pa, n + 64)[:len(A)]
                n4 = size4(pa); szok = n4 is None or (n4 + 3) // 4 == (n + 3) // 4
                res = 'same' if A == B else 'differs'
                ev = 'function %#x vs 1.004 %#x (prefix search, unique): %s, size %d/%s' % (f0, pa, 'instructions equal' if A == B else 'instructions differ', n, n4 if n4 is not None else '?')
            else: ev = 'no 1.004 pair for function %#x (table and prefix search)' % f0
        else: ev = 'no 1.004 pair for function ?'
    else: ev = 'no retail address in the row'
    if res == 'unknown' and r.get('in_1004') in ('same', 'differs', 'Tribes form'): kept += 1; continue   # never downgrade (2026-11-21): new function
    r['in_1004'], r['in_1004_evidence'] = res, ev                                               # starts change the pairing and lose pairs
with open(T, 'w', newline='') as f:
    w = csv.DictWriter(f, fieldnames=fields, lineterminator='\n'); w.writeheader(); w.writerows(rows)
import collections; print(collections.Counter(r['in_1004'] for r in rows))
if kept: print('%d rows kept their earlier same/differs verdict (this run found no 1.004 pair for them)' % kept)
