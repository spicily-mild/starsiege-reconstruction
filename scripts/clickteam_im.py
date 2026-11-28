#!/usr/bin/env python3
"""Read an older Clickteam installer (Install Maker / early Install Creator) that cicdec 3.0.1 cannot read; stdlib, read-only.

usage: python3 -I scripts/clickteam_im.py INSTALLER.exe [--tags] [--out DIR] [--csv OUT]      (repo root)
  (none)   list the members: name, size, crc check, sha256
  --tags   also print every tag of the data block (id, flags, sizes, first bytes once decoded)
  --out    write the members under DIR (a new empty folder; names are cleaned: no '..', no drive, no leading '/')
  --csv    one row per member: member, size, sha256, crc_ok
Nothing in the installer is run. Format (written from the description in ScummVM's common/compression/clickteam.cpp and the
Clickteam mode of gzio.cpp, 2.9.0, read as data 2026-11-28; no code copied):
  stub: 'wwgT)H' + u32 = offset of the data; the CRC key = crc(bytes from 'wwINSS' to 'wwINSE' in the stub), then tag 0x1237's text
  data: tags (u16 id, u16 flags, u32 len, payload); flags & 1: payload = u32 unpacked size + Clickteam deflate; tag 0x7f7f: u32 skip,
        then block3 (the file data) starts, u32 its length.
  file lists: tag 0x123a (entries: u32 len, +6 data offset, +10 packed, +14 size, +18 crc ^ key, +22 flags; name at 36, +0x12 if
        flags & 6, +0x18 if flags & 8) and tag 0x1242 (patch list: +7 type, +8 file type (bit 2 = whole file), +0xa size, +0xe crc,
        +0x12 count, +0x16 pointer to (crc, size, offset, packed) entries, name at 0x36).
  member data at block3 + offset: a codec byte (bit 2: u32 size else u16; codec & 5 == 5: u32 packed, 1: u16 packed, 0: stored),
        then the data.
  Clickteam deflate = deflate with: block type first (3 bits: 5 fixed, 6 dynamic, 7 stored) then the last-block bit; a stored
        block has no length complement; code length order 18,17,16,0,1,...,15.
  crc: for each u32 (little endian) c = word + (c >> 31) + (c << 1) (32 bits), then the same per tail byte.
Scope: the older layout only (first tag 0x1234..0x1250; seen as tags 1239 1234 1235 123f 123c 123e 123a in MODENABLER.exe). A later
Install Creator file (cicdec reads it: Krystal Mod.exe, necromod.exe, UPX stubs) is refused with a pointer to cicdec.
Gate (2026-11-28): known truth is the installer's own CRC of every member (computed over the unpacked bytes and checked against
the file list's value, so a wrong decode cannot pass) plus readable content. A planned second truth, cicdec's reads of Krystal Mod
and necromod, does not apply: those are the later layout. Measured round 1 (2026-11-28): MODENABLER.exe 31 of 31 CRC ok (one is
the uninstaller's data, as ScummVM treats it), after two fixes (a bare stream without a codec header; a member packed to exactly
its own size). Round 2 (layout B, xj9.exe and Shadow Army Mod.exe): see "Measured" in PROGRESS_LOG 2026-11-28; with the key taken from
the first member, a pass means every other member's crc agrees with that one key.
Measured 2026-11-28 (round 2, the last one under the tool rule): MODENABLER.exe 31/31 crc ok; xj9.exe 141/141 and Shadow Army
Mod.exe 97/97, and the installer nested in xj9 (xj9/xj9.exe) 128/128, each with one key agreeing for every member; members end
exactly at the end of the file. Content checked by eye: BMP, PERS shapes, .cs text. Krystal Mod and necromod: refused (later
layout), cicdec reads them. Not decoded: the uninstaller data before the members (about 17.6 KB in layout B), the shortcut entries.
Future uses: any older Clickteam installer from the archive (A-008 / A-013 kind) that cicdec refuses.
"""
import sys, os, struct, hashlib, csv


class BitReader:
    def __init__(self, data):
        self.d, self.p, self.b, self.k = data, 0, 0, 0

    def bits(self, n):
        while self.k < n:
            if self.p >= len(self.d) + 4:         # a wrong guess must fail, not run on through zeros (2026-11-28)
                raise ValueError('stream ends')
            self.b |= (self.d[self.p] if self.p < len(self.d) else 0) << self.k
            self.p += 1; self.k += 8
        v = self.b & ((1 << n) - 1)
        self.b >>= n; self.k -= n
        return v

    def align(self):
        self.bits(self.k & 7)


def huff(lengths):
    """canonical code -> (count per length, symbols sorted), for a bit-by-bit decode"""
    counts = [0] * 16
    for l in lengths:
        counts[l] += 1
    counts[0] = 0
    offs = [0] * 16
    for i in range(1, 16):
        offs[i] = offs[i - 1] + counts[i - 1]
    syms = [0] * len(lengths)
    for s, l in enumerate(lengths):
        if l:
            syms[offs[l]] = s; offs[l] += 1
    return counts, syms


def decode(br, h):
    counts, syms = h
    code = first = index = 0
    for l in range(1, 16):
        code |= br.bits(1)
        c = counts[l]
        if code - c < first:
            return syms[index + (code - first)]
        index += c; first += c
        first <<= 1; code <<= 1
    raise ValueError('bad code')


LBASE = [3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258]
LEXT = [0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0]
DBASE = [1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193, 257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145,
         8193, 12289, 16385, 24577]
DEXT = [0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13]
ORDER = [18, 17, 16, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15]
FIXED = (huff([8] * 144 + [9] * 112 + [7] * 24 + [8] * 8), huff([5] * 30))


def inflate_ct(data, size):
    br, out = BitReader(data), bytearray()
    while True:
        t = br.bits(3); last = br.bits(1)
        if t == 7:
            br.align(); n = br.bits(16)
            for _ in range(n):
                out.append(br.bits(8))
        else:
            if t == 5:
                lit, dist = FIXED
            elif t == 6:
                nl = 257 + br.bits(5); nd = 1 + br.bits(5); nb = 4 + br.bits(4)
                cl = [0] * 19
                for i in range(nb):
                    cl[ORDER[i]] = br.bits(3)
                ch, ll = huff(cl), []
                while len(ll) < nl + nd:
                    s = decode(br, ch)
                    if s < 16:
                        ll.append(s)
                    elif s == 16:
                        ll += [ll[-1]] * (3 + br.bits(2))
                    elif s == 17:
                        ll += [0] * (3 + br.bits(3))
                    else:
                        ll += [0] * (11 + br.bits(7))
                lit, dist = huff(ll[:nl]), huff(ll[nl:nl + nd])
            else:
                raise ValueError('block type %d' % t)
            while True:
                s = decode(br, lit)
                if s < 256:
                    out.append(s)
                elif s == 256:
                    break
                else:
                    s -= 257
                    n = LBASE[s] + br.bits(LEXT[s])
                    ds = decode(br, dist)
                    d = DBASE[ds] + br.bits(DEXT[ds])
                    for _ in range(n):
                        out.append(out[-d])
        if last or (size and len(out) >= size):
            return bytes(out[:size] if size else out)


def ct_crc(buf, cur=0):
    n = len(buf) & ~3
    for (w,) in struct.iter_unpack('<I', buf[:n]):
        cur = (w + (cur >> 31) + (cur << 1)) & 0xffffffff
    for b in buf[n:]:
        cur = (b + (cur >> 31) + (cur << 1)) & 0xffffffff
    return cur


def read(path, show_tags=False):
    d = open(path, 'rb').read()
    head = d[:0x16000]
    i = head.find(b'wwgT)H')
    s1, e1 = head.find(b'wwINSS'), -1
    if s1 >= 0:
        e1 = head.find(b'wwINSE', s1)
    if i < 0:
        raise SystemExit('no stub size mark (wwgT)H): not this format')
    pos = struct.unpack_from('<I', d, i + 6)[0]
    key = ct_crc(d[s1:e1]) if s1 >= 0 and e1 >= 0 else 0
    print('%s: %d B, data at %d, crc key %s' % (path, len(d), pos, ('%08x' % key) if s1 >= 0 else 'none (no wwINSS..wwINSE)'))
    tags, b3, b3len = {}, None, 0
    while pos + 8 <= len(d):
        tid, fl, ln = struct.unpack_from('<HHI', d, pos); pos += 8
        if not tags and b3 is None and not 0x1230 <= tid <= 0x1250:
            raise SystemExit('first tag %04x is not one of this format (0x1234..): a later Install Creator file; read it with cicdec'
                             ' (docs/TOOLCHAIN.md "Third-party readers")' % tid)
        if tid == 0x7f7f:
            pos += 4; b3 = pos; b3len = struct.unpack_from('<I', d, pos)[0]
            break
        if ln == 0:
            break
        pl = d[pos:pos + ln]; pos += ln
        if fl & 1:
            usz = struct.unpack_from('<I', pl)[0]
            try:
                pl = inflate_ct(pl[4:], usz)
            except (ValueError, IndexError) as e:
                print('  tag %04x: decode error %s' % (tid, e)); continue
        tags[tid] = pl
        if tid == 0x1237:
            z = pl.find(b'\0')
            key = ct_crc(pl[:z if z >= 0 else len(pl)], key)
        if show_tags:
            print('  tag %04x flags %x packed %d size %d: %r' % (tid, fl, ln, len(pl), pl[:60]))
    print('  block3 at %s, length %d; tags %s' % (b3, b3len, ' '.join('%04x' % t for t in tags)))
    files = []
    for tid in (0x123a, 0x1242):
        if tid not in tags:
            continue
        t = tags[tid]; cnt = struct.unpack_from('<I', t)[0]; off = 4
        for _ in range(cnt):
            if off + 0x24 >= len(t):
                break
            l = struct.unpack_from('<I', t, off)[0]
            if l < 33:
                break
            e = t[off:off + l]
            if tid == 0x123a:
                doff, pk, sz, crc, fl = struct.unpack_from('<IIIIH', e, 6)
                so = 36 + (0x12 if fl & 6 else 0) + (0x18 if fl & 8 else 0)
                name = e[so:e.index(b'\0', so)].decode('latin-1')
                files.append(dict(name=name, off=doff, packed=pk, size=sz, crc=crc ^ key, kind='file'))
            else:
                typ, ftyp = e[7], e[8]
                sz, crc, n, ptr = struct.unpack_from('<IIHxxH', e, 0xa)
                name = e[0x36:e.index(b'\0', 0x36)].decode('latin-1')
                if typ != 0:
                    files.append(dict(name=name, kind='op %d (not a file)' % typ)); off += l; continue
                whole = bool(ftyp & 2)
                if whole and n > 0:
                    _, _, doff, pk = struct.unpack_from('<IIII', e, ptr)
                    files.append(dict(name=name, off=doff, packed=pk, size=sz, crc=crc, kind='file'))
                else:
                    files.append(dict(name=name, size=sz, crc=crc, kind='patch of an installed file (%d entries)' % n))
            off += l
    if 0x1243 in tags:                       # in layout B 0x1242 is a dialog template, not a patch list
        fb = layout_b(d, b3, tags[0x1243])
        if fb:
            files = fb
    return d, b3, files


def layout_b(d, b3, t):
    """the layout of xj9.exe / Shadow Army Mod.exe (2026-11-28): tag 0x1243 holds the shortcuts and the files; a file entry is
    u32 len, +13 type 8, +14 crc ^ key, +18 size, +22 packed, +26 three FILETIMEs, +50 name; no data offset: the data lie in list
    order and end at the end of the file (an uninstaller part comes first). The key is not derived here: it is taken from the first
    member and every other member must agree with it (one free value against all the crcs)"""
    ents, p = [], 0
    while p + 54 < len(t):
        L = struct.unpack_from('<I', t, p)[0]
        z = t.find(b'\0', p + 50)
        if 51 < L < 600 and p + L <= len(t) and p + 50 < z < p + L and all(32 <= x < 127 for x in t[p + 50:z]) and t[p + 13] == 8:
            crc, size, packed = struct.unpack_from('<III', t, p + 14)
            ents.append(dict(name=t[p + 50:z].decode('latin-1'), crc=crc, size=size, packed=packed, kind='file', bare=True))
            p += L
        else:
            p += 1
    if not ents:
        return []
    start = len(d) - sum(e['packed'] for e in ents)
    off = start - b3
    for e in ents:
        e['off'] = off; off += e['packed']
    first = inflate_ct(d[b3 + ents[0]['off']:b3 + ents[0]['off'] + ents[0]['packed']], ents[0]['size'])
    key = ct_crc(first) ^ ents[0]['crc']
    print('  layout B: %d file entries in tag 1243, data from %d (after %d B of uninstaller data), crc key taken from the first'
          ' member: %08x (the other %d must agree)' % (len(ents), start, start - b3, key, len(ents) - 1))
    for e in ents:
        e['crc'] ^= key
    return ents


def member(d, b3, f):
    """the member's bytes: with a codec header (later versions) when its sizes agree with the file list, else (the older file list
    0x1239/0x123a of Install Maker, 2026-11-28) a bare Clickteam deflate stream of `packed` bytes, or stored when packed == size"""
    p0 = p = b3 + f['off']
    if f.get('bare'):
        return inflate_ct(d[p0:p0 + f['packed']], f['size'])
    codec = d[p]; p += 1
    usz = psz = None
    if codec <= 7:
        if codec & 2:
            usz = struct.unpack_from('<I', d, p)[0]; p += 4
        else:
            usz = struct.unpack_from('<H', d, p)[0]; p += 2
        if codec & 5 == 5:
            psz = struct.unpack_from('<I', d, p)[0]; p += 4
        elif codec & 5 == 1:
            psz = struct.unpack_from('<H', d, p)[0]; p += 2
        elif codec & 5 == 0:
            psz = usz
    if usz == f['size'] and psz is not None:
        raw = d[p:p + psz]
        return inflate_ct(raw, f['size']) if codec & 1 else raw[:f['size']]
    raw = d[p0:p0 + f['packed']]
    return raw if f['packed'] == f['size'] and not f.get('force_inflate') else inflate_ct(raw, f['size'])


def clean(name):
    parts = [x for x in name.replace('\\', '/').split('/') if x not in ('', '.', '..') and not x.endswith(':')]
    return '/'.join(parts) or '_unnamed'


def main(argv):
    if not argv or argv[0].startswith('-'):
        print(__doc__); return 1
    path, out, out_csv = argv[0], None, None
    if '--out' in argv:
        out = argv[argv.index('--out') + 1]
    if '--csv' in argv:
        out_csv = argv[argv.index('--csv') + 1]
    d, b3, files = read(path, '--tags' in argv)
    rows, bad = [], 0
    for f in files:
        if f['kind'] != 'file':
            print('  %-50s %9s  %s' % (f['name'], f.get('size', ''), f['kind'])); continue
        try:
            data = member(d, b3, f)
            ok = ct_crc(data) == f['crc'] and len(data) == f['size']
            if not ok and f['packed'] == f['size']:      # compressed to exactly its own size (thumper.veh, 69 B)
                try:
                    alt = inflate_ct(d[b3 + f['off']:b3 + f['off'] + f['packed']], f['size'])
                    if ct_crc(alt) == f['crc']:
                        data, ok = alt, True
                except (ValueError, IndexError):
                    pass
            if not ok and data[:4] == b'\x34\x12\x00\x00' and f['name'].lower().startswith('uninstal'):
                ok = 'uninstaller data'                     # its own tags (0x1234 ...); ScummVM checks no crc for it either
        except (ValueError, IndexError, struct.error) as e:
            print('  %-50s %9d  DECODE ERROR %s' % (f['name'], f['size'], e)); bad += 1; continue
        bad += not ok
        h = hashlib.sha256(data).hexdigest()
        print('  %-50s %9d  crc %s  %s' % (f['name'], len(data), ok if isinstance(ok, str) else ('ok' if ok else 'BAD'), h[:16]))
        rows.append((clean(f['name']), len(data), h, ok))
        if out:
            q = os.path.join(out, clean(f['name']))
            os.makedirs(os.path.dirname(q) or out, exist_ok=True)
            with open(q, 'wb') as fh:
                fh.write(data)
    print('members %d (files %d, other %d), crc bad or decode errors %d' % (len(files), len(rows) + bad - sum(1 for r in rows if not r[3]),
                                                                         sum(f['kind'] != 'file' for f in files), bad))
    if out_csv:
        with open(out_csv, 'w', newline='') as fh:
            w = csv.writer(fh); w.writerow(['member', 'size', 'sha256', 'crc_ok']); w.writerows(rows)
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
