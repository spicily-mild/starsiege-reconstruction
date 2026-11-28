"""Probe (2026-11-20, cheap item P1 step 3): which paired functions changed from retail 1.000 to the 1.002 patch exe, and which
patch notes (tables/patch_notes.csv, version 1.002) name a changed function. Pairs: work/p1/pairs_1000_1002.csv (crossbuild_match.py
on analyze_binary + extract_rtti outputs, see work/p1/run.sh). A pair is `same` when every instruction is equal with absolute
addresses (>= 0x400000) masked and branch/call targets compared as offsets from the function start.
usage: .venv/bin/python -I scripts/probes/patch_step_diff.py [--csv OUT]"""
import csv, re, struct, sys, collections
try: import capstone                    # plain python3 has no capstone: run this tool again under .venv (2026-11-28)
except ImportError:
    import os as _os, sys as _sys
    _d = _os.path.dirname(_os.path.abspath(__file__)); _v = [p for p in (_d + '/../.venv/bin/python', _d + '/../../.venv/bin/python') if _os.path.exists(p)]
    if not _v or _sys.prefix != _sys.base_prefix: raise
    _os.execv(_v[0], [_v[0]] + (['-I'] if _sys.flags.isolated else []) + _sys.argv)
import capstone
def load(p):
    d = open(p, 'rb').read(); pe = struct.unpack_from('<I', d, 0x3c)[0]
    n, opt = struct.unpack_from('<H', d, pe + 6)[0], struct.unpack_from('<H', d, pe + 20)[0]; base = struct.unpack_from('<I', d, pe + 52)[0]
    secs = []
    for i in range(n):
        o = pe + 24 + opt + 40 * i; vs, va, rs, rp = struct.unpack_from('<IIII', d, o + 8); secs.append((base + va, rs, rp))
    def rd(a, k):
        for b, rs, rp in secs:
            if b <= a < b + rs: return d[rp + a - b: rp + a - b + k]
        return b''
    return rd
A, B = load('data/builds/Starsiege_1000_retail.exe'), load('data/builds/Starsiege_1002_patch.exe')
fa = {int(r['start'], 16): int(r['size'], 0) for r in csv.DictReader(open('work/p1/out_1000_retail/functions.csv'))}
fb = {int(r['start'], 16): int(r['size'], 0) for r in csv.DictReader(open('work/p1/out_1002_patch/functions.csv'))}
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
def norm(rd, a, n):
    out = []
    for i in md.disasm(rd(a, n), a):
        op = i.op_str
        if i.mnemonic.startswith('j') or i.mnemonic == 'call':
            m = re.fullmatch(r'0x([0-9a-f]+)', op)
            if m:
                t = int(m.group(1), 16); op = ('+%x' % (t - a)) if a <= t < a + n else 'EXT'
        op = re.sub(r'0x[0-9a-f]{6,}', lambda m: 'ADDR' if int(m.group(0), 16) >= 0x400000 else m.group(0), op)
        out.append(i.mnemonic + ' ' + op)
    return out
changed = []; same = 0
for r in csv.DictReader(open('work/p1/pairs_1000_1002.csv')):
    a, b = int(r['addr_A'], 16), int(r['addr_B'], 16)
    if a not in fa or b not in fb: continue
    x, y = norm(A, a, fa[a]), norm(B, b, fb[b])
    if x == y: same += 1
    else: changed.append((a, b, fa[a], fb[b], r['method']))
print('pairs compared: %d same, %d changed' % (same, len(changed)))
notes = [r for r in csv.DictReader(open('tables/patch_notes.csv')) if r['version'] == '1.002']
ch = {c[0] for c in changed}; noteof = {}
for r in notes:
    import bisect
    fs = sorted(fa)
    ads = set()
    for x in re.findall(r'0x[0-9a-f]{6}', r['retail_functions']):             # round 2: the function that CONTAINS the address
        v = int(x, 16); i = bisect.bisect_right(fs, v) - 1
        if i >= 0 and v < fs[i] + fa[fs[i]]: ads.add(fs[i])
    hit = sorted(ads & ch)
    for h in hit: noteof.setdefault(h, []).append(r['note'])
    print('note: %-60s listed %d, changed %s' % (r['note'][:60], len(ads), ' '.join('%#x' % h for h in hit) or '-'))
if '--csv' in sys.argv:
    w = csv.writer(open(sys.argv[sys.argv.index('--csv') + 1], 'w', newline=''), lineterminator='\n')
    w.writerow(['addr_1000', 'addr_1002', 'size_1000', 'size_1002', 'pair_method', 'note'])
    for c in changed: w.writerow(['%#x' % c[0], '%#x' % c[1], c[2], c[3], c[4], ' / '.join(noteof.get(c[0], [])) or 'none'])
