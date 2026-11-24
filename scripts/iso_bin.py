"""Read files from a raw CD image (.bin, MODE1/2352 or MODE2/2352, or a cooked 2048-byte .iso)
that holds an ISO 9660 file system (logical block 512, 1024 or 2048 B, from the PVD; A-010 2026-11-23). Standard library only.
usage: iso_bin.py <image> list | extract <path-in-image> <out> | extractall <pattern> <outdir>"""
import sys, os, struct, fnmatch

class Image:
    def __init__(s, path):
        s.f = open(path, 'rb'); s.f.seek(0, 2); n = s.f.tell()
        s.f.seek(0); head = s.f.read(16)
        if head[:12] == b'\x00' + b'\xff' * 10 + b'\x00':          # raw sector sync pattern
            s.ss = 2352; mode = None
            s.f.seek(16 * 2352 + 15); mode = s.f.read(1)[0]
            s.off = 16 if mode == 1 else 24                          # MODE2/XA form 1 user data at 24
        else:
            s.ss, s.off = 2048, 0
        s.nsec = n // s.ss
    def sector(s, lba, count=1):
        out = bytearray()
        for i in range(count):
            s.f.seek((lba + i) * s.ss + s.off); out += s.f.read(2048)
        return bytes(out)
    bs = 2048                                                        # logical block size, set from the PVD in walk()
    def read(s, lba, size):
        a = lba * s.bs                                               # extents count logical blocks (512 B on some discs)
        first = a // 2048
        return s.sector(first, (a % 2048 + size + 2047) // 2048)[a % 2048:a % 2048 + size]
    def walk(s):
        pvd = s.sector(16)
        assert pvd[1:6] == b'CD001', 'no ISO 9660 primary volume descriptor at sector 16'
        s.bs = struct.unpack_from('<H', pvd, 128)[0] or 2048
        assert s.bs in (512, 1024, 2048), f'logical block size {s.bs}'
        root = pvd[156:156 + 34]
        stack = [('', struct.unpack_from('<I', root, 2)[0], struct.unpack_from('<I', root, 10)[0])]
        seen = set()
        while stack:
            path, lba, size = stack.pop()
            if lba in seen: continue
            seen.add(lba); data = s.read(lba, size); i = 0
            while i < len(data):
                ln = data[i]
                if ln == 0:
                    i = (i // 2048 + 1) * 2048; continue
                rec = data[i:i + ln]; i += ln
                elba, esz, flags = struct.unpack_from('<I', rec, 2)[0], struct.unpack_from('<I', rec, 10)[0], rec[25]
                nl = rec[32]; name = rec[33:33 + nl]
                if name in (b'\x00', b'\x01'): continue
                name = name.decode('latin-1').split(';')[0]
                full = path + '/' + name
                if flags & 2: stack.append((full, elba, esz))
                else: yield full, elba, esz

if __name__ == '__main__':
    img = Image(sys.argv[1]); cmd = sys.argv[2]
    if cmd == 'list':
        for p, l, z in sorted(img.walk()): print(f'{z:>11} {p}')
    elif cmd == 'extract':
        for p, l, z in img.walk():
            if p.lower() == sys.argv[3].lower():
                open(sys.argv[4], 'wb').write(img.read(l, z)); print('wrote', sys.argv[4], z)
    elif cmd == 'extractall':
        for p, l, z in img.walk():
            if fnmatch.fnmatch(p.lower(), sys.argv[3].lower()):
                out = os.path.join(sys.argv[4], p.lstrip('/'))
                if os.path.commonpath([os.path.abspath(out), os.path.abspath(sys.argv[4])]) != os.path.abspath(sys.argv[4]):
                    print('skipped, outside outdir:', p); continue
                os.makedirs(os.path.dirname(out), exist_ok=True)
                open(out, 'wb').write(img.read(l, z)); print(z, p)
