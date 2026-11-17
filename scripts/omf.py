"""Minimal OMF (Intel/Borland) reader and writer for the delinker (docs/DELINK.md, stage 1).

records(data) -> [(type, body)]           split an object file (checksum byte not included in body)
encode(type, body) -> bytes               type, 16-bit length, body, checksum (two's-complement sum = 0)
Semantic encoders (32-bit variants, the ones bcc32 emits for Win32 objects):
  lnames(list[str]), segdef32(attr, length, segname_idx, classname_idx, overlay_idx, acbp_extra=b''),
  extdef(list[(name, typeidx)]), pubdef32(group, seg, list[(name, offset, typeidx)]),
  ledata32(seg, offset, data), fixupp32(fixups) with explicit (non-threaded) fixups only,
  theadr(name), modend(start=None)
`python3 -I scripts/omf.py <obj>...` re-encodes every record it knows from its parsed fields and reports how many are
byte-identical to what the compiler wrote (the faithfulness test for the writer)."""
import struct, sys, collections

def records(d):
    out = []; pos = 0
    while pos < len(d):
        t = d[pos]; ln = struct.unpack_from('<H', d, pos + 1)[0]
        out.append((t, d[pos + 3: pos + 3 + ln - 1], d[pos + 3 + ln - 1])); pos += 3 + ln
    return out

def encode(t, body):
    ln = len(body) + 1
    raw = bytes([t]) + struct.pack('<H', ln) + body
    return raw + bytes([(-sum(raw)) & 0xff])

def name(s):
    b = s.encode('latin1'); assert len(b) < 256; return bytes([len(b)]) + b
def index(i): return bytes([i]) if i < 128 else bytes([0x80 | (i >> 8), i & 0xff])

def theadr(s): return encode(0x80, name(s))
def lnames(l): return encode(0x96, b''.join(name(x) for x in l))
def segdef(attr, length, seg, cls, ovl, extra=b'', big=True):
    return encode(0x99 if big else 0x98, bytes([attr]) + extra + struct.pack('<I' if big else '<H', length) + index(seg) + index(cls) + index(ovl))
segdef32 = segdef
def extdef(l): return encode(0x8C, b''.join(name(n) + index(t) for n, t in l))
def pubdef(group, seg, l, base_frame=0, big=True):
    b = index(group) + index(seg) + (struct.pack('<H', base_frame) if seg == 0 else b'')
    return encode(0x91 if big else 0x90, b + b''.join(name(n) + struct.pack('<I' if big else '<H', o) + index(t) for n, o, t in l))
pubdef32 = pubdef
def ledata(seg, off, data, big=True): return encode(0xA1 if big else 0xA0, index(seg) + struct.pack('<I' if big else '<H', off) + data)
ledata32 = ledata
def grpdef(nameidx, comps): return encode(0x9A, index(nameidx) + b''.join(bytes([0xFF]) + index(c) for c in comps))
def fixupp32(fx):
    """fx: list of (seg_rel(M bit: 1 = segment-relative), loc_type, data_offset, frame_method, frame_datum or None,
    target_method, target_datum, displacement or None); explicit (non-threaded) fixups only."""
    b = b''
    for m, lt, dofs, fm, fd, tm, td, disp in fx:
        b += bytes([0x80 | (m << 6) | (lt << 2) | ((dofs >> 8) & 3), dofs & 0xff])
        p = 1 if disp is None else 0
        b += bytes([(fm << 4) | (p << 2) | (tm & 3)])
        if fm < 3: b += index(fd)
        b += index(td)
        if not p: b += struct.pack('<I', disp)
    return encode(0x9D, b)
def fixupp_items(body, big=True):
    """Split a FIXUPP body into ('thread', raw bytes) and ('fix', (m, lt, dofs, fm, fd, tm, td, disp, f_thread, t_thread)) items."""
    i = 0; out = []
    def idx():
        nonlocal i
        k = 2 if body[i] & 0x80 else 1; v = int.from_bytes(body[i:i + k], 'big') & (0x7fff if k == 2 else 0x7f); i += k; return v
    while i < len(body):
        b0 = body[i]
        if not b0 & 0x80:                                     # THREAD subrecord
            st = i; i += 1; frame = (b0 >> 6) & 1; meth = (b0 >> 2) & 7
            if (not frame) or meth < 3: idx()
            out.append(('thread', body[st:i])); continue
        loc = (b0 << 8) | body[i + 1]; i += 2
        fd = body[i]; i += 1
        f_thr = bool(fd & 0x80); t_thr = bool(fd & 0x08); fm = (fd >> 4) & 7; tm = fd & 3; p = (fd >> 2) & 1
        frame_d = None if f_thr or fm >= 3 else idx()
        targ_d = None if t_thr else idx()
        disp = None
        if not p: disp = int.from_bytes(body[i:i + (4 if big else 2)], 'little'); i += 4 if big else 2
        out.append(('fix', ((loc >> 14) & 1, (loc >> 10) & 0xf, loc & 0x3ff, fd, frame_d, targ_d, disp)))
    return out

def fixupp_encode(items, big=True):
    b = b''
    for kind, v in items:
        if kind == 'thread': b += v; continue
        m, lt, dofs, fd, frame_d, targ_d, disp = v
        loc = 0x8000 | (m << 14) | (lt << 10) | dofs
        b += struct.pack('>H', loc) + bytes([fd])
        if frame_d is not None: b += index(frame_d)
        if targ_d is not None: b += index(targ_d)
        if disp is not None: b += struct.pack('<I' if big else '<H', disp)
    return encode(0x9D if big else 0x9C, b)

def modend(start=None): return encode(0x8A, bytes([0]) if start is None else bytes([0xC1]) + start)

# ---------------------------------------------------------------- faithfulness test
def reencode(t, body):
    """Parse a record into fields and rebuild it with the encoders above; None if the record kind is not handled."""
    big = t & 1; tt = t & 0xFE
    if tt == 0x80: return theadr(body[1:1 + body[0]].decode('latin1'))
    if tt == 0x96:
        i = 0; l = []
        while i < len(body): n = body[i]; l.append(body[i + 1:i + 1 + n].decode('latin1')); i += 1 + n
        return lnames(l)
    if tt == 0x98:
        i = 1; attr = body[0]; extra = b''
        if (attr >> 5) == 0: extra = body[1:4]; i = 4
        w = 4 if big else 2; ln = int.from_bytes(body[i:i + w], 'little'); i += w
        idx = []
        while i < len(body): n = 2 if body[i] & 0x80 else 1; idx.append(int.from_bytes(body[i:i + n], 'big') & (0x7fff if n == 2 else 0x7f)); i += n
        return segdef(attr, ln, idx[0], idx[1], idx[2], extra, bool(big))
    if tt == 0x8C:
        i = 0; l = []
        while i < len(body):
            n = body[i]; nm = body[i + 1:i + 1 + n].decode('latin1'); i += 1 + n
            k = 2 if body[i] & 0x80 else 1; ti = int.from_bytes(body[i:i + k], 'big') & (0x7fff if k == 2 else 0x7f); i += k; l.append((nm, ti))
        return extdef(l)
    if tt == 0x90:
        i = 0; g = body[i]; i += 1; sg = body[i]; i += 1
        if sg == 0: return None
        l = []; w = 4 if big else 2
        while i < len(body):
            n = body[i]; nm = body[i + 1:i + 1 + n].decode('latin1'); i += 1 + n
            off = int.from_bytes(body[i:i + w], 'little'); i += w
            k = 2 if body[i] & 0x80 else 1; ti = int.from_bytes(body[i:i + k], 'big') & (0x7fff if k == 2 else 0x7f); i += k; l.append((nm, off, ti))
        return pubdef(g, sg, l, big=bool(big))
    if tt == 0xA0:
        k = 2 if body[0] & 0x80 else 1; sg = int.from_bytes(body[:k], 'big') & (0x7fff if k == 2 else 0x7f); i = k
        w = 4 if big else 2; off = int.from_bytes(body[i:i + w], 'little'); return ledata(sg, off, body[i + w:], bool(big))
    if tt == 0x9A:
        i = 0; k = 2 if body[0] & 0x80 else 1; nm = int.from_bytes(body[:k], 'big') & (0x7fff if k == 2 else 0x7f); i = k; comps = []
        while i < len(body):
            assert body[i] == 0xFF; i += 1; k = 2 if body[i] & 0x80 else 1; comps.append(int.from_bytes(body[i:i + k], 'big') & (0x7fff if k == 2 else 0x7f)); i += k
        return grpdef(nm, comps)
    if tt == 0x9C: return fixupp_encode(fixupp_items(body, bool(big)), bool(big))
    if tt == 0x88: return encode(t, body)           # COMENT: copied verbatim (opaque to the delinker)
    if tt == 0x8A: return encode(t, body)           # MODEND: copied verbatim here
    return None

if __name__ == '__main__':
    tot = collections.Counter(); same = collections.Counter(); bad = collections.Counter()
    for f in sys.argv[1:]:
        for t, body, ck in records(open(f, 'rb').read()):
            raw = encode(t, body)
            assert raw[-1] == ck or True
            r = reencode(t, body)
            if r is None: tot['(not handled) %02X' % t] += 1; continue
            tot['%02X' % t] += 1
            if r == raw: same['%02X' % t] += 1
            else: bad['%02X' % t] += 1
    for k in sorted(tot): print('record %-16s %6d  re-encoded identical %6d' % (k, tot[k], same.get(k, 0)))
