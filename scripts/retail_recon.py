"""Reconnaissance for the retail delink (docs/DELINK.md stage 3): what do we know about the exe's layout, and what is missing?

usage: .venv/bin/python scripts/retail_recon.py        (reads the retail exe, work/rtl_scan.csv, work/out1000/)
Prints: startup tables, library data/BSS placement, game BSS extent, import thunk names, and how many call/reference targets in the
library blocks can be named from the BC5 libraries."""
import sys, os, re, csv, struct, collections, bisect
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
import delink, calibrate as c, omf
pe = delink.PE(ROOT + '/data/builds/Starsiege_1000_retail.exe')
sec = {s[0]: s for s in pe.secs}
tva, tvs = sec['.text'][1], sec['.text'][2]; dva, dvs, drs = sec['.data'][1], sec['.data'][2], sec['.data'][4]
text = pe.read(tva, tvs); dat = pe.read(dva, drs)
LIB = os.path.expanduser('~/.wine-bc5/drive_c/BC5/LIB')
print('.text %#x-%#x  .data %#x file-backed to %#x, BSS to %#x' % (tva, tva + tvs, dva, dva + drs, dva + dvs))

# ---- startup tables at the start of .data
tbl = []; a = dva
while True:
    t, p, f = dat[a - dva], dat[a - dva + 1], struct.unpack_from('<I', dat, a - dva + 2)[0]
    if t not in (0, 1) or not (tva <= f < tva + tvs): break
    tbl.append((a, t, p, f)); a += 6
rtl_lo = 0x6a6684
print('startup table: %d records from %#x to %#x; init %d, exit %d; pointing into the RTL block (>= %#x): %d, into startup code (< 0x401108): %d' % (
    len(tbl), dva, a, sum(1 for r in tbl if r[1] == 0), sum(1 for r in tbl if r[1] == 1), rtl_lo, sum(1 for r in tbl if r[3] >= rtl_lo), sum(1 for r in tbl if r[3] < 0x401108)))
print('  priorities:', dict(collections.Counter(r[2] for r in tbl)))
print('  first records (type, priority, target):', [(r[1], r[2], hex(r[3])) for r in tbl[:6]])

# ---- where do the BC5 library objects' data/BSS live? (search _DATA segments in .data; BSS has no bytes)
def find_in(blob, base, code, mask):
    pat = b''.join(b'.' if i in mask else re.escape(code[i:i + 1]) for i in range(len(code)))
    return [base + m.start() for m in re.finditer(pat, blob, re.S)]
def modules(path):
    d = open(path, 'rb').read()
    if d[0] == 0xF0:
        ps = struct.unpack_from('<H', d, 1)[0] + 3; end = struct.unpack_from('<I', d, 3)[0]; pos = ps
        while pos < end:
            st = pos
            while pos < end:
                t = d[pos]; ln = struct.unpack_from('<H', d, pos + 1)[0]; pos += 3 + ln
                if t in (0x8A, 0x8B): break
            yield d[st:pos]; pos = (pos + ps - 1) // ps * ps
    else: yield d
dhits = []; bss_len = {}
for lib in ('C0W32.OBJ', 'CW32MT.LIB'):
    for m in modules(LIB + '/' + lib):
        try: pubs, segs, fix, names = c.parse_omf_bytes(m)
        except Exception: continue
        nm = m[4:4 + m[3]].decode('latin1')
        for si, sn in names.items():
            if sn == '_BSS' : pass
            code = bytes(segs.get(si, b''))
            if sn == '_DATA' and len(code) >= 8:
                h = find_in(dat, dva, code, fix.get(si, set()))
                if len(h) == 1: dhits.append((h[0], len(code), lib, nm))
dhits.sort()
print('library _DATA segments found uniquely in .data: %d (%d bytes); lowest %s highest %s' % (len(dhits), sum(h[1] for h in dhits),
      [(hex(h[0]), h[1], h[3]) for h in dhits[:3]], [(hex(h[0]), h[1], h[3]) for h in dhits[-3:]]))

# ---- BSS: which addresses do game code and library code refer to?
BSS0 = dva + drs
def refs(lo, hi): return [pe.u32(r) for r in pe.relocs_in(lo, hi)]
bss_lo_game = [v for v in refs(0x401108, rtl_lo) if v >= BSS0]
bss_lo_rtl = [v for v in refs(rtl_lo, 0x6b301c) if v >= BSS0]
bss_lo_c0 = [v for v in refs(0x401000, 0x401108) if v >= BSS0]
f = lambda l: (hex(min(l)), hex(max(l)), len(l)) if l else None
print('BSS references (addr range, count): game code %s | RTL code %s | startup code %s' % (f(bss_lo_game), f(bss_lo_rtl), f(bss_lo_c0)))
# ---- game .data extent (references from game code into the file-backed .data)
dref = [v for v in refs(0x401108, rtl_lo) if dva <= v < BSS0]
print('game code references into .data: %s ; RTL code references into .data: %s' % (f(dref), f([v for v in refs(rtl_lo, 0x6b301c) if dva <= v < BSS0])))

# ---- import thunks: name from the IAT slot
d = pe.d; p0 = pe.pe
def off(r):
    for nm, b, vs, rp, rs in pe.secs:
        if b - pe.base <= r < b - pe.base + max(vs, rs): return rp + r - (b - pe.base)
ia, _ = struct.unpack_from('<II', d, p0 + 24 + 96 + 8); o = off(ia); slots = {}
while struct.unpack_from('<I', d, o + 12)[0]:
    nm = d[off(struct.unpack_from('<I', d, o + 12)[0]):].split(b'\0')[0].decode(); ft = struct.unpack_from('<I', d, o + 16)[0]; oft = struct.unpack_from('<I', d, o)[0] or ft; k = 0
    while struct.unpack_from('<I', d, off(oft) + 4 * k)[0]:
        v = struct.unpack_from('<I', d, off(oft) + 4 * k)[0]
        slots[pe.base + ft + 4 * k] = (nm, d[off(v) + 2:].split(b'\0')[0].decode() if not v & 0x80000000 else 'ord%d' % (v & 0xffff)); k += 1
    o += 20
imp_lo = 0x6b301c
thunks = [(a_, pe.u32(a_ + 2)) for a_ in range(imp_lo, 0x6b3800, 1) if text[a_ - tva:a_ - tva + 2] == b'\xff\x25' and (a_ - imp_lo) % 6 in (0, 2, 4)]
th = {}
a_ = imp_lo
while a_ < 0x6b3764:
    if text[a_ - tva:a_ - tva + 2] == b'\xff\x25': th[a_] = slots.get(pe.u32(a_ + 2)); a_ += 6
    else: a_ += 1
print('import thunks: %d in %#x-%#x; named from the IAT: %d; IAT slots with no thunk: %d' % (len(th), imp_lo, 0x6b3764, sum(1 for v in th.values() if v), len(slots) - len(set(pe.u32(a_ + 2) for a_ in th))))

# ---- which targets do game code's rel32 calls and absolute references hit in the library blocks?
rel_targets = collections.Counter()
try: import capstone                    # plain python3 has no capstone: run this tool again under .venv (2026-11-28)
except ImportError:
    import os as _os, sys as _sys
    _d = _os.path.dirname(_os.path.abspath(__file__)); _v = [p for p in (_d + '/../.venv/bin/python', _d + '/../../.venv/bin/python') if _os.path.exists(p)]
    if not _v or _sys.prefix != _sys.base_prefix: raise
    _os.execv(_v[0], [_v[0]] + (['-I'] if _sys.flags.isolated else []) + _sys.argv)
import capstone
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); md.detail = True
starts = sorted(int(x['start'], 16) for x in csv.DictReader(open(ROOT + '/work/out1000/functions.csv')))
sz = {int(x['start'], 16): int(x['size']) for x in csv.DictReader(open(ROOT + '/work/out1000/functions.csv'))}
n_ins = 0
for s0 in starts:
    if not (0x401108 <= s0 < rtl_lo): continue
    code = pe.read(s0, sz[s0])
    for ins in md.disasm(code, s0):
        n_ins += 1
        b = ins.bytes
        if (b[0] in (0xE8, 0xE9) and ins.size == 5):
            t_ = (ins.address + 5 + struct.unpack_from('<i', b, 1)[0]) & 0xffffffff
            if t_ >= rtl_lo or t_ < 0x401108: rel_targets[t_] += 1
lib_t = {t_: n for t_, n in rel_targets.items() if rtl_lo <= t_ < 0x6b301c}; th_t = {t_: n for t_, n in rel_targets.items() if t_ >= 0x6b301c}; c0_t = {t_: n for t_, n in rel_targets.items() if t_ < 0x401108}
print('game rel32 calls/jumps leaving the game range: %d distinct targets: RTL block %d (%d refs), import thunks %d (%d refs), startup code %d' % (
    len(rel_targets), len(lib_t), sum(lib_t.values()), len(th_t), sum(th_t.values()), len(c0_t)))
rtl_abs = collections.Counter(v for v in refs(0x401108, rtl_lo) if rtl_lo <= v < 0x6b301c or v < 0x401108)
print('game absolute references into the RTL block / startup code: %d distinct targets (%d refs)' % (len(rtl_abs), sum(rtl_abs.values())))
# how many RTL targets fall inside a uniquely found RTL module (so a public symbol name is available)?
scan = [r for r in csv.DictReader(open(ROOT + '/work/rtl_scan.csv')) if r['hits'] == '1' and r['lib'] == 'CW32MT.LIB']
mods = sorted((int(r['addr'], 16), int(r['size']), r['module']) for r in scan); ms = [m[0] for m in mods]
def in_mod(t_):
    k = bisect.bisect_right(ms, t_) - 1
    return k >= 0 and t_ < mods[k][0] + mods[k][1]
print('RTL call targets inside a uniquely found module: %d of %d' % (sum(1 for t_ in lib_t if in_mod(t_)), len(lib_t)))
print('instructions swept in game code: %d' % n_ins)
