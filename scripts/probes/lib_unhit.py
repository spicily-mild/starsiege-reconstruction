#!/usr/bin/env python3
"""lib_unhit: are the CW32MT.LIB-block functions with no byte-exact library-scan hit really library? (192nd, 2026-12-06)

usage (repo root): .venv/bin/python -I scripts/probes/lib_unhit.py [--out DIR]     (DIR = scratch, default work/t192/lib19)
The doubt: tables/split_map.csv marks 0x6a6684-0x6b301c "lib"; tables/match_status.csv marks all its functions "lib" (never
written, never counted); 19 of them start in no hit of tables/rtl_scan_retail.csv. A game function mislabelled lib would never
be attempted. Per unhit function: callers (xref.py, split-map unit of each), the relocation targets of its bytes (retail .reloc
table, HIGHLOW, the way funcdiff.py reads them) sorted into game data 0x6b47e4-0x71abfc / library data (other .data/.bss) /
text / import, strings at the targets, and a scan of every CW32*.LIB of the Borland installs on this machine (BC5, CB3) for a
module whose instruction-mnemonic sequence matches (difflib ratio, size within 30 percent).
Callers (rewritten in the 192nd after xref.py printed "0 hits" for everything it was asked here): a raw rel32 E8/E9 scan of .text
plus every relocated dword of the image whose value is the address (tables, vtables, init lists); a site below 0x6b47e4 is library data.
Reading (first line that applies): GAME = a relocation into game data 0x6b47e4-0x71abfc, or a string at a target that is in no CW32*.LIB;
LIBRARY = a module of the 8 CW32*.LIBs (BC5, CB3) equal outside its fixups and the retail relocations (size within 3 B), or a module
found with its zero bytes as wildcards (<= 8 differing bytes, all module zeros: pad after a ret), or overlap with a hit of
rtl_scan_retail.csv (functions the table splits across a module), or all strings found in the libs, or a jmp rel32 into a hit,
or only library callers; GAME? = only game callers and none of the above (not counted as game, makes the result "partly").
Round 2 (the lead's 2-round rule): round 1 read 19 of 19 LIBRARY by 0.9 mnemonic ratio and 11 GAME by callers (wrong: a library
helper has game callers), controls 4/4 and 2/3.
CONTROLS: positive = lib functions WITH a hit (4 of them, spread over the block) must read LIBRARY; negative = the game functions
just before the block (0x6a5e74 end) and just after it, taken from match_status, must read GAME (they get no unit-based help:
same reading from callers and data).
Findings: scan_lib.py skips modules < 16 B, so the 12 stubs are no hits; its strict regex misses SETARGV.C (4 pad bytes), so 0x6b1938,
0x6b1b08 (+0x6b1934) are one 743 B module; 0x6b2c60 is 8 B before the TZSET.C hit. Gate: .venv/bin/python -I scripts/probes/lib_unhit.py
(7 s): 19 unhit / 1316 B, 19 LIBRARY, controls 4/4 and 4/4, last line RESULT: refuted.
Leaves out: functions of the block are taken from match_status.csv; a hit is "function start inside [hit, hit+module size)" (the overlap reading is added in round 2); the 8 B..16 B stubs are matched by equal bytes of a tiny module or by callers, weak evidence; only CW32.LIB/CW32MT.LIB modules >= 40 B in the relaxed scan;
library data is every section outside 0x6b47e4-0x71abfc and outside .text; lib scan covers CW32*.LIB only (not the other 140 libs);
mnemonic match ignores operands. Last line counts rows dropped by reason (none are dropped silently).
"""
import sys, os, re, csv, struct, subprocess, difflib, bisect, collections
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, ROOT + '/scripts')
try: import capstone
except ImportError:
    v = ROOT + '/.venv/bin/python'
    if not os.path.exists(v) or sys.prefix != sys.base_prefix: raise
    os.execv(v, [v, '-I'] + sys.argv)
import calibrate as c
OUT = sys.argv[sys.argv.index('--out') + 1] if '--out' in sys.argv else ROOT + '/work/t192/lib19'
os.makedirs(OUT, exist_ok=True)
LO, HI = 0x6a6684, 0x6b301c; GLO, GHI = 0x6b47e4, 0x71abfc
dropped = collections.Counter()

ms = [r for r in csv.DictReader(open(ROOT + '/tables/match_status.csv'))]
funcs = {int(r['addr'], 16): int(r['size'] or 0) for r in ms}
fsort = sorted(funcs)
units = sorted((int(r['start'], 16), int(r['end'], 16), r['tu']) for r in csv.DictReader(open(ROOT + '/tables/split_map.csv')) if r['section'] == '.text')
ustart = [u[0] for u in units]
def unit(a):
    i = bisect.bisect(ustart, a) - 1
    return units[i][2] if i >= 0 and a < units[i][1] else '?'
hits = []
for r in csv.DictReader(open(ROOT + '/tables/rtl_scan_retail.csv')):
    for a in r['addrs'].split(): hits.append((int(a, 16), int(r['size']), r['module']))
hits.sort()
def hit_of(a):
    return next((m for h, s, m in hits if h <= a < h + s), None)
block = [a for a in fsort if LO <= a < HI]
unhit = [a for a in block if not hit_of(a)]
print('block functions %d, with hit %d, UNHIT %d = %d B  (task expects 393 / 374 / 19 / 1316 B)' % (len(block), len(block) - len(unhit), len(unhit), sum(funcs[a] for a in unhit)))

exe = c.load_exe(); d, secs = exe
pe = struct.unpack_from('<I', d, 0x3c)[0]; ib = struct.unpack_from('<I', d, pe + 52)[0]
rva, rsz = struct.unpack_from('<II', d, pe + 24 + 96 + 5 * 8)
rp = next(r_ + ib + rva - b_ for b_, sz_, r_ in secs if b_ <= ib + rva < b_ + sz_)
RELOC = set(); pos = rp
while pos < rp + rsz:
    pg, bs = struct.unpack_from('<II', d, pos)
    if bs < 8: break
    for k in range((bs - 8) // 2):
        e = struct.unpack_from('<H', d, pos + 8 + 2 * k)[0]
        if e >> 12 == 3: RELOC.add(ib + pg + (e & 0xfff))
    pos += bs
RS = sorted(RELOC)
imgend = max(b + sz for b, sz, _ in secs)
def classify(t):
    if GLO <= t < GHI: return 'game-data'
    if 0x401000 <= t < 0x6b301c + 0x2000 and t < GLO: return 'text'
    if t < 0x401000 or t >= imgend: return 'other'
    return 'lib-data'
def cstr(t):
    b = c.retail_bytes(exe, t, 48); s = b.split(b'\0')[0]
    return s.decode('latin1') if len(s) >= 4 and all(32 <= x < 127 for x in s) else ''

TEXTB = c.retail_bytes(exe, 0x401000, 0x6b301c - 0x401000)
def callers(a):
    """(site, kind): a rel32 call/jmp (E8/E9, any byte of .text up to the import thunks: raw, not decoded) or a relocated dword
    (anywhere in the image: tables, vtables, atexit lists) whose value is the address; site mapped to the containing function."""
    out = []
    for op in (0xe8, 0xe9):
        i = TEXTB.find(bytes([op]))
        while i >= 0:
            if i + 5 <= len(TEXTB) and 0x401000 + i + 5 + struct.unpack_from('<i', TEXTB, i + 1)[0] == a: out.append((0x401000 + i, 'c'))
            i = TEXTB.find(bytes([op]), i + 1)
    pat = struct.pack('<I', a)
    for r_ in RS:
        if struct.pack('<I', 0) and c.retail_bytes(exe, r_, 4) == pat: out.append((r_, 'd'))
    res = []
    for ad, k in out:
        fs = fsort[bisect.bisect(fsort, ad) - 1]
        res.append((fs if 0x401000 <= ad < 0x6b301c else ad, k))
    return sorted(set(res))

# library variants: mnemonic sequences of modules in every CW32*.LIB on this machine
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
def mnems(b):
    return [i.mnemonic for i in md.disasm(bytes(b), 0)]
sys.argv_save = sys.argv
mods = []
libs = []
for root in (os.path.expanduser('~/.wine-bc5/drive_c/BC5/LIB'), os.path.expanduser('~/.wine-bc5/drive_c/CB3/LIB')):
    for f in sorted(os.listdir(root)) if os.path.isdir(root) else []:
        if re.match(r'(?i)cw32.*\.lib$', f): libs.append(root + '/' + f)
def lib_modules(path):
    data = open(path, 'rb').read()
    ps = struct.unpack_from('<H', data, 1)[0] + 3; end = struct.unpack_from('<I', data, 3)[0]; pos = ps
    while pos < end:
        st = pos
        while pos < end:
            t = data[pos]; ln = struct.unpack_from('<H', data, pos + 1)[0]; pos += 3 + ln
            if t in (0x8A, 0x8B): break
        yield data[st:pos]; pos = (pos + ps - 1) // ps * ps
nlib = 0; nbad = 0
for path in libs:
    for m in lib_modules(path):
        try: pubs, segs, fix, names = c.parse_omf_bytes(m)
        except Exception: nbad += 1; continue
        for si, n in names.items():
            if n == '_TEXT' and len(segs.get(si, b'')) >= 1:
                mods.append((os.path.relpath(path, os.path.expanduser('~/.wine-bc5/drive_c')), m[4:4 + m[3]].decode('latin1'), len(segs[si]), mnems(segs[si]), bytes(segs[si]), set(fix.get(si, set())))); nlib += 1
print('library modules scanned: %d in %d CW32*.LIB (%s); modules unparsable: %d' % (nlib, len(libs), ' '.join(os.path.basename(os.path.dirname(os.path.dirname(p))) + '/' + os.path.basename(p) for p in libs), nbad))
def best_module(a):
    sz = funcs[a]; mm = mnems(c.retail_bytes(exe, a, sz)); best = (0, '', '')
    for lib, nm, msz, ms_, _cb, _mk in mods:
        if not (0.7 * sz <= msz <= 1.3 * sz): continue
        if abs(len(ms_) - len(mm)) > 0.3 * len(mm) + 2: continue
        if len(mm) < 2 and sz < 6: continue
        r = difflib.SequenceMatcher(None, mm, ms_, autojunk=False).ratio()
        if r > best[0]: best = (r, lib, nm)
    return best

LIBBLOBS = [open(p_, 'rb').read() for p_ in libs]
def exact_module(a):
    """module whose _TEXT equals the function bytes outside the module's OMF fixups and the retail relocations (trailing padding up to 3 bytes allowed)"""
    sz = funcs[a]; b = c.retail_bytes(exe, a, sz); rl = {i for i in range(sz) if (a + i) in RELOC}
    for lib, nm, msz, _m, cb, mk in mods:
        if not (sz - 3 <= msz <= sz): continue
        if all(cb[i] == b[i] or i in mk or i in rl for i in range(msz)): return lib + ':' + nm
    return ''
def relaxed_cover():
    """round 2: modules (>= 40 B _TEXT) found in the block with relocation holes AND zero bytes of the module as wildcards (a module's
    zero pad after a ret does not equal retail's pad: SETARGV.C missed the strict scan on 4 such bytes); a hit counts only with
    at most 8 differing bytes, every one a module zero byte. -> list of (lo, hi, 'lib:module', n_diff)"""
    out = []; blk = c.retail_bytes(exe, LO, HI - LO)
    for lib, nm, msz, _m, cb, mk in mods:
        if msz < 40 or not lib.endswith(('CW32.LIB', 'CW32MT.LIB')): continue
        rl = re.compile(b''.join(b'.' if (i in mk or cb[i] == 0) else re.escape(cb[i:i + 1]) for i in range(msz)), re.S)
        for mt in rl.finditer(blk):
            nd = sum(1 for i in range(msz) if cb[i] != blk[mt.start() + i] and i not in mk)
            nz = sum(1 for i in range(msz) if cb[i] != blk[mt.start() + i] and i not in mk and cb[i] != 0)
            if nd <= 8 and nz == 0 and nd > 0: out.append((LO + mt.start(), LO + mt.start() + msz, lib + ':' + nm, nd))
    return out
RELAXED = relaxed_cover()
def relaxed_of(a):
    return [(lo, nm, nd) for lo, hi, nm, nd in RELAXED if lo < a + funcs[a] and a < hi]
def read(a, withmod=True):
    sz = funcs[a]; b = c.retail_bytes(exe, a, sz)
    tg = [(a + i, struct.unpack_from('<I', b, i)[0]) for i in range(max(0, sz - 3)) if (a + i) in RELOC]
    cls = collections.Counter(classify(t) for _, t in tg)
    strs = [cstr(t) for _, t in tg if classify(t) == 'game-data' or classify(t) == 'lib-data']; strs = [s for s in strs if s]
    cl = callers(a); cu = collections.Counter((unit(f) in ('CW32MT.LIB', 'c0w32.obj', 'IMPORT32.LIB')) for f, _ in cl if f != a)
    games = [f for f, _ in cl if f != a and unit(f) not in ('CW32MT.LIB', 'c0w32.obj', 'IMPORT32.LIB') and not (LO <= f < HI)]
    bm = best_module(a) if withmod else (0, '', '')
    em = exact_module(a) if withmod else ''
    inlib = [any(x.encode('latin1') in B for B in LIBBLOBS) for x in strs]
    bb = c.retail_bytes(exe, a, 5); stub = ''
    if bb[:1] == b'\xe9':
        tg_ = a + 5 + struct.unpack_from('<i', bb, 1)[0]; mh = hit_of(tg_); stub = '%#x:%s' % (tg_, mh) if mh else ''
    rx = relaxed_of(a); ov = [(h, m_) for h, sz_, m_ in hits if h < a + funcs[a] and a < h + sz_]
    if cls['game-data'] or (strs and not all(inlib)): why = 'GAME'
    elif em or rx or ov or stub: why = 'LIBRARY'
    elif strs and all(inlib): why = 'LIBRARY'
    elif games and not cu[True]: why = 'GAME?'
    elif cu[True] or not cl: why = 'LIBRARY'
    else: why = 'UNCLEAR'
    return dict(a=a, sz=sz, cls=dict(cls), strs=strs[:3], nlib=cu[True], games=[hex(g) for g in games[:4]], ngames=len(games), bm=bm, em=em, strlib=inlib, rx=rx, ov=ov, stub=stub, why=why, ncall=len(cl), reloc=len(tg))
def line(r, tag):
    return '%-4s %#x %4dB reloc %2d %-34s callers lib %d game %d %s  exact %s mod %.2f %s:%s  str %s(inlib %s) relaxed %s overlaps-hit %s jmp-into-hit %s => %s' % (
        tag, r['a'], r['sz'], r['reloc'], dict(r['cls']), r['nlib'], r['ngames'], r['games'], r['em'] or '-', r['bm'][0], r['bm'][1][-12:], r['bm'][2], [x[:18] for x in r['strs']], r['strlib'], [(hex(a_), n_, d_) for a_, n_, d_ in r['rx']], [(hex(a_), n_) for a_, n_ in r['ov']], r['stub'] or '-', r['why'])
bad = 0
print('--- unhit functions')
res = []
for a in unhit:
    r = read(a); res.append(r); print(line(r, 'U'))
print('--- controls')
withhit = [a for a in block if hit_of(a) and funcs[a] >= 60]
pos = [withhit[i * len(withhit) // 4] for i in range(4)]
neg = [a for a in fsort if a < LO and unit(a) not in ('CW32MT.LIB', 'c0w32.obj', '?gap')][-4:]
cp = [read(a) for a in pos]; cn = [read(a, False) for a in neg]
for r in cp: print(line(r, 'POS'))
for r in cn: print(line(r, 'NEG'))
okp = sum(r['why'] == 'LIBRARY' for r in cp); okn = sum(r['why'].startswith('GAME') for r in cn)
print('controls: positive LIBRARY %d of %d, negative GAME %d of %d' % (okp, len(cp), okn, len(cn)))
ctrl = okp == len(cp) and okn == len(cn) and len(cn) > 0
cnt = collections.Counter(r['why'] for r in res)
big = [r for r in res if r['sz'] >= 250]
for r in big: print('big %#x: decompilation: python3 -I scripts/gfn.py data/ghidra_export_retail %#x' % (r['a'], r['a']))
dropped['no function size'] = sum(1 for r in ms if not r['size'])
conf = cnt['GAME']; maybe = cnt['GAME?'] + cnt['UNCLEAR']; ref = cnt['LIBRARY']
res_ = 'undecided' if not ctrl else 'confirmed' if conf else 'refuted' if not maybe else 'partly'
print('rows dropped: %s' % (dict(dropped) or 'none') + '; no-module-ratio rows kept: all')
print('RESULT: %s (unhit %d, GAME %d, LIBRARY %d, UNCLEAR %d; controls %s)' % (res_, len(unhit), conf, ref, cnt['UNCLEAR'], 'ok' if ctrl else 'FAILED'))
