"""Probe (2026-11-20, cheap item "guessed names"): for each name in tables/function_names_recon.csv with confidence < 50, the
strings its retail function references (absolute references from the .reloc table into data, read as C strings) and whether one
of them contains the guessed method name or class name (case-insensitive, at least 4 characters). usage: python3 -I scripts/probes/name_strings.py [--misses]"""
import csv, struct, bisect, re, sys
d = open('data/builds/Starsiege_1000_retail.exe', 'rb').read(); pe = struct.unpack_from('<I', d, 0x3c)[0]
n, opt = struct.unpack_from('<H', d, pe + 6)[0], struct.unpack_from('<H', d, pe + 20)[0]; base = struct.unpack_from('<I', d, pe + 52)[0]
S = []
for i in range(n):
    o = pe + 24 + opt + 40 * i; vs, va, rs, rp = struct.unpack_from('<IIII', d, o + 8); S.append((base + va, max(vs, rs), rp, rs))
def off(a):
    for b, sz, rp, rs in S:
        if b <= a < b + rs: return rp + a - b
CODE = (S[0][0], S[0][0] + S[0][1])
rva, rsz = struct.unpack_from('<II', d, pe + 24 + 96 + 40); o = off(base + rva); end = o + rsz; refs = []
while o < end:
    page, bs = struct.unpack_from('<II', d, o)
    if bs < 8: break
    for k in range((bs - 8) // 2):
        e = struct.unpack_from('<H', d, o + 8 + 2 * k)[0]
        if e >> 12 == 3:
            site = base + page + (e & 0xfff)
            if CODE[0] <= site < CODE[1]:
                t = struct.unpack_from('<I', d, off(site))[0]
                if not CODE[0] <= t < CODE[1] and off(t) is not None: refs.append((site, t))
    o += bs
refs.sort(); sites = [r[0] for r in refs]
starts = sorted(set(int(r['addr'], 16) for r in csv.DictReader(open('tables/match_status.csv'))) | set(int(r['addr'], 16) for r in csv.DictReader(open('tables/function_starts_extra.csv'))))
def cstr(t):
    o = off(t); s = d[o:o + 120].split(b'\0')[0]
    return s.decode('latin-1') if len(s) >= 3 and all(32 <= c < 127 for c in s) else None
hit = miss = nostr = 0
for r in csv.DictReader(open('tables/function_names_recon.csv')):
    if int(r['confidence']) >= 50: continue
    a = int(r['addr'], 16); e = starts[bisect.bisect_right(starts, a)]
    strs = [s for s in (cstr(t) for s_, t in refs[bisect.bisect_left(sites, a):bisect.bisect_left(sites, e)]) if s]
    cls, _, meth = r['name'].rpartition('::')
    keys = [k for k in (meth, cls.split('::')[-1]) if len(k) >= 4]
    m = [s for s in strs if any(k.lower() in s.lower() for k in keys)]
    if not strs: nostr += 1; continue
    if m: hit += 1; print('HIT  %s %-45s %s' % (r['addr'], r['name'][:45], ' | '.join(m)[:90]))
    else:
        miss += 1
        if '--misses' in sys.argv: print('MISS %s %-45s %s' % (r['addr'], r['name'][:45], ' | '.join(strs)[:150]))
print('low-confidence names: %d with a confirming string, %d with strings but none matching, %d without strings' % (hit, miss, nostr))
