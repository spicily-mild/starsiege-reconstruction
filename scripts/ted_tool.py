#!/usr/bin/env python3
"""Dump and check Starsiege terrain volumes (.ted.vol), their GridFile (.dtf) and GridBlocks (.dtb), retail 1.000.

usage:  python3 -I ted_tool.py dump  FILE.ted.vol|FILE.dtf|FILE.dtb [OUT.json] [--grid]
        python3 -I ted_tool.py check FILE.ted.vol [...]   (parse every member to its last byte; one line per file)
        python3 -I ted_tool.py heights FILE.ted.vol OUT.csv   (the whole terrain as one height grid: x, y, metres)
Standard library only (with lzh_decode.py and vol_hash.py beside it). Written 2026-11-25 for the lab's request L-014.
A reader only; a writer only on the owner's word (2026-11-22: terrain tools after the reconstruction).

Formats (read from our retail-form copies recon/terrain/code/grdFile.cpp and grdBlock.cpp, both swapped into the byte-identical
relink; the Tribes form of both readers is the same):
  object header   FOURCC tag, u32 size (bytes after this field), u32 version (Persistent::VersionedBase); an odd size is
                  followed by one 0 pad byte (as in .mis, mis_tool.py)
  GridFile  'GFIL' v1:  string matListName (u32 length, bytes); i32 lastBlockId, detailCount, scale (shift: square = 1<<scale m);
            Box3F bounds (6 floats); Point2I origin; GridRange<float> heightRange (min, max); Point2I size (in blocks);
            i32 blockPattern (v1 only: 0 OneBlockMapsToAll, 1 EachBlockUnique, 2 MosaicBlockPattern1);
            blockMap: size.x*size.y i32 block ids (row by row); GridBlockList: i32 count, per entry i32 blockId + string name
  GridBlock 'GBLK' v5:  char nameId[16]; i32 detailCount; i32 lightScale; GridRange<float> heightRange; Point2I size (squares);
            heights: compressed block of (size.x+1)*(size.y+1) floats (row by row, y outer);
            materials: compressed block of size.x*size.y {u8 flags, u8 index} (flags: bits 0-2 rotate/flipX/flipY, 3-5 empty level,
            64 Edit, 128 Corner; index into the .dml material list);
            pin maps (v>=2): 11 x (u16 size, bytes); light map (lightScale != -1): compressed block of ((size.x<<lightScale)+1)^2 u16;
            v>4: i32 hiresLightMapSize + bytes (already LZH); v>=3: i32 hrlm version, then (version > 0) i32 count, and when the
            version is 3 (GridHrlmList::Version) i32 colorPool, indexTable, treeTable sizes and their data (not decoded here:
            the tool stops with an error if a block has hi-res light maps, so nothing is silently skipped).
  compressed block = i32 size, then a Darkstar LZH stream (LZHWStream); MEASURED here, not read from the writer: the next field
            starts at ceil(bits used / 8) + 1 bytes after the stream start (the writer's flush ends with one more byte).
  Versions 1-3: heights as the top row, then per middle row a float scale, the leading height, size.x-1 signed bytes (delta
            from the left neighbour times scale) and the trailing height, then the bottom row; materials and light map uncompressed.
  Unread by retail: hrlm versions 0, 1 and 2 still carry 12 or 16 zero bytes (the writer always writes count and the three pool
            sizes; the reader takes them only for version 3): kept as "hrlm_unread".
  The pad byte after an odd object is filler, not always 0: kept as "pad_byte" when it is not 0.
JSON: {"format": "ted_tool 1", "file": ..., "members": [{name, size, compression, sha256, ...}], "grid_file": {...},
"blocks": [{name, detailCount, lightScale, heightRange, size, height_stats, material_counts, pin_map_sizes, light_map: bytes,
...}]}; with --grid each block also has "heights" (rows of floats, y outer) and "materials" (rows of [flags, index]).

Gate (2026-11-25): `check` over every .ted.vol held under data/ (441 files, 157 distinct by sha256; install1000, the archive, the
picks, the 1998 test builds, a Tribes copy): 157 of 157 parse to the last byte of every member (5,120 blocks: version 5 3,008,
4 1,248, 3 736, 1 128; every grid file v1, 12x12, Mosaic pattern 2); every version 4-5 block's stored height range equals the
min/max of its decoded heights. Version 1-3 blocks store a looser range (lossy deltas), so the decode was proved apart:
cin_CD v3 (picks) against its v4 resave (archive): 135,200 of 135,200 heights within 1 mm. `heights` on DM_City_on_the_Edge:
769 x 769 points; at all 132 east seams the edge column of one block equals the first column of the next (0 m).
Sizes checked afterwards in Dynamix's June 1999 debug build (darkstar/Terrain/dmgrd.pdb, scripts/probes/msvc1999_check.py type):
GridBlock::nameId char[16], Height 4 B (float), Material 2 B (flags, index), pinMap 11 pointers, HiresLightMap 12 B; GridFile
fields in the order the reader takes them. (GridBlock is 272 B there and in 1.004, 268 B in retail 1.000; no stored field depends on it.)
Not proved here: the world orientation and offset (the SimTerrain record of the .mis places the terrain; the lab's in-game test).
Slow: pure-Python LZH, about 1 s per volume.
"""
import sys, os, struct, json, hashlib, math, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from lzh_decode import lzh_decode
from vol_hash import members_raw


class R:
    def __init__(self, d, p=0): self.d = d; self.p = p; self.end = len(d); self.pad = None
    def take(self, n):
        if self.p + n > len(self.d): raise ValueError('reads past the end at %d (+%d of %d)' % (self.p, n, len(self.d)))
        b = self.d[self.p:self.p + n]; self.p += n; return b
    def i32(self): return struct.unpack('<i', self.take(4))[0]
    def u16(self): return struct.unpack('<H', self.take(2))[0]
    def f(self, n=1):
        v = struct.unpack('<%df' % n, self.take(4 * n)); return v[0] if n == 1 else list(v)
    def string(self):
        n = self.i32(); return self.take(n).decode('latin-1') if n else None
    def compressed(self, expect):
        n = self.i32()
        if n != expect: raise ValueError('compressed block at %d: size %d, expected %d' % (self.p - 4, n, expect))
        st = {}; out = lzh_decode(self.d[self.p:], max_out=n, stats=st)
        if len(out) < n: raise ValueError('LZH stream at %d ends after %d of %d bytes' % (self.p, len(out), n))
        self.p += (st['bits'] + 7) // 8 + 1
        return out[:n]


def header(r, tag):
    t, size, ver = struct.unpack('<4sII', r.take(12))
    if t != tag: raise ValueError('tag %r, expected %r' % (t, tag))
    if size + 8 + (size & 1) != len(r.d): raise ValueError('object size %d + 8 (+ pad) != file %d' % (size, len(r.d)))
    r.end = size + 8; r.pad = r.d[-1] if size & 1 else None   # the pad is not always 0 (filler, 48 of 157 volumes)
    return ver


def grid_file(d):
    r = R(d); ver = header(r, b'GFIL')
    g = {'tag': 'GFIL', 'version': ver, 'matListName': r.string(), 'lastBlockId': r.i32(), 'detailCount': r.i32(),
         'scale': r.i32(), 'bounds': r.f(6), 'origin': [r.i32(), r.i32()], 'heightRange': r.f(2), 'size': [r.i32(), r.i32()]}
    if ver == 1: g['blockPattern'] = r.i32()
    sx, sy = g['size']
    ids = [r.i32() for _ in range(sx * sy)]
    g['blockMap'] = [ids[y * sx:(y + 1) * sx] for y in range(sy)]
    g['blockList'] = [{'blockId': r.i32(), 'name': r.string()} for _ in range(r.i32())]
    g['square_m'] = 1 << g['scale']
    if r.p != r.end: raise ValueError('GridFile: %d bytes left after the block list' % (r.end - r.p))
    return g


def grid_block(d, grid=False):
    r = R(d); ver = header(r, b'GBLK')
    if ver < 1: raise ValueError('GridBlock version 0 (uncompressed, "resave GridFile to upgrade"): not read by this tool')
    b = {'tag': 'GBLK', 'version': ver, 'nameId': r.take(16).split(b'\0')[0].decode('latin-1'), 'detailCount': r.i32(),
         'lightScale': r.i32(), 'heightRange': r.f(2), 'size': [r.i32(), r.i32()]}
    sx, sy = b['size']
    if ver >= 4:
        hs = struct.unpack('<%df' % ((sx + 1) * (sy + 1)), r.compressed(4 * (sx + 1) * (sy + 1)))
        mats = r.compressed(2 * sx * sy)
    else:   # versions 1-3 (GridBlock::read): top row; per middle row a float scale, the leading height, (size.x-1) signed
        rw = sx + 1                                      # bytes as deltas from the left neighbour times scale, the trailing height
        h = list(r.f(rw)) if rw > 1 else [r.f()]
        for y in range(1, sy):
            scale = r.f(); row = [r.f()]
            for x in range(1, sx):
                row.append(row[-1] + float(struct.unpack('<b', r.take(1))[0]) * scale)
            row.append(r.f()); h += row
        h += r.f(rw); hs = h
        mats = r.take(2 * sx * sy)
    b['height_stats'] = {'min': min(hs), 'max': max(hs), 'mean': sum(hs) / len(hs)}
    b['heightRange_matches'] = math.isclose(min(hs), b['heightRange'][0], abs_tol=1e-3) and \
        math.isclose(max(hs), b['heightRange'][1], abs_tol=1e-3)
    b['material_counts'] = {str(k): v for k, v in sorted(collections.Counter(mats[1::2]).items())}
    b['empty_squares'] = sum(1 for fl in mats[0::2] if (fl >> 3) & 7)
    pins = []
    if ver >= 2:
        for _ in range(11):
            n = r.u16(); pins.append(n); r.take(n)
    b['pin_map_sizes'] = pins
    if r.pad not in (None, 0): b['pad_byte'] = r.pad
    if b['lightScale'] != -1:
        w = (sx << b['lightScale']) + 1
        b['light_map'] = {'width': w, 'bytes': len(r.compressed(2 * w * w) if ver >= 4 else r.take(2 * w * w))}
    if ver > 4:
        n = r.i32(); b['hiresLightMapSize'] = n; r.take(n)
    if ver >= 3:
        hv = r.i32(); b['hrlm_version'] = hv; cnt = r.i32() if hv > 0 else 0; b['hrlm_count'] = cnt
        if hv == 3:
            pools = [r.i32(), r.i32(), r.i32()]; b['hrlm_pools'] = pools
            if cnt or any(pools): raise ValueError('block %s has hi-res light maps (%d, pools %s): not decoded' % (b['nameId'], cnt, pools))
        elif r.end - r.p in (12, 16) and not cnt and not any(r.d[r.p:r.end]):
            # GridBlock::write always writes count and the three pool sizes; the reader reads the count only for version > 0
            # and the pools only for version 3, so retail leaves these zeros unread (hrlm versions 0, 1, 2 seen)
            b['hrlm_unread'] = [r.i32() for _ in range((r.end - r.p) // 4)]
    if r.p != r.end: raise ValueError('GridBlock %s: %d bytes left at the end (%s; fields %s)' % (b['nameId'], r.end - r.p,
        r.d[r.p:r.end].hex(), {k: b.get(k) for k in ('lightScale', 'pin_map_sizes', 'hiresLightMapSize', 'hrlm_version', 'hrlm_count')}))
    if grid:
        b['heights'] = [list(hs[y * (sx + 1):(y + 1) * (sx + 1)]) for y in range(sy + 1)]
        b['materials'] = [[[mats[2 * (y * sx + x)], mats[2 * (y * sx + x) + 1]] for x in range(sx)] for y in range(sy)]
    return b


def dump(path, grid=False):
    d = open(path, 'rb').read(); low = path.lower()
    out = {'format': 'ted_tool 1', 'file': os.path.basename(path), 'bytes': len(d), 'sha256': hashlib.sha256(d).hexdigest()}
    if d[:4] in (b'PVOL', b' VOL'):
        out['members'] = []; out['blocks'] = []
        for name, size, comp, status, data in members_raw(d):
            m = {'name': name, 'size': size, 'compression': comp, 'status': status}
            if data is not None:
                m['sha256'] = hashlib.sha256(data).hexdigest()
                if data[:4] == b'GFIL': out['grid_file'] = grid_file(data); out['grid_file']['member'] = name
                elif data[:4] == b'GBLK': blk = grid_block(data, grid); blk['member'] = name; out['blocks'].append(blk)
            out['members'].append(m)
    elif d[:4] == b'GFIL': out['grid_file'] = grid_file(d)
    elif d[:4] == b'GBLK': out['blocks'] = [grid_block(d, grid)]
    else: raise ValueError('not a volume, GFIL or GBLK: %r' % d[:4])
    return out


def heights(path, out_csv):
    """the whole terrain: each blockMap id -> member '<file>#<id>.dtb' (GridBlockList::loadBlock, makeBlockName); each block's
    (size+1)^2 grid, the edge shared with the next block written once; x east, y in the order the rows are stored"""
    t = dump(path, grid=True); g = t['grid_file']
    by_id = {}
    for b in t['blocks']:
        m = b['member'].rsplit('#', 1)
        if len(m) == 2 and m[1].lower().endswith('.dtb'): by_id[int(m[1][:-4])] = b
    sq = g['square_m']; n = 0; rows = g['blockMap']
    with open(out_csv, 'w') as fh:
        fh.write('x_m,y_m,height_m,block_id\n')
        for by, row in enumerate(rows):
            for bx, bid in enumerate(row):
                b = by_id.get(bid)
                if b is None: raise ValueError('block id %s at %d,%d: no member #%s.dtb' % (bid, bx, by, bid))
                sx, sy = b['size']
                for y in range(sy + (by == len(rows) - 1)):
                    for x in range(sx + (bx == len(row) - 1)):
                        fh.write('%d,%d,%.4f,%d\n' % ((bx * sx + x) * sq, (by * sy + y) * sq, b['heights'][y][x], bid)); n += 1
    return n


def main():
    a = sys.argv[1:]
    if len(a) < 2: sys.exit(__doc__)
    grid = '--grid' in a; a = [x for x in a if x != '--grid']
    if a[0] == 'dump':
        t = dump(a[1], grid); s = json.dumps(t, indent=1)
        if len(a) > 2: open(a[2], 'w').write(s); print('wrote', a[2])
        else: print(s)
    elif a[0] == 'check':
        bad = 0
        for p in a[1:]:
            try:
                t = dump(p); bl = t.get('blocks', []); g = t.get('grid_file', {})
                mism = [b['member'] if 'member' in b else b['nameId'] for b in bl if not b['heightRange_matches'] and b['version'] >= 4]
                old = sum(1 for b in bl if b['version'] < 4); loose = sum(1 for b in bl if b['version'] < 4 and not b['heightRange_matches'])
                print('%-4s %s: %d blocks, grid %s x %d m, pattern %s, materials %s, height %s..%s%s' % (
                    'OK' if not mism else 'DIFF', p, len(bl), g.get('size'), g.get('square_m', 0), g.get('blockPattern'),
                    g.get('matListName'), round(min(b['height_stats']['min'] for b in bl), 2) if bl else '-',
                    round(max(b['height_stats']['max'] for b in bl), 2) if bl else '-', '; range differs: %s' % mism if mism else '') +
                    (' (%d blocks of version 1-3, stored range not tight in %d)' % (old, loose) if old else ''))
                bad += bool(mism)
            except Exception as e:
                print('FAIL %s: %s' % (p, e)); bad += 1
        print('files %d, not OK %d' % (len(a) - 1, bad))
    elif a[0] == 'heights':
        print('rows', heights(a[1], a[2]))
    else: sys.exit(__doc__)


if __name__ == '__main__':
    main()
