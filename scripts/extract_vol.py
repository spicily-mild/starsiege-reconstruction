#!/usr/bin/env python3
"""Extract a Darkstar PVOL volume (as used by Starsiege), stdlib only.

usage: python3 -I extract_vol.py <file.vol> <outdir>
Layout observed in scripts.vol ('PVOL') and the *.ted.vol maps (' VOL', same index format):
  'PVOL' or ' VOL' u32 offset_of_name_table
  repeated 'VBLK' u32 (size | flags<<24) <data>
  'vols' u32 len  NUL-separated file names
  'voli' u32 len  17-byte entries: u32 0, u32 name_offset, u32 vblk_offset, u32 size, u8 compression
Compression 0 (stored) and 3 (Darkstar LZH, used by the Aug 1998 test build) are handled;
other types are reported and skipped.
Names are sanitised to a flat basename so nothing can be written outside outdir.
"""
import sys, os, struct, csv
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
src, od = sys.argv[1], sys.argv[2]
os.makedirs(od, exist_ok=True)
d = open(src, 'rb').read()
assert d[:4] in (b'PVOL', b' VOL'), 'not a Darkstar volume'
# ' VOL' (older variant, used by the multiplayer *.ted.vol maps) has an empty vols/voli pair
# before the real one, so take the last name table and index
s = d.rfind(b'vols'); i = d.rfind(b'voli')
names = d[s + 8:s + 8 + struct.unpack_from('<I', d, s + 4)[0]]
n = struct.unpack_from('<I', d, i + 4)[0] // 17
rows = []
for k in range(n):
    _, no, off, size, comp = struct.unpack_from('<IIIIB', d, i + 8 + 17 * k)
    name = names[no:names.index(b'\0', no)].decode('latin-1')
    safe = os.path.basename(name.replace('\\', '/')) or f'unnamed_{k}'
    assert d[off:off + 4] == b'VBLK'
    if comp == 3:
        from lzh_decode import lzh_decode
        blen = struct.unpack_from('<I', d, off + 4)[0] & 0xFFFFFF
        data = lzh_decode(d[off + 8:off + 8 + blen])[:size]
    elif comp != 0:
        rows.append((name, size, comp, 'skipped: compressed')); continue
    else:
        data = d[off + 8:off + 8 + size]
    open(os.path.join(od, safe), 'wb').write(data)
    rows.append((name, size, comp, 'ok'))
with open(os.path.join(od, '_index.csv'), 'w', newline='') as fh:
    w = csv.writer(fh); w.writerow(['name', 'size', 'compression', 'status']); w.writerows(rows)
print('files', n, 'extracted', sum(1 for r in rows if r[3] == 'ok'))
