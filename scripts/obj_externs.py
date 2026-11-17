"""Resolve a compiled OMF object's external symbols to retail addresses (for swapping the object into a relink, M4+).

usage: .venv/bin/python scripts/obj_externs.py OBJ SEG=ADDR [SEG=ADDR ...]      e.g. WinTools.obj _TEXT=0x5797b4 _DATA=0x6ebc84
For every fixup in a placed segment, read the retail bytes at that place and compute the target address (rel32: site+4+value;
dir32: value - displacement). Prints, per external, the address(es) found; one address per name means the name is consistent.
Also checks fixups to the object's own segments land where the placement says (a wrong placement shows up as 'SEG-MISMATCH').
Returns (as a module) {name: address} via resolve(obj, placement)."""
import sys, os, struct, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
import omf, delink

def _names(b):
    out = []; k = 0
    while k < len(b): n = b[k]; out.append(b[k + 1:k + 1 + n].decode('latin-1')); k += 1 + n
    return out

def resolve(obj, placement, pe=None):
    pe = pe or delink.PE(ROOT + '/data/builds/Starsiege_1000_retail.exe')
    d = open(obj, 'rb').read()
    lnames = ['']; segs = ['']; exts = ['']; cur = None
    tthreads = {}; found = collections.defaultdict(set); bad = []
    def rd32(va):
        for s in pe.secs:
            if s[1] <= va < s[1] + s[4]: return struct.unpack_from('<I', pe.d, s[3] + va - s[1])[0]
    for r in omf.records(d):
        t, b = r[0], r[1]
        if t == 0x96: lnames += _names(b)
        elif t in (0x98, 0x99):
            k = 1 + (2 if t == 0x98 else 4); ni = b[k] if b[k] < 128 else ((b[k] & 0x7f) << 8 | b[k + 1]); segs.append(lnames[ni])
        elif t == 0x8C:
            k = 0
            while k < len(b): n = b[k]; exts.append(b[k + 1:k + 1 + n].decode('latin-1')); k += 1 + n; k += 1 if b[k] < 128 else 2
        elif t in (0xA0, 0xA1):
            si = b[0]; off = struct.unpack_from('<I' if t == 0xA1 else '<H', b, 1)[0]; cur = (segs[si], off)
        elif t in (0x9C, 0x9D):
            for kind, v in omf.fixupp_items(b, t == 0x9D):
                if kind == 'thread':
                    b0 = v[0]
                    if not (b0 >> 6) & 1:                              # target thread
                        meth = (b0 >> 2) & 3; idx = v[1] if len(v) > 1 else 0
                        if len(v) > 2 and v[1] & 0x80: idx = ((v[1] & 0x7f) << 8) | v[2]
                        tthreads[b0 & 3] = (meth, idx)
                    continue
                m, lt, dofs, fd, frame_d, targ_d, disp = v
                if cur is None or cur[0] not in placement: continue
                if fd & 0x08: tm, td = tthreads[fd & 3]
                else: tm, td = fd & 3, targ_d
                site = placement[cur[0]] + cur[1] + dofs
                val = rd32(site)
                if val is None: continue
                tgt = (site + 4 + val) & 0xffffffff if m == 0 else (val - (disp or 0)) & 0xffffffff
                if tm == 2: found[exts[td]].add(tgt)
                elif tm == 0:
                    sn = segs[td]
                    if sn in placement:
                        if not (placement[sn] <= tgt < placement[sn] + 0x100000): bad.append((hex(site), sn, hex(tgt)))
    return found, bad

def layout(obj):
    """-> ({segname: length}, {public: (segname, offset)}) of an OMF object."""
    d = open(obj, 'rb').read(); lnames = ['']; segs = ['']; lens = {}; pubs = {}
    for r in omf.records(d):
        t, b = r[0], r[1]
        if t == 0x96: lnames += _names(b)
        elif t in (0x98, 0x99):
            ln = struct.unpack_from('<H' if t == 0x98 else '<I', b, 1)[0]; k = 1 + (2 if t == 0x98 else 4)
            ni = b[k] if b[k] < 128 else ((b[k] & 0x7f) << 8 | b[k + 1]); segs.append(lnames[ni]); lens[lnames[ni]] = ln
        elif t in (0x90, 0x91):
            k = 0; k += 1 if b[k] < 128 else 2; si = b[k] if b[k] < 128 else ((b[k] & 0x7f) << 8 | b[k + 1]); k += 1 if b[k] < 128 else 2
            if si == 0: k += 2
            while k < len(b):
                n = b[k]; nm = b[k + 1:k + 1 + n].decode('latin-1'); k += 1 + n
                off = struct.unpack_from('<I' if t == 0x91 else '<H', b, k)[0]; k += 4 if t == 0x91 else 2
                k += 1 if b[k] < 128 else 2
                pubs[nm] = (segs[si], off)
    return lens, pubs

if __name__ == '__main__':
    pl = {a.split('=')[0]: int(a.split('=')[1], 16) for a in sys.argv[2:]}
    found, bad = resolve(sys.argv[1], pl)
    for n in sorted(found): print('%-50s %s' % (n, ' '.join(hex(x) for x in sorted(found[n]))))
    print('externals: %d, inconsistent: %d, own-segment fixups out of place: %d %s' % (len(found), sum(len(v) > 1 for v in found.values()), len(bad), bad[:5]))
