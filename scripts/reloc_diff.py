"""Relocation entries that only retail or only the relink has (the verdict's `relocation entries: same set False`), with the
target dword each one holds in retail. A run of retail-only entries into one place = delinked code whose reference into a
swapped object lost its symbol (fifteenth session: Glide code -> GFXMetrics, the delinker's `absolute references with no symbol`).
usage: python3 -I scripts/reloc_diff.py [RELINK_EXE]   (default: the exe in $SS_RELINK or work/retail_relink/)
  Next step for a target: `.venv/bin/python -I scripts/xref.py TARGET` (who uses it), `grep 'miss at' work/m4/all.log`."""
import glob, os, struct, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
RETAIL = ROOT + '/data/builds/Starsiege_1000_retail.exe'
def pe(p):
    d = open(p, 'rb').read(); o = struct.unpack_from('<I', d, 0x3c)[0]; n = struct.unpack_from('<H', d, o + 6)[0]
    oh = struct.unpack_from('<H', d, o + 20)[0]; base = struct.unpack_from('<I', d, o + 52)[0]
    secs = [struct.unpack_from('<8sIIII', d, o + 24 + oh + 40 * i) for i in range(n)]
    def off(rva):
        for _, vs, va, rs, ra in secs:
            if va <= rva < va + rs: return ra + rva - va
    rva, sz = struct.unpack_from('<II', d, o + 24 + 136); q = off(rva); end = q + sz; S = set()
    while q < end:
        page, bs = struct.unpack_from('<II', d, q)
        if bs == 0: break
        for k in range((bs - 8) // 2):
            e = struct.unpack_from('<H', d, q + 8 + 2 * k)[0]
            if e >> 12: S.add(base + page + (e & 0xfff))
        q += bs
    u32 = lambda va: struct.unpack_from('<I', d, off(va - base))[0]
    return S, sz, u32
args = [a for a in sys.argv[1:] if not a.startswith('--')]
rel = args[0] if args else (glob.glob(ROOT + '/' + os.environ.get('SS_RELINK', 'work/retail_relink').rstrip('/') + '/*.exe') or [None])[0]
if not rel: sys.exit('no relinked exe found; give its path')
a, sa, ua = pe(RETAIL); b, sb, ub = pe(rel)
print('relocation table: retail %#x B, relink %#x B; entries %d / %d' % (sa, sb, len(a), len(b)))
for title, only, u in (('only in retail', sorted(a - b), ua), ('only in the relink', sorted(b - a), ub)):
    print('%s: %d' % (title, len(only)))
    tg = {}
    for x in only: tg.setdefault(u(x) & ~0xff, []).append(x)
    for t, xs in sorted(tg.items(), key=lambda kv: -len(kv[1]))[:10]:
        print('  %3d entries -> targets near %#x (e.g. at %s)' % (len(xs), t, ', '.join('%#x' % x for x in xs[:4])))
