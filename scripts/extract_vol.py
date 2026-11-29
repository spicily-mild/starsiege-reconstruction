#!/usr/bin/env python3
"""Extract a Darkstar PVOL volume (as used by Starsiege), stdlib only.

usage: python3 -I extract_vol.py <file.vol> <outdir> [--salvage]
Layout observed in scripts.vol ('PVOL') and the *.ted.vol maps (' VOL', same index format):
  'PVOL' or ' VOL' u32 offset_of_name_table
  repeated 'VBLK' u32 (size | flags<<24) <data>
  'vols' u32 len  NUL-separated file names
  'voli' u32 len  17-byte entries: u32 0, u32 name_offset, u32 vblk_offset, u32 size, u8 compression
Compression 0 (stored) and 3 (Darkstar LZH, used by the Aug 1998 test build) are handled;
other types are reported and skipped.
Names are sanitised to a flat basename so nothing can be written outside outdir.

2026-11-28 (the archive's note of 2026-11-23, answered in N-050):
- A volume whose name table lies past the end of the file is TRUNCATED (both "subsection not found" cases the archive met:
  Malengine_Arena.ted.vol, 131,072 B of a volume of more than 598,556 B (its name table starts there), already so in malengine_arena.zip of 2005; temptress.vol, a
  Wayback capture cut at 49,152 B of more than 65,620 B). Without the name table no member has a name: the tool says so on stderr
  ("truncated volume: ...") and exits 1. --salvage writes the whole VBLK blocks instead as block_NN.<tag> (tag = the
  block's first four bytes, e.g. GBLK, PBMP) with status "salvaged: no name"; a block cut by the end is not written.
- A file that is not 'PVOL'/' VOL' (Earthsiege 1 and 2, the Red Baron/A-10 family, Dr. Ed) is an older Dynamix format:
  out of scope, reported as "not a Darkstar volume" as before, now with its first four bytes.
- Two members with one base name (e.g. a\\x.cs and b\\x.cs) used to overwrite each other. The first keeps its base name;
  a later one is written as <dir>__<name> (no folder: <n>__<name>). _index.csv has a new last column `file` (the name written; empty if skipped).
Gate: every loose .vol held in data/ and the archive's folders gives the same files and the same first four
_index.csv columns as before: 935 distinct volumes, 854 byte-identical, 81 refused by both (79 not Darkstar, the 2 truncated),
0 different (scripts/probes/extract_vol_gate.py, 2026-11-28). No held volume has a shared base name; that path is tested on a
made volume only (a\\x.cs, b\\x.cs, X.CS -> x.cs, b__x.cs, 2__X.CS).
"""
import sys, os, struct, csv
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
args = [a for a in sys.argv[1:] if not a.startswith('--')]
salvage = '--salvage' in sys.argv[1:]
if len(args) != 2:
    sys.exit(__doc__.split('\n\n')[0] + '\nusage: python3 -I extract_vol.py <file.vol> <outdir> [--salvage]')
src, od = args
d = open(src, 'rb').read()
if len(d) < 8 or d[:4] not in (b'PVOL', b' VOL'):
    sys.exit(f'AssertionError: not a Darkstar volume (first bytes {d[:4]!r}, {len(d)} B)')
os.makedirs(od, exist_ok=True)


def write_index(rows):
    with open(os.path.join(od, '_index.csv'), 'w', newline='') as fh:
        w = csv.writer(fh); w.writerow(['name', 'size', 'compression', 'status', 'file']); w.writerows(rows)


table_at = struct.unpack_from('<I', d, 4)[0]
if table_at + 8 > len(d):
    blocks, o = [], 8
    while o + 8 <= len(d) and d[o:o + 4] == b'VBLK':
        blen = struct.unpack_from('<I', d, o + 4)[0] & 0xFFFFFF
        blocks.append((o, blen, o + 8 + blen <= len(d)))
        o = (o + 8 + blen + 3) & ~3
    whole = sum(1 for b in blocks if b[2])
    msg = (f'truncated volume: name table at {table_at:#x}, file ends at {len(d):#x} ({len(d)} B); '
           f'{whole} whole blocks, {len(blocks) - whole} cut, no member names')
    if not salvage:
        sys.exit(msg + ' (--salvage writes the whole blocks)')
    rows = []
    for k, (o, blen, ok) in enumerate(blocks):
        if not ok:
            rows.append((f'block_{k:02d}', blen, '', 'cut by the end of the file', '')); continue
        tag = ''.join(c if c.isalnum() else '_' for c in d[o + 8:o + 12].decode('latin-1')) or 'bin'
        fn = f'block_{k:02d}.{tag}'
        open(os.path.join(od, fn), 'wb').write(d[o + 8:o + 8 + blen])
        rows.append((fn, blen, '', 'salvaged: no name', fn))
    write_index(rows)
    print(msg); print('salvaged', whole); sys.exit(0)

# ' VOL' (older variant, used by the multiplayer *.ted.vol maps) has an empty vols/voli pair
# before the real one, so take the last name table and index
s = d.rfind(b'vols'); i = d.rfind(b'voli')
names = d[s + 8:s + 8 + struct.unpack_from('<I', d, s + 4)[0]]
n = struct.unpack_from('<I', d, i + 4)[0] // 17
rows, used = [], set()
for k in range(n):
    _, no, off, size, comp = struct.unpack_from('<IIIIB', d, i + 8 + 17 * k)
    name = names[no:names.index(b'\0', no)].decode('latin-1')
    parts = [p for p in name.replace('\\', '/').split('/') if p not in ('', '.', '..')]
    safe = parts[-1] if parts else f'unnamed_{k}'
    if safe.lower() in used:                      # case-blind: the exchange and Windows folders ignore case
        safe = '__'.join(parts) if len(parts) > 1 else f'{k}__{safe}'
        while safe.lower() in used:
            safe = f'{k}__{safe}'
    assert d[off:off + 4] == b'VBLK'
    if comp == 3:
        from lzh_decode import lzh_decode
        blen = struct.unpack_from('<I', d, off + 4)[0] & 0xFFFFFF
        data = lzh_decode(d[off + 8:off + 8 + blen])[:size]
    elif comp != 0:
        rows.append((name, size, comp, 'skipped: compressed', '')); continue
    else:
        data = d[off + 8:off + 8 + size]
    used.add(safe.lower())
    open(os.path.join(od, safe), 'wb').write(data)
    rows.append((name, size, comp, 'ok', safe))
write_index(rows)
print('files', n, 'extracted', sum(1 for r in rows if r[3] == 'ok'))
