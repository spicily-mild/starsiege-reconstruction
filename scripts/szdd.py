#!/usr/bin/env python3
"""Expand Microsoft "compress" SZDD files (.DL_, .EX_, ...: the format of MS-DOS/Windows EXPAND.EXE), standard library only.

usage: python3 -I szdd.py <file> <out>          one file
       python3 -I szdd.py --dir <indir> <outdir>  every SZDD file under indir (name: last letter from the header when set)
Format: 'SZDD' 88 F0 27 33, 'A', the missing last character of the name, u32 expanded size, then LZSS: a control byte
(bits from the lowest: 1 = literal byte, 0 = a pair), a pair is b1 b2 with position b1 | (b2 & 0xF0) << 4 in a 4,096-byte
window filled with spaces, length (b2 & 0x0F) + 3; writing starts at window position 4,096 - 16.
Gate (A-010, 2026-11-23): EarthSiege 2 (`EarthSiege2.iso`): every SZDD file expands to exactly its header size; the .DL_ and
.EX_ give PE files ('MZ', PE header), the .GI_ give 'GIF8' files (numbers in PROGRESS_LOG, A-010).
"""
import sys, os, struct

MAGIC = b'SZDD\x88\xf0\x27\x33'


def expand(d):
    assert d[:8] == MAGIC, 'not an SZDD file'
    size = struct.unpack_from('<I', d, 10)[0]
    win = bytearray(b' ' * 4096); pos = 4096 - 16
    out = bytearray(); i = 14; n = len(d)
    while i < n and len(out) < size:
        ctl = d[i]; i += 1
        for bit in range(8):
            if i >= n or len(out) >= size: break
            if ctl >> bit & 1:
                c = d[i]; i += 1
                out.append(c); win[pos] = c; pos = (pos + 1) & 0xFFF
            else:
                if i + 1 >= n: i = n; break
                b1, b2 = d[i], d[i + 1]; i += 2
                src = b1 | (b2 & 0xF0) << 4
                for k in range((b2 & 0x0F) + 3):
                    c = win[(src + k) & 0xFFF]
                    out.append(c); win[pos] = c; pos = (pos + 1) & 0xFFF
    return bytes(out[:size]), size


def name_of(path, d):
    ch = d[9:10].decode('latin-1')
    return path[:-1] + ch if path.endswith('_') and ch.isprintable() and ch not in '/\\' and ch != '\0' else path


def main():
    if sys.argv[1] == '--dir':
        src, od = sys.argv[2], sys.argv[3]; ok = bad = 0
        for dp, dn, fn in os.walk(src):
            for f in sorted(fn):
                p = os.path.join(dp, f)
                with open(p, 'rb') as fh: d = fh.read()
                if d[:8] != MAGIC: continue
                data, size = expand(d)
                rel = name_of(os.path.relpath(p, src), d)
                out = os.path.join(od, rel)
                if os.path.commonpath([os.path.abspath(out), os.path.abspath(od)]) != os.path.abspath(od): continue
                os.makedirs(os.path.dirname(out) or '.', exist_ok=True)
                open(out, 'wb').write(data)
                st = 'ok' if len(data) == size else f'SHORT {len(data)} of {size}'
                ok += st == 'ok'; bad += st != 'ok'
                print(f'{size:>10} {st:>6} {rel}')
        print('expanded', ok, 'short', bad)
    else:
        d = open(sys.argv[1], 'rb').read(); data, size = expand(d)
        open(sys.argv[2], 'wb').write(data); print('wrote', sys.argv[2], len(data), 'of', size)


if __name__ == '__main__':
    main()
