"""Per retail function in [START,END): size, name, the strings it loads and its retail-named callees (one line each).
usage (repo root): .venv/bin/python -I scripts/blockmap.py START END   (retail addresses; names from tables/function_names_retail.csv)
"MORE STARTS? addr" marks a place inside a listed function where another function probably starts (a ret, padding, a dword boundary and no
jump across it): the function table (tables/match_status.csv) misses some starts, so one row can be two functions (e.g. 0x422578 = 0x422578 + 0x422680)."""
import sys, os, csv, re
ROOT = os.getcwd(); sys.path.insert(0, ROOT + '/scripts')
try: import capstone                    # plain python3 has no capstone: run this tool again under .venv (2026-11-28)
except ImportError:
    import os as _os, sys as _sys
    _d = _os.path.dirname(_os.path.abspath(__file__)); _v = [p for p in (_d + '/../.venv/bin/python', _d + '/../../.venv/bin/python') if _os.path.exists(p)]
    if not _v or _sys.prefix != _sys.base_prefix: raise
    _os.execv(_v[0], [_v[0]] + (['-I'] if _sys.flags.isolated else []) + _sys.argv)
import calibrate as c, capstone
lo, hi = int(sys.argv[1], 16), int(sys.argv[2], 16)
exe = c.load_exe()
names = {int(r['addr'], 16): r['best_name'] for r in csv.DictReader(open('tables/function_names_retail.csv')) if r['best_name']}
cb = {}   # script_callbacks.csv holds 1.004 addresses: not used
fns = sorted((int(r['addr'], 16), int(r['size'])) for r in csv.DictReader(open('tables/match_status.csv')) if lo <= int(r['addr'], 16) < hi)
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
def cstr(a):
    try: b = c.retail_bytes(exe, a, 64)
    except Exception: return None
    s = b.split(b'\0')[0]
    return s.decode('latin1') if len(s) >= 3 and all(32 <= x < 127 or x in (9, 10) for x in s) else None
for a, n in fns:
    code = c.retail_bytes(exe, a, n); strs = []; calls = []
    ins = list(md.disasm(code, a)); jumps = []; rets = []; more = []
    for i in ins:
        if i.mnemonic.startswith('j') and re.fullmatch(r'0x[0-9a-f]+', i.op_str): jumps.append((i.address, int(i.op_str, 16)))
        if i.mnemonic == 'ret': rets.append(i.address + i.size)
    for r in rets:                                    # after a ret (and its nop padding), at a dword boundary, with no jump crossing
        k = r                                         # the point in either direction: probably another function the table lacks
        while k < a + n and code[k - a] == 0x90: k += 1
        if a < k < a + n and k % 4 == 0 and not any((f < k) != (t < k) for f, t in jumps): more.append(k)
    for i in ins:
        for m in re.findall(r'0x[0-9a-f]{6}', i.op_str):
            v = int(m, 16)
            if i.mnemonic == 'call':
                if v in names or v in cb: calls.append((names.get(v) or cb.get(v)).split('::')[-1][:28])
            elif 0x6b4000 <= v < 0x760000:
                s = cstr(v)
                if s and s not in strs: strs.append(s)
    nm = names.get(a) or cb.get(a) or ''
    print('%x %5d %-34s | %s | calls: %s%s' % (a, n, nm[:34], ' ; '.join(repr(s)[1:-1][:40] for s in strs[:6]), ', '.join(sorted(set(calls)))[:110],
          ' | MORE STARTS? ' + ' '.join('%x' % k for k in more) if more else ''))
