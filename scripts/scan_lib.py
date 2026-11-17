"""Find Borland library/startup modules inside an exe: which RTL objects were linked, and where.

usage: python3 -I scripts/scan_lib.py <exe> <out.csv> <lib-or-obj> [<lib-or-obj> ...]
Each OMF module of each .LIB (page-aligned, THEADR..MODEND) or single .OBJ is parsed with calibrate.parse_omf_bytes;
its _TEXT bytes are searched in the exe's .text with relocation (FIXUPP) holes as wildcards.
Writes out.csv: lib, module, size, hits, addr (first hit), addrs (up to 4).  size is the _TEXT size; modules
with < 16 bytes of code are skipped (too short to be unique).  A match is evidence of linkage, not proof: short or
very common code sequences can hit several places (see `hits`)."""
import sys, os, re, struct, csv
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import calibrate as c

exe, out = sys.argv[1], sys.argv[2]
d, secs = c.load_exe()   # uses EXE from calibrate; keep arg for the record
text = None
for b, sz, rp in secs:
    if b == 0x401000: text = (b, d[rp:rp + sz])
base, tb = text

def modules(path):
    data = open(path, 'rb').read()
    if data[0] == 0xF0:  # library
        ps = struct.unpack_from('<H', data, 1)[0] + 3
        end = struct.unpack_from('<I', data, 3)[0]
        pos = ps
        while pos < end:
            st = pos
            while pos < end:
                t = data[pos]; ln = struct.unpack_from('<H', data, pos + 1)[0]; pos += 3 + ln
                if t in (0x8A, 0x8B): break
            yield data[st:pos]
            pos = (pos + ps - 1) // ps * ps
    else:
        yield data

def header_name(m):
    ln = m[3]; return m[4:4 + ln].decode('latin1')

rows = []
for path in sys.argv[3:]:
    lib = os.path.basename(path)
    for m in modules(path):
        try: pubs, segs, fix, names = c.parse_omf_bytes(m)
        except Exception as e: continue
        nm = header_name(m)
        for si, n in names.items():
            if n != '_TEXT' or len(segs.get(si, b'')) < 16: continue
            code = bytes(segs[si]); mask = fix.get(si, set())
            pat = b''.join(b'.' if i in mask else re.escape(code[i:i + 1]) for i in range(len(code)))
            hits = [mt.start() for mt in re.finditer(pat, tb, re.S)]
            rows.append([lib, nm, len(code), len(hits), hex(base + hits[0]) if hits else '',
                         ' '.join(hex(base + h) for h in hits[:4])])
with open(out, 'w', newline='') as fh:
    w = csv.writer(fh, lineterminator='\n'); w.writerow(['lib', 'module', 'size', 'hits', 'addr', 'addrs']); w.writerows(rows)
import collections
agg = collections.defaultdict(lambda: [0, 0, 0])
for l, n, sz, h, a, _ in rows:
    g = agg[l]; g[0] += 1; g[1] += h > 0; g[2] += sz if h == 1 else 0
for l, (n, f, b) in agg.items(): print('%-14s modules %4d  found %4d  unique-hit bytes %7d' % (l, n, f, b))
