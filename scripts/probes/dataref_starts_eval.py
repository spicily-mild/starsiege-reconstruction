"""Probe (2026-11-20, cheap item "function starts no call reaches"): code addresses referenced from DATA sections (vtable slots,
function-pointer tables; .reloc entries whose site is outside .text) as function starts. Scored inside swapped code
(tables/split_verified.csv ranges), where every function start is known (tables/match_status.csv rows there are the relinked
functions): precision = targets that are a known start. Then counts the new starts it would add in unswapped code (inside a row).
usage: python3 -I scripts/probes/dataref_starts_eval.py [--csv OUT]   (OUT: addr,evidence rows of the candidates in unswapped code)"""
import csv, struct, bisect, sys
d = open('data/builds/Starsiege_1000_retail.exe', 'rb').read(); pe = struct.unpack_from('<I', d, 0x3c)[0]
n, opt = struct.unpack_from('<H', d, pe + 6)[0], struct.unpack_from('<H', d, pe + 20)[0]; base = struct.unpack_from('<I', d, pe + 52)[0]
S = []
for i in range(n):
    o = pe + 24 + opt + 40 * i; vs, va, rs, rp = struct.unpack_from('<IIII', d, o + 8); S.append((d[o:o+8].rstrip(b'\0').decode(), base + va, max(vs, rs), rp, rs))
def off(a):
    for nm, b, sz, rp, rs in S:
        if b <= a < b + rs: return rp + a - b
def sec(a):
    for nm, b, sz, rp, rs in S:
        if b <= a < b + sz: return nm
CODE = (S[0][1], S[0][1] + S[0][2])
rva, rsz = struct.unpack_from('<II', d, pe + 24 + 96 + 40); o = off(base + rva); end = o + rsz; tg = {}
while o < end:
    page, bs = struct.unpack_from('<II', d, o)
    if bs < 8: break
    for k in range((bs - 8) // 2):
        e = struct.unpack_from('<H', d, o + 8 + 2 * k)[0]
        if e >> 12 == 3:
            site = base + page + (e & 0xfff)
            if not CODE[0] <= site < CODE[1] and off(site) is not None:
                t = struct.unpack_from('<I', d, off(site))[0]
                if CODE[0] <= t < CODE[1]: tg.setdefault(t, site)
    o += bs
rows = sorted((int(r['addr'], 16), int(r['size']), r['status']) for r in csv.DictReader(open('tables/match_status.csv', errors='replace')))
starts = [r[0] for r in rows]; ss = set(starts) | {int(r['addr'], 16) for r in csv.DictReader(open('tables/function_starts_extra.csv'))}
ver = sorted((int(r['text_start'], 16), int(r['text_end'], 16)) for r in csv.DictReader(open('tables/split_verified.csv')))
vs = [v[0] for v in ver]
def swapped(a):
    i = bisect.bisect_right(vs, a) - 1
    return i >= 0 and a < ver[i][1]
tp = sorted(int(r['tpid'], 16) for r in csv.DictReader(open('tables/rtti_classes_retail.csv')) if r['tpid'])   # round 2: not into a type descriptor
def in_tpid(t):
    i = bisect.bisect_right(tp, t) - 1
    return i >= 0 and t - tp[i] < 0x40
tg = {t: s_ for t, s_ in tg.items() if not in_tpid(t) and d[off(t)] != 0}
inn = [t for t in tg if swapped(t)]; good = [t for t in inn if t in ss]
print('data-referenced code addresses: %d; inside swapped code %d, of them known starts %d (precision %.1f%%)' % (len(tg), len(inn), len(good), 100.0 * len(good) / max(1, len(inn))))
bad = sorted(t for t in inn if t not in ss)[:8]
print('  not a start (first 8):', ', '.join('%#x<-%#x(%s)' % (t, tg[t], sec(tg[t])) for t in bad))
new = []
for t in sorted(tg):
    if swapped(t) or t in ss: continue
    i = bisect.bisect_right(starts, t) - 1
    if i >= 0 and t < rows[i][0] + rows[i][1] and rows[i][2] != 'lib': new.append(t)
print('candidates in unswapped code, strictly inside a status row: %d' % len(new))
if '--csv' in sys.argv:
    w = csv.writer(open(sys.argv[sys.argv.index('--csv') + 1], 'w', newline=''), lineterminator='\n'); w.writerow(['addr', 'evidence'])
    for t in new: w.writerow(['%#x' % t, 'referenced from %s %#x' % (sec(tg[t]), tg[t])])
