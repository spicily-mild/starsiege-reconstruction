"""Minimal InstallShield cabinet reader (data1.hdr + data1.cab, or a single-file .cab given twice), standard library only.
Independent implementation of the publicly documented format (as handled by the unshield project).
usage: iscab.py <data1.hdr> <data1.cab> list | extract <pattern> <outdir>"""
import sys, os, struct, zlib, fnmatch

def u16(b, o): return struct.unpack_from('<H', b, o)[0]
def u32(b, o): return struct.unpack_from('<I', b, o)[0]
def cstr(b, o): e = b.index(b'\0', o); return b[o:e].decode('latin-1')

class Cab:
    def __init__(s, hdr, cab):
        s.h = open(hdr, 'rb').read(); s.cab = open(cab, 'rb')
        assert s.h[:4] == b'ISc(', 'not an InstallShield cabinet header'
        s.version = u32(s.h, 4)
        cdo = u32(s.h, 12); s.cd = cdo
        s.ft_off = cdo + u32(s.h, cdo + 0x0C)
        s.ndirs = u32(s.h, cdo + 0x1C)
        s.nfiles = u32(s.h, cdo + 0x28)
        s.ft = [u32(s.h, s.ft_off + 4 * i) for i in range(s.ndirs + s.nfiles)]
        s.dirs = [cstr(s.h, s.ft_off + s.ft[i]) for i in range(s.ndirs)]
    def files(s):
        for i in range(s.nfiles):
            p = s.ft_off + s.ft[s.ndirs + i]
            name_off, dir_idx = u32(s.h, p), u32(s.h, p + 4)
            flags = u16(s.h, p + 8)
            exp, comp = u32(s.h, p + 10), u32(s.h, p + 14)
            data_off = u32(s.h, p + 18 + 0x14)
            try: name = cstr(s.h, s.ft_off + name_off) if name_off else ''
            except ValueError: continue          # unused or out-of-range table entry
            if p + 18 + 0x18 > len(s.h): continue
            d = s.dirs[dir_idx] if dir_idx < len(s.dirs) else ''
            yield dict(index=i, name=name, dir=d, flags=flags, size=exp, csize=comp, offset=data_off)
    def read(s, f):
        s.cab.seek(f['offset'])
        if not f['flags'] & 4:                       # stored
            return s.cab.read(f['size'])
        out = bytearray(); left = f['csize']
        while len(out) < f['size'] and left > 0:
            n = struct.unpack('<H', s.cab.read(2))[0]; left -= 2 + n
            chunk = s.cab.read(n)
            out += zlib.decompressobj(-15).decompress(chunk)
        return bytes(out[:f['size']])

if __name__ == '__main__':
    c = Cab(sys.argv[1], sys.argv[2])
    if sys.argv[3] == 'list':
        print('version', hex(c.version), 'dirs', c.ndirs, 'files', c.nfiles)
        for f in c.files():
            if f['name']: print(f"{f['size']:>10} {f['csize']:>10} {f['flags']:#06x} {f['dir']}\\{f['name']}")
    else:
        pat, od = sys.argv[4].lower(), sys.argv[5]
        for f in c.files():
            full = (f['dir'] + '\\' + f['name']).strip('\\')
            if f['name'] and fnmatch.fnmatch(full.lower(), pat):
                data = c.read(f); out = os.path.join(od, full.replace('\\', '/'))
                os.makedirs(os.path.dirname(out) or '.', exist_ok=True); open(out, 'wb').write(data)
                print(len(data), full)
