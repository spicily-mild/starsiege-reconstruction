#!/usr/bin/env python3
"""After unpacking a zip, 7z or rar: compare every unpacked file, read from the disk, with the CRC the archive records for it.
Finds files that were written wrong while unpacking (on 2026-11-19 a 1.3 GB file came out of a tar with two flipped bits).

Usage:  python3 -I verify_extracted.py ARCHIVE DIR
  ARCHIVE  the zip, 7z or rar that was unpacked (needs the 7z program to list it)
  DIR      the folder it was unpacked INTO (the folder given to `7z x -o...`), so that DIR/<member path> is each file
Prints WRONG (the file's CRC differs from the archive's: unpack that one file again and run this again), MISSING, and a count.
A WRONG file is read a second time before it is printed. Exit code 1 unless every file is right. Standard library plus 7z.
A .tar or .tar.gz records no checksum per file: for those use a sha256 list made at the source (scripts/index_verify.py).
"""
import sys, os, subprocess, zlib
def crc(p):
    c = 0; fd = os.open(p, os.O_RDONLY | getattr(os, 'O_BINARY', 0))
    try:
        try: os.posix_fadvise(fd, 0, 0, os.POSIX_FADV_DONTNEED)          # from the disk, not from memory
        except (AttributeError, OSError): pass
        while True:
            b = os.read(fd, 1 << 20)
            if not b: break
            c = zlib.crc32(b, c)
    finally: os.close(fd)
    return '%08X' % (c & 0xffffffff)
def main():
    if len(sys.argv) != 3: sys.exit(__doc__)
    arc, d = sys.argv[1], sys.argv[2]
    o = subprocess.run(['7z', 'l', '-slt', '-ba', arc], capture_output=True).stdout.decode('utf-8', 'replace')
    cur = {}; mem = []
    for line in o.splitlines() + ['']:
        if not line.strip():
            if cur.get('Path') and cur.get('Attributes', '')[:1] != 'D' and cur.get('Folder', '-') != '+': mem.append((cur['Path'], cur.get('CRC', '')))
            cur = {}
        elif ' = ' in line: a, b = line.split(' = ', 1); cur[a] = b
    if not mem: sys.exit('7z lists no files in %s' % arc)
    n = dict(ok=0, wrong=0, missing=0, nocrc=0)
    for m, c in mem:
        p = os.path.join(d, m.replace('\\', '/'))
        if os.path.isdir(p): continue
        if not os.path.isfile(p): n['missing'] += 1; print('MISSING  %s' % p); continue
        if not c: n['nocrc'] += (os.path.getsize(p) > 0); n['ok'] += (os.path.getsize(p) == 0); continue
        if crc(p) == c.upper() or crc(p) == c.upper(): n['ok'] += 1
        else: n['wrong'] += 1; print('WRONG    %s' % p)
    print('%s -> %s: %d files: ok %d, wrong %d, missing %d, without a recorded CRC %d' % (os.path.basename(arc), d, len(mem), n['ok'], n['wrong'], n['missing'], n['nocrc']))
    return 1 if n['wrong'] or n['missing'] else 0
sys.exit(main())
