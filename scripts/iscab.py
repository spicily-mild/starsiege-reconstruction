"""Minimal InstallShield cabinet reader (data1.hdr + data1.cab, or a single-file .cab given twice), standard library only.
Independent implementation of the publicly documented format (as handled by the unshield project).
Versions 5 and 6+ (v6+: second descriptor table of 0x57-byte entries, 64-bit sizes, MD5 checked on extract; A-010 2026-11-23,
gate: Field & Stream Trophy Hunting 5, v6). Obfuscated files are deobfuscated; split files (spanning volumes) and entries with offset 0
(v6 lists the disc's loose files too) are skipped, so are entries whose data lies past the cabinet's end (A-011 2026-11-24:
header-only DATA1.CAB of the 1998 Players Council betas, every offset = the cab's size; the files are loose on the disc).
Version 0x01000004 cabinets with data (2026-11-26: the Tribes CD's DEMO/DATA1.CAB, ATR2 Jul 31 1998, PC Aug 26 1998) hold each file as ONE
raw deflate stream, not IS5's chunks with a 16-bit length (the old reader failed with zlib error -3 on them).
Gate (2026-11-26): that cabinet gives all 91 files at the header's sizes (each stream uses its packed size exactly; none ends with a final
deflate block), 224 of them byte-identical with copies held from other sources; the IS5 Action Pack cabinet extracts byte-identically
before and after (757 files); the header-only ATR2 and Aug 26 1998 cabinets still report every file as not in the cabinet.
usage: iscab.py <data1.hdr> <data1.cab> list | extract <pattern> <outdir>"""
import hashlib
import sys, os, struct, zlib, fnmatch

def u16(b, o): return struct.unpack_from('<H', b, o)[0]
def u32(b, o): return struct.unpack_from('<I', b, o)[0]
def cstr(b, o): e = b.index(b'\0', o); return b[o:e].decode('latin-1')

class Cab:
    def __init__(s, hdr, cab):
        s.h = open(hdr, 'rb').read(); s.cab = open(cab, 'rb'); s.cabsize = os.path.getsize(cab)
        assert s.h[:4] == b'ISc(', 'not an InstallShield cabinet header'
        s.version = v = u32(s.h, 4)
        if v >> 24 == 1: s.major = (v >> 12) & 0xF
        elif v >> 24 in (2, 4): s.major = (v & 0xFFFF) // 100 if v & 0xFFFF else 0
        else: s.major = 5
        cdo = u32(s.h, 12); s.cd = cdo
        s.ft_off = cdo + u32(s.h, cdo + 0x0C)
        s.ndirs = u32(s.h, cdo + 0x1C)
        s.nfiles = u32(s.h, cdo + 0x28)
        s.ft2 = u32(s.h, cdo + 0x2C)
        s.ft = [u32(s.h, s.ft_off + 4 * i) for i in range(s.ndirs + s.nfiles)]
        s.dirs = [cstr(s.h, s.ft_off + s.ft[i]) for i in range(s.ndirs)]
    def files(s):
        if s.major >= 6:
            yield from s.files6(); return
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
    def files6(s):
        for i in range(s.nfiles):
            p = s.ft_off + s.ft2 + i * 0x57
            if p + 0x57 > len(s.h): break
            flags = u16(s.h, p)
            exp, comp, off = struct.unpack_from('<QQQ', s.h, p + 2)
            md5 = s.h[p + 26:p + 42]
            name_off, dir_idx = u32(s.h, p + 58), u16(s.h, p + 62)
            vol = u16(s.h, p + 85)
            if flags & 8: continue                   # invalid entry
            try: name = cstr(s.h, s.ft_off + name_off) if name_off else ''
            except ValueError: continue
            d = s.dirs[dir_idx] if dir_idx < len(s.dirs) else ''
            yield dict(index=i, name=name, dir=d, flags=flags, size=exp, csize=comp, offset=off, md5=md5, volume=vol)
    def raw(s, n, seed):
        b = s.cab.read(n)
        if not s.cur['flags'] & 2: return b, seed
        out = bytearray(len(b))
        for k, x in enumerate(b):                     # deobfuscation as in unshield
            y = x ^ 0xD5; y = ((y >> 2) | (y << 6)) & 0xFF
            out[k] = (y - ((seed + k) % 0x47)) & 0xFF
        return bytes(out), seed + len(b)
    def read(s, f):
        if f['flags'] & 1: raise ValueError('split file (spans volumes): not handled')
        if f['offset'] == 0 and f['size']: raise ValueError('no data in the cabinet (offset 0: a loose file on the disc)')
        if f['offset'] + f['csize'] > s.cabsize:        # A-011: header-only DATA1.CAB, every offset = the cab's own size
            raise ValueError('data not in this cabinet (offset %d + %d > %d B: a loose file on the disc or another volume)'
                             % (f['offset'], f['csize'], s.cabsize))
        s.cab.seek(f['offset']); s.cur = f; seed = 0
        if not f['flags'] & 4:                       # stored
            data = s.raw(f['size'], seed)[0]
        elif s.major < 5:                            # version 0x01000004 (1998, pre-IS5): one raw deflate stream per file
            d = zlib.decompressobj(-15)
            data = d.decompress(s.raw(f['csize'], seed)[0])[:f['size']]
            if len(data) != f['size']: raise ValueError('deflate stream gives %d B, header says %d' % (len(data), f['size']))
        else:
            out = bytearray(); left = f['csize']
            while len(out) < f['size'] and left > 0:
                hb, seed = s.raw(2, seed)
                if len(hb) < 2: raise ValueError('compressed data ends early')
                n = struct.unpack('<H', hb)[0]; left -= 2 + n
                chunk, seed = s.raw(n, seed)
                out += zlib.decompressobj(-15).decompress(chunk)
            data = bytes(out[:f['size']])
        if f.get('md5') and any(f['md5']) and hashlib.md5(data).digest() != f['md5']:
            raise ValueError('MD5 differs from the header')
        return data

if __name__ == '__main__':
    c = Cab(sys.argv[1], sys.argv[2])
    if sys.argv[3] == 'list':
        print('version', hex(c.version), 'major', c.major, 'dirs', c.ndirs, 'files', c.nfiles)
        for f in c.files():
            if f['name']: print(f"{f['size']:>10} {f['csize']:>10} {f['flags']:#06x} {f['dir']}\\{f['name']}")
    else:
        pat, od = sys.argv[4].lower(), sys.argv[5]; nout = nskip = nloose = 0
        for f in c.files():
            full = (f['dir'] + '\\' + f['name']).strip('\\')
            if f['name'] and fnmatch.fnmatch(full.lower(), pat):
                try: data = c.read(f)
                except ValueError as e:
                    if 'not in this cabinet' in str(e): nloose += 1
                    else: nskip += 1; print('skipped', full, e)
                    continue
                out = os.path.join(od, full.replace('\\', '/'))
                if os.path.commonpath([os.path.abspath(out), os.path.abspath(od)]) != os.path.abspath(od):
                    print('skipped, outside outdir:', full); continue
                os.makedirs(os.path.dirname(out) or '.', exist_ok=True); open(out, 'wb').write(data)
                print(len(data), full); nout += 1
        print(f'written {nout}, skipped {nskip}, not in this cabinet {nloose} (loose on the disc or in another volume)')
