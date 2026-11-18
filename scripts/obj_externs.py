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

def _idx(b, k):
    return (b[k], k + 1) if b[k] < 128 else (((b[k] & 0x7f) << 8) | b[k + 1], k + 2)

def _comdefs(b):
    """Borland COMDEF (0xB0) entries -> [(name, data_type, length)]. Borland uses them for virtual segments (inline functions, templates,
    vtables): entry n is segment index 0x4000 + n in LEDATA/FIXUPP records."""
    out = []; k = 0
    def ln():
        nonlocal k
        x = b[k]; k += 1
        if x <= 0x80: return x
        n = {0x81: 2, 0x84: 3, 0x88: 4}[x]; v = int.from_bytes(b[k:k + n], 'little'); k += n; return v
    while k < len(b):
        n = b[k]; nm = b[k + 1:k + 1 + n].decode('latin-1'); k += 1 + n
        k += 1 if b[k] < 128 else 2                                     # type index
        dt = b[k]; k += 1
        L = ln() * ln() if dt == 0x61 else ln()
        out.append((nm, dt, L))
    return out

def resolve(obj, placement, pe=None):
    pe = pe or delink.PE(ROOT + '/data/builds/Starsiege_1000_retail.exe')
    d = open(obj, 'rb').read()
    lnames = ['']; segs = ['']; exts = ['']; cur = None; virt = ['']; led = b''    # Borland virtual segments (COMDEF 0xB0) are segment 0x4000 + n
    segname = lambda i: virt[i - 0x4000] if i >= 0x4000 else segs[i]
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
        elif t == 0xB0:
            for nm, dt, L in _comdefs(b): virt.append(nm); exts.append(nm)      # ...and also take an external index
        elif t in (0xA0, 0xA1):
            si, k = _idx(b, 0); off = struct.unpack_from('<I' if t == 0xA1 else '<H', b, k)[0]; cur = (segname(si), off); led = b[k + (4 if t == 0xA1 else 2):]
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
                inpl = struct.unpack_from('<I', led, dofs)[0] if dofs + 4 <= len(led) and lt in (9, 13) else 0   # OMF adds the stored bytes (addend)
                tgt = (site + 4 + val - inpl) & 0xffffffff if m == 0 else (val - (disp or 0) - inpl) & 0xffffffff
                if tm == 2: found[exts[td]].add(tgt)
                elif tm == 0:
                    sn = segname(td)
                    if sn not in placement: found[sn].add(tgt)                 # a virtual segment (communal): where retail's kept copy is
                    else:
                        if not (placement[sn] <= tgt < placement[sn] + 0x100000): bad.append((hex(site), sn, hex(tgt)))
    return found, bad

def fixups(obj):
    """-> [(segment name, offset, self_relative, target kind 'ext'|'seg', target name, addend)] for every fixup of an OMF object.
    A virtual segment (communal: inline function, template member, vtable `@Class@3`) is named by its symbol; the addend is the
    dword stored at the site (for a 'seg' target: the offset inside that segment)."""
    d = open(obj, 'rb').read()
    lnames = ['']; segs = ['']; exts = ['']; cur = None; virt = ['']; led = b''; tthreads = {}; out = []
    segname = lambda i: virt[i - 0x4000] if i >= 0x4000 else segs[i]
    for r in omf.records(d):
        t, b = r[0], r[1]
        if t == 0x96: lnames += _names(b)
        elif t in (0x98, 0x99):
            k = 1 + (2 if t == 0x98 else 4); ni = b[k] if b[k] < 128 else ((b[k] & 0x7f) << 8 | b[k + 1]); segs.append(lnames[ni])
        elif t == 0x8C:
            k = 0
            while k < len(b): n = b[k]; exts.append(b[k + 1:k + 1 + n].decode('latin-1')); k += 1 + n; k += 1 if b[k] < 128 else 2
        elif t == 0xB0:
            for nm, dt, L in _comdefs(b): virt.append(nm); exts.append(nm)
        elif t in (0xA0, 0xA1):
            si, k = _idx(b, 0); off = struct.unpack_from('<I' if t == 0xA1 else '<H', b, k)[0]; cur = (segname(si), off); led = b[k + (4 if t == 0xA1 else 2):]
        elif t in (0x9C, 0x9D):
            for kind, v in omf.fixupp_items(b, t == 0x9D):
                if kind == 'thread':
                    b0 = v[0]
                    if not (b0 >> 6) & 1:
                        idx = v[1] if len(v) > 1 else 0
                        if len(v) > 2 and v[1] & 0x80: idx = ((v[1] & 0x7f) << 8) | v[2]
                        tthreads[b0 & 3] = ((b0 >> 2) & 3, idx)
                    continue
                m, lt, dofs, fd, frame_d, targ_d, disp = v
                if cur is None: continue
                tm, td = tthreads[fd & 3] if fd & 0x08 else (fd & 3, targ_d)
                add = struct.unpack_from('<I', led, dofs)[0] if dofs + 4 <= len(led) and lt in (9, 13) else 0
                if tm == 2: out.append((cur[0], cur[1] + dofs, m == 0, 'ext', exts[td], add))
                elif tm == 0: out.append((cur[0], cur[1] + dofs, m == 0, 'seg', segname(td), add))
    return out

def layout(obj):
    """-> ({segname: length}, {public: (segname, offset)}) of an OMF object; layout.communals = {name: length} of its virtual segments."""
    d = open(obj, 'rb').read(); lnames = ['']; segs = ['']; lens = {}; pubs = {}; comm = {}
    for r in omf.records(d):
        t, b = r[0], r[1]
        if t == 0x96: lnames += _names(b)
        elif t in (0x98, 0x99):
            ln = struct.unpack_from('<H' if t == 0x98 else '<I', b, 1)[0]; k = 1 + (2 if t == 0x98 else 4)
            ni = b[k] if b[k] < 128 else ((b[k] & 0x7f) << 8 | b[k + 1]); segs.append(lnames[ni]); lens[lnames[ni]] = ln
        elif t == 0xB0:
            for nm, dt, L in _comdefs(b): comm[nm] = L
        elif t in (0x90, 0x91):
            k = 0; k += 1 if b[k] < 128 else 2; si = b[k] if b[k] < 128 else ((b[k] & 0x7f) << 8 | b[k + 1]); k += 1 if b[k] < 128 else 2
            if si == 0: k += 2
            while k < len(b):
                n = b[k]; nm = b[k + 1:k + 1 + n].decode('latin-1'); k += 1 + n
                off = struct.unpack_from('<I' if t == 0x91 else '<H', b, k)[0]; k += 4 if t == 0x91 else 2
                k += 1 if b[k] < 128 else 2
                pubs[nm] = (segs[si], off)
    layout.communals = comm
    return lens, pubs

def communal_bytes(obj):
    """-> {communal name: (bytes, set of masked offsets)}: the contents of the object's virtual segments, fixup bytes masked."""
    d = open(obj, 'rb').read(); virt = ['']; data = {}; mask = collections.defaultdict(set); cur = None
    W = {0: 1, 1: 2, 2: 2, 3: 4, 4: 2, 5: 2, 9: 4, 11: 6, 13: 4}
    for r in omf.records(d):
        t, b = r[0], r[1]
        if t == 0xB0: virt += [nm for nm, dt, L in _comdefs(b)]
        elif t in (0xA0, 0xA1):
            si, k = _idx(b, 0); off = struct.unpack_from('<I' if t == 0xA1 else '<H', b, k)[0]; body = b[k + (4 if t == 0xA1 else 2):]
            cur = (virt[si - 0x4000], off) if si >= 0x4000 else None
            if cur:
                buf = data.setdefault(cur[0], bytearray())
                if len(buf) < off + len(body): buf.extend(b'\0' * (off + len(body) - len(buf)))
                buf[off:off + len(body)] = body
        elif t in (0x9C, 0x9D) and cur:
            for kind, v in omf.fixupp_items(b, t == 0x9D):
                if kind == 'fix': mask[cur[0]].update(range(cur[1] + v[2], cur[1] + v[2] + W.get(v[1], 4)))
    return {n: (bytes(v), mask[n]) for n, v in data.items()}

if __name__ == '__main__':
    pl = {a.split('=')[0]: int(a.split('=')[1], 16) for a in sys.argv[2:]}
    found, bad = resolve(sys.argv[1], pl)
    for n in sorted(found): print('%-50s %s' % (n, ' '.join(hex(x) for x in sorted(found[n]))))
    print('externals: %d, inconsistent: %d, own-segment fixups out of place: %d %s' % (len(found), sum(len(v) > 1 for v in found.values()), len(bad), bad[:5]))
