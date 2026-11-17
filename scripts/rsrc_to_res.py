"""Rebuild a .res file from the resource section of a linked exe (docs/DELINK.md stage 3: the original resource file is not available).

usage: .venv/bin/python scripts/rsrc_to_res.py <exe> <out.res>
Reads the 3-level resource directory (type / name / language), writes a 32-bit .res (leading empty entry, then one entry per
resource with its data). The resource linker (RLINK32, called by ILINK32) rebuilds `.rsrc` from it. Memory flags are not stored
in the PE, so a conventional value is written (it does not reach the exe)."""
import sys, os, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import delink

def read_resources(path):
    R = delink.PE(path); s = R.section('.rsrc'); base = s[1]; d = R.d[s[3]:s[3] + s[4]]
    u16 = lambda o: struct.unpack_from('<H', d, o)[0]; u32 = lambda o: struct.unpack_from('<I', d, o)[0]
    def entries(off):
        nn, ni = u16(off + 12), u16(off + 14)
        return [(u32(off + 16 + 8 * i), u32(off + 20 + 8 * i)) for i in range(nn + ni)]
    def name(nm):
        if nm & 0x80000000:
            o = nm & 0x7fffffff; n = u16(o); return d[o + 2:o + 2 + 2 * n].decode('utf-16le')
        return nm
    out = []
    for tn, td in entries(0):
        for nn_, nd in entries(td & 0x7fffffff):
            for ln, ld in entries(nd & 0x7fffffff):
                rva, size, cp = u32(ld), u32(ld + 4), u32(ld + 8); o = rva - (base - R.base)
                out.append((name(tn), name(nn_), ln, d[o:o + size], cp))
    return out

def ident(x): return struct.pack('<HH', 0xFFFF, x) if isinstance(x, int) else (x.encode('utf-16le') + b'\0\0')

def entry(typ, nm, lang, data, memflags=0x1030):
    h = ident(typ) + ident(nm)
    if len(h) % 4: h += b'\0' * (4 - len(h) % 4)
    h += struct.pack('<IHHII', 0, memflags, lang, 0, 0)
    hdr = 8 + len(h)
    body = struct.pack('<II', len(data), hdr) + h + data
    return body + b'\0' * (-len(body) % 4)

def write_res(resources, path):
    out = entry(0, 0, 0, b'', 0)          # the empty 32-bit marker entry
    out = struct.pack('<II', 0, 32) + struct.pack('<HHHH', 0xFFFF, 0, 0xFFFF, 0) + struct.pack('<IHHII', 0, 0, 0, 0, 0)
    for typ, nm, lang, data, cp in resources: out += entry(typ, nm, lang, data)
    open(path, 'wb').write(out)

if __name__ == '__main__':
    res = read_resources(sys.argv[1]); write_res(res, sys.argv[2])
    print('%d resources, %d bytes of data -> %s' % (len(res), sum(len(r[3]) for r in res), sys.argv[2]))
