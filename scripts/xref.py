#!/usr/bin/env python3
"""Who reads or writes an address or a member offset in retail 1.000.

usage (repo root): .venv/bin/python -I scripts/xref.py 0xADDR                       an absolute address (global, static, string, function)
                   .venv/bin/python -I scripts/xref.py --member 0xOFF [--in WHAT]   a displacement `[reg + 0xOFF]`
  --in WHAT   limit the search: LO:HI (hex addresses), or a substring of a file/class name in tables/split_map.csv or of a
              function name (e.g. --in SimTerrain, --in simTerrain.cpp, --in 0x56bfa4:0x572800). A member search without --in
              scans every function (about half a minute) and finds every class with a member at that offset: narrow it.
  --writes / --reads   only that kind
One line per hit: address, w (write) / r (read) / a (address taken, lea or push) / c (call or jump), the instruction, the function
(start and name: tables/function_names_retail.csv, else tables/match_status.csv; names are guesses unless the file is swapped in)
and the split-map unit. Functions are disassembled one by one from the function table, so data between them is not decoded."""
import bisect, csv, os, re, struct, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
try: import capstone                    # plain python3 has no capstone: run this tool again under .venv (2026-11-28)
except ImportError:
    import os as _os, sys as _sys
    _d = _os.path.dirname(_os.path.abspath(__file__)); _v = [p for p in (_d + '/../.venv/bin/python', _d + '/../../.venv/bin/python') if _os.path.exists(p)]
    if not _v or _sys.prefix != _sys.base_prefix: raise
    _os.execv(_v[0], [_v[0]] + (['-I'] if _sys.flags.isolated else []) + _sys.argv)
import calibrate as c, capstone

argv = sys.argv[1:]
def opt(k):
    if k in argv: i = argv.index(k); v = argv[i + 1]; del argv[i:i + 2]; return v
member = opt('--member'); where = opt('--in')
only = 'w' if '--writes' in argv else 'r' if '--reads' in argv else None
argv = [a for a in argv if not a.startswith('--')]
if not member and not argv: sys.exit(__doc__)
val = int(member or argv[0], 16)

funcs = {}
for r in csv.DictReader(open(ROOT + '/tables/function_names_retail.csv')):
    funcs[int(r['addr'], 16)] = [int(r['size'] or 0), r['best_name']]
for r in csv.DictReader(open(ROOT + '/tables/match_status.csv')):
    a = int(r['addr'], 16); f = funcs.setdefault(a, [int(r['size'] or 0), ''])
    if r['name'] and not f[1]: f[1] = r['name']
starts = sorted(funcs)
units = sorted((int(r['start'], 16), int(r['end'], 16), r['tu']) for r in csv.DictReader(open(ROOT + '/tables/split_map.csv')) if r['section'] == '.text')
ustart = [u[0] for u in units]
def unit(a):
    i = bisect.bisect(ustart, a) - 1
    return units[i][2] if i >= 0 and a < units[i][1] else ''

sel = starts
if where:
    m = re.fullmatch(r'(0x)?([0-9a-fA-F]+):(0x)?([0-9a-fA-F]+)', where)
    if m: lo, hi = int(m.group(2), 16), int(m.group(4), 16); sel = [a for a in starts if lo <= a < hi]
    else: sel = [a for a in starts if where.lower() in unit(a).lower() or where.lower() in funcs[a][1].lower()]
    if not sel: sys.exit('--in %s: no function matches' % where)

exe = c.load_exe()
if not member:                                        # absolute address: only functions whose bytes contain the dword
    pat = struct.pack('<I', val); keep = []
    def rel_hit(b, base):                             # a call/jmp rel32 (e8/e9) or jcc rel32 (0f 8x) whose target is the address:
        for op in (b'\xe8', b'\xe9', b'\x0f'):        # a relative branch does not contain the absolute dword (tenth session: callers
            i = b.find(op)                            # of a function were never found, "0 hits in 0 functions searched")
            while i >= 0:
                k = i + (2 if op == b'\x0f' else 1)
                if k + 4 <= len(b) and (op != b'\x0f' or 0x80 <= b[i + 1] <= 0x8f) and base + k + 4 + struct.unpack_from('<i', b, k)[0] == val: return True
                i = b.find(op, i + 1)
        return False
    for a in sel:
        b = c.retail_bytes(exe, a, funcs[a][0])
        if pat in b or rel_hit(b, a): keep.append(a)
    sel = keep
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
WR = ('mov', 'add', 'sub', 'or', 'and', 'xor', 'inc', 'dec', 'neg', 'not', 'shl', 'shr', 'sar', 'fstp', 'fst', 'fistp', 'fist', 'xchg', 'movs', 'stos', 'adc', 'sbb', 'imul')
hex_ = '%#x' % val
mem = re.compile(r'\[[^\]]*[-+] %s\]' % re.escape(hex_)) if member else re.compile(r'\b%s\b' % re.escape(hex_))
n = 0
for a in sel:
    size, name = funcs[a]
    for adr, sz, mn, ops in md.disasm_lite(c.retail_bytes(exe, a, size), a):
        if hex_ not in ops or not mem.search(ops): continue
        first = ops.split(',')[0]
        if mn in ('call', 'jmp') or mn.startswith('j'): kind = 'c'
        elif mn == 'lea' or (not member and '[' not in ops): kind = 'a'
        elif (mn in WR or mn.startswith('set')) and mem.search(first) and '[' in first: kind = 'w'
        else: kind = 'r'
        if only and kind != only: continue
        n += 1
        print('%x %s  %-46s %x %-36s %s' % (adr, kind, (mn + ' ' + ops)[:46], a, name[:36], unit(a)[:40]))
print('%d hits in %d functions searched' % (n, len(sel)))
