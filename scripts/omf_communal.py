"""Remove communal definitions (Borland virtual segments, COMDEF 0xB0) from an OMF object, keeping its references to them.

Why (docs/HANDOFF_MATCHING.md §8 trap 18): ILINK32 lays a communal out with the FIRST object in link order that defines it. When retail
has communal X in a later file's range but an earlier swapped object also defines X, the earlier object grows and everything after it
moves. Dropping X's definition from the earlier object makes its references resolve to the later object's copy, as in the 1999 link.

drop_communals(data, names) -> (new_data, dropped_names)
  - each dropped COMDEF entry becomes an EXTDEF entry in place (external indices do not change; COMDEF and EXTDEF share them),
  - the LEDATA/LIDATA records of its virtual segment (0x4000+n) and their FIXUPP records go (THREAD subrecords in them are kept),
  - fixups/threads whose target was the dropped segment target the external instead (virtual segments are numbered 0x4000 + their
    external index, which does not change, so nothing is renumbered).
usage (test): python3 -I scripts/omf_communal.py OBJ NAME [NAME...]  -> writes OBJ.dropped.obj and prints what changed"""
import os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import omf

def _idx(b, k):
    return (b[k], k + 1) if b[k] < 128 else (((b[k] & 0x7f) << 8) | b[k + 1], k + 2)

def _comdef_entries(b):
    """COMDEF body -> [(name, raw entry bytes, type index)]"""
    out = []; k = 0
    while k < len(b):
        st = k; n = b[k]; nm = b[k + 1:k + 1 + n].decode('latin-1'); k += 1 + n
        ti, k = _idx(b, k)
        dt = b[k]; k += 1
        for _ in range(2 if dt == 0x61 else 1):
            x = b[k]; k += 1
            if x > 0x80: k += {0x81: 2, 0x84: 3, 0x88: 4}[x]
        out.append((nm, b[st:k], ti))
    return out

def drop_communals(data, names):
    names = set(names)
    recs = omf.records(data)
    ext_of, virt = {}, {}                                               # name -> external index; virtual segment number -> name
    ext = 0
    for t, b, _ in recs:
        if t == 0x8C:
            k = 0
            while k < len(b): n = b[k]; k += 1 + n; _, k = _idx(b, k); ext += 1
        elif t == 0xB0:
            for nm, raw, ti in _comdef_entries(b):
                ext += 1; virt[ext] = nm; ext_of[nm] = ext                 # a virtual segment is numbered 0x4000 + its EXTERNAL index
    gone = {n for n, nm in virt.items() if nm in names}                 # (tdump shows VEI[n])
    if not gone: return data, []
    # ILINK32 crashes when an EXTDEF record sits between the COMDEF records (tested 2026-11-18), so the dropped entry stays in place as a
    # zero-length COMDEF with a unique unused name (all indices unchanged), and the real name becomes a NEW external, in an EXTDEF record
    # after the last external-defining record; references to the dropped communal are pointed at that new index.
    newext = {n: ext + k + 1 for k, n in enumerate(sorted(gone))}
    def seg(i):                                                         # -> ('seg', index) or ('ext', external index) for a dropped one
        if i < 0x4000: return ('seg', i)
        n = i - 0x4000
        return ('ext', newext[n]) if n in gone else ('seg', i)
    def thread(raw):                                                     # THREAD subrecord: keep, remapping a segment target
        b0 = raw[0]
        if (b0 >> 6) & 1: return raw                                     # frame thread: frame method by segment is not used for these
        meth = (b0 >> 2) & 3
        if meth == 2:                                                   # target thread by external index
            i, _ = _idx(raw, 1)
            return raw if i not in gone else bytes([b0]) + omf.index(newext[i])
        if meth != 0: return raw
        i, _ = _idx(raw, 1); kind, v = seg(i)
        return bytes([(b0 & ~0x0c) | (0 if kind == 'seg' else 2) << 2]) + omf.index(v)
    last_ext = max(k for k, (t, b, _) in enumerate(recs) if t in (0x8C, 0xB0))
    out = []; dropping = False
    for k_rec, (t, b, _) in enumerate(recs):
        if t == 0xB0:
            body = b''
            for nm, raw, ti in _comdef_entries(b):
                if nm in names:                                          # placeholder: same position, unique name, length 0
                    n = ext_of[nm]; k = 1 + raw[0]; _, k = _idx(raw, k); dt = raw[k]
                    body += omf.name('@$dropped$%d' % n) + omf.index(ti) + bytes([dt]) + (b'\x00\x00' if dt == 0x61 else b'\x00')
                else: body += raw
            out.append(omf.encode(0xB0, body))
            if k_rec == last_ext: out.append(omf.encode(0x8C, b''.join(omf.name(virt[n]) + omf.index(0) for n in sorted(gone))))
            continue
        if t == 0x8C and k_rec == last_ext:
            out.append(omf.encode(t, b)); out.append(omf.encode(0x8C, b''.join(omf.name(virt[n]) + omf.index(0) for n in sorted(gone))))
            continue
        if t in (0xA0, 0xA1, 0xA2, 0xA3):
            si, k = _idx(b, 0); kind, v = seg(si)
            if kind == 'ext': dropping = True; continue                  # data of a dropped communal
            dropping = False
            out.append(omf.encode(t, omf.index(v) + b[k:])); continue
        if t in (0x9C, 0x9D):
            items = []
            for kind_, v in omf.fixupp_items(b, t == 0x9D):
                if kind_ == 'thread': items.append(('thread', thread(v))); continue
                if dropping: continue
                m, lt, dofs, fd, frame_d, targ_d, disp = v
                fm = (fd >> 4) & 7
                if not (fd & 0x80) and fm == 0 and frame_d is not None and frame_d >= 0x4000:
                    k_, nv = seg(frame_d)
                    if k_ == 'seg': frame_d = nv
                    else: fd = (fd & ~0x70) | (5 << 4); frame_d = None      # frame from the target instead
                if not (fd & 0x08) and (fd & 3) == 0 and targ_d is not None:
                    k_, nv = seg(targ_d)
                    if k_ == 'ext': fd = (fd & ~3) | 2
                    targ_d = nv
                elif not (fd & 0x08) and (fd & 3) == 2 and targ_d in gone: targ_d = newext[targ_d]   # by external index
                items.append(('fix', (m, lt, dofs, fd, frame_d, targ_d, disp)))
            if items: out.append(omf.fixupp_encode(items, t == 0x9D))
            continue
        dropping = False if t not in (0x88,) else dropping
        out.append(omf.encode(t, b))
    return b''.join(out), sorted(names & set(virt.values()))

def strip_unreferenced_data(path, seg='_DATA'):
    """Quirk O3 (docs/BORLAND_QUIRKS.md; owner's decision 2026-11-18): retail has no _DATA for an object whose _DATA nothing references
    (a header's default-argument literal such as ".sae" that the file never uses). bcc32 5.02 + ILINK32 keep such a segment, so the
    relink models the 1999 toolchain by removing it. -> (new object bytes, removed bytes) when SEG is not empty, holds no public,
    no fixup site, and no fixup anywhere targets it; else None. The SEGDEF stays with length 0 (indices do not change)."""
    import obj_externs
    lens, pubs = obj_externs.layout(path)
    if not lens.get(seg) or any(sn == seg for sn, _ in pubs.values()): return None
    if any(f[0] == seg or (f[3] == 'seg' and f[4] == seg) for f in obj_externs.fixups(path)): return None
    data = open(path, 'rb').read(); out = []; lnames = ['']; nseg = 0; si = None; dropping = False; gone = bytearray()
    for t, b, _ in omf.records(data):
        if t == 0x96:
            k = 0
            while k < len(b): n = b[k]; lnames.append(b[k + 1:k + 1 + n].decode('latin-1')); k += 1 + n
        elif t in (0x98, 0x99):
            nseg += 1; w = 2 if t == 0x98 else 4; k = 1 + w
            assert b[0] >> 5, 'absolute segment'
            ni = b[k] if b[k] < 128 else ((b[k] & 0x7f) << 8 | b[k + 1])
            if lnames[ni] == seg:
                si = nseg; out.append(omf.encode(t, b[:1] + bytes(w) + b[k:])); continue
        elif t in (0xA0, 0xA1, 0xA2, 0xA3):
            v, k = _idx(b, 0); dropping = v == si
            if dropping:
                assert t in (0xA0, 0xA1), 'LIDATA in an unreferenced segment'
                off = struct.unpack_from('<I' if t == 0xA1 else '<H', b, k)[0]; body = b[k + (4 if t == 0xA1 else 2):]
                if len(gone) < off + len(body): gone.extend(bytes(off + len(body) - len(gone)))
                gone[off:off + len(body)] = body
                continue
        elif t in (0x9C, 0x9D) and dropping:
            items = [it for it in omf.fixupp_items(b, t == 0x9D) if it[0] == 'thread']
            assert len(items) == len(omf.fixupp_items(b, t == 0x9D)), 'fixup inside a segment that obj_externs.fixups saw none in'
            if items: out.append(omf.fixupp_encode(items, t == 0x9D))
            continue
        out.append(omf.encode(t, b))
    assert si is not None
    return b''.join(out), bytes(gone)

if __name__ == '__main__':
    if len(sys.argv) < 3: sys.exit(__doc__)
    import obj_externs
    src = sys.argv[1]; d = open(src, 'rb').read()
    new, dropped = drop_communals(d, sys.argv[2:])
    dst = src[:-4] + '.dropped.obj'; open(dst, 'wb').write(new)
    segs_a, _ = obj_externs.layout(src); ca = dict(obj_externs.layout.communals)
    segs_b, _ = obj_externs.layout(dst); cb = dict(obj_externs.layout.communals)
    print('dropped %s' % dropped)
    print('communals %d -> %d (removed: %s); segments equal: %s; wrote %s' % (len(ca), len(cb), sorted(set(ca) - set(cb)), segs_a == segs_b, dst))
