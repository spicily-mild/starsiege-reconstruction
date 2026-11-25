#!/usr/bin/env python3
r"""Read-only scanner for Wise installers (archive request A-012, 2026-11-25). Stdlib only; run with python3 -I.

A Wise installer (WiseMain stub) carries its payload after the PE image as raw deflate streams, each followed by
the CRC32 of its inflated bytes (little-endian). This tool walks the overlay: at each position it tries to inflate,
accepts a stream only when the 4 bytes after it equal the CRC32 of its output, and goes on right after the CRC;
where no stream starts it scans forward byte by byte. Nothing is written unless --out DIR is given; members have
no names in the stream; the names come from the inflated WiseScript (member 1 in the Tribes installer): a file record
there ends with  ... start end date size(28 before the path) zeros crc32(-4) PATH\0 , so a member is named when its
(crc32, size) pair appears right before a %VAR%\ path (no order is assumed). --csv FILE writes the table.

usage: python3 -I scripts/wise_scan.py INSTALLER.exe [--out DIR] [--csv FILE]
prints one row per member: index, offset, packed, size, crc ok, sha256, magic/kind.

Gate (owner rule for tools): every member is checked by its own CRC32 (a wrong cut cannot pass it except by chance,
2^-32); the score is the count of members with CRC ok and the bytes of the overlay they cover, printed at the end.
Measured 2026-11-25 on tribes_fullgame.exe (142,277,508 B, Sierra FTP; table tables/wise_tribes_fullgame.csv): 1786 members,
all CRC ok, 100.00% of the overlay (167 B left over); 1772 named by (crc, size); the 14 unnamed are the installer's own
parts (script, Wise DLLs, bitmaps) and one PVOL volume. Round 1 had a bug (the last short chunk counted full: the 5.8 MB
patch exe failed its CRC and 61 streams inside it were listed as members); fixed in round 2. Speed: 18 s.
"""
import csv, hashlib, os, re, struct, sys, zlib


def pe_end(buf):
    """End of the PE image (last section's raw end): the overlay starts there."""
    if buf[:2] != b'MZ':
        return 0
    pe = struct.unpack_from('<I', buf, 0x3c)[0]
    nsec = struct.unpack_from('<H', buf, pe + 6)[0]
    opt = struct.unpack_from('<H', buf, pe + 20)[0]
    sec = pe + 24 + opt
    end = 0
    for i in range(nsec):
        rsz, rptr = struct.unpack_from('<II', buf, sec + 40 * i + 16)
        end = max(end, rptr + rsz)
    return end


def try_inflate(buf, pos, maxout=1 << 31):
    """Inflate a raw deflate stream at pos; return (packed_len, data) or None if it is not a stream that ends."""
    b0 = buf[pos]
    if (b0 >> 1) & 3 == 3:          # BTYPE 3 is invalid
        return None
    d = zlib.decompressobj(-15)
    try:
        out = []
        step = 1 << 16
        p = pos
        while not d.eof and p < len(buf):
            chunk = buf[p:p + step]
            out.append(d.decompress(chunk))
            p += len(chunk)                 # the real length: the last chunk at the end of the file is short
        if not d.eof:
            return None
    except zlib.error:
        return None
    data = b''.join(out)
    packed = (p - pos) - len(d.unused_data)
    return packed, data


def kind(data):
    m = data[:4]
    if m[:2] == b'MZ':
        return 'exe/dll', '.exe'
    for magic, k, e in ((b'PK\x03\x04', 'zip', '.zip'), (b'RIFF', 'riff', '.wav'), (b'MSCF', 'cab', '.cab'),
                        (b'BM', 'bmp', '.bmp'), (b'\x89PNG', 'png', '.png'), (b'PVOL', 'pvol', '.vol'), (b' VOL', 'vol', '.vol'),
                        (b'%PDF', 'pdf', '.pdf')):
        if m.startswith(magic):
            return k, e
    return data[:8].hex(), '.bin'


def main(argv):
    if not argv or argv[0] in ('-h', '--help'):
        print(__doc__)
        return 1
    path = argv[0]
    out_dir = argv[argv.index('--out') + 1] if '--out' in argv else None
    buf = open(path, 'rb').read()
    start = pe_end(buf)
    print(f'file {path}: {len(buf)} B, sha256 {hashlib.sha256(buf).hexdigest()}, overlay at 0x{start:x}')
    pos, idx, covered, skipped = start, 0, 0, 0
    rows, scripts = [], []
    while pos < len(buf) - 5:
        r = try_inflate(buf, pos)
        ok = False
        if r and r[1]:
            packed, data = r
            end = pos + packed
            if end + 4 <= len(buf) and struct.unpack_from('<I', buf, end)[0] == zlib.crc32(data):
                ok = True
        if not ok:
            pos += 1
            skipped += 1
            continue
        k, ext = kind(data)
        sha = hashlib.sha256(data).hexdigest()
        rows.append([idx, pos, packed, len(data), zlib.crc32(data), sha, k, ''])
        if len(data) < (8 << 20):
            scripts.append((idx, data))
        print(f'{idx:5d}  0x{pos:08x}  packed {packed:10d}  size {len(data):10d}  crc ok  {sha}  {k}')
        if out_dir:
            os.makedirs(out_dir, exist_ok=True)
            with open(os.path.join(out_dir, f'{idx:04d}_{pos:08x}{ext}'), 'wb') as f:
                f.write(data)
        covered += packed + 4
        idx += 1
        pos = end + 4
    by_key = {}
    for r in rows:
        by_key.setdefault((r[4], r[3]), []).append(r)     # identical files installed to several places: one member each, in order
    for sidx, data in scripts:
        for m in re.finditer(rb'%[A-Z_]+%[^\x00]{1,250}\x00', data):
            a = m.start()
            if a < 28:
                continue
            crc = struct.unpack_from('<I', data, a - 4)[0]
            size = struct.unpack_from("<I", data, a - 28)[0]
            free = [r for r in by_key.get((crc, size), ()) if not r[7]]
            if free:
                free[0][7] = m.group()[:-1].decode('latin-1')
    named = sum(1 for r in rows if r[7])
    print(f'named {named} of {len(rows)} members by (crc32, size) in the script')
    if '--csv' in argv:
        with open(argv[argv.index('--csv') + 1], 'w', newline='') as f:
            w = csv.writer(f)
            w.writerow(['index', 'offset', 'packed', 'size', 'crc32', 'sha256', 'kind', 'path'])
            for r in rows:
                w.writerow([r[0], f'0x{r[1]:x}', r[2], r[3], f'{r[4]:08x}', r[5], r[6], r[7]])
    ov = len(buf) - start
    print(f'members {idx}, all CRC-checked; overlay {ov} B, covered {covered} B ({100.0 * covered / max(ov, 1):.2f}%), '
          f'bytes scanned past without a stream {skipped}')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
