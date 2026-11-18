"""Remove communal definitions (Borland virtual segments, COMDEF 0xB0) from an OMF object, keeping its references to them.

Why (docs/HANDOFF_MATCHING.md §8 trap 18): ILINK32 lays a communal out with the FIRST object in link order that defines it. When retail
has communal X in a later file's range but an earlier swapped object also defines X, the earlier object grows and everything after it
moves. Dropping X's definition from the earlier object makes its references resolve to the later object's copy, as in the 1999 link.

drop_communals(data, names) -> (new_data, dropped_names)
  - each dropped COMDEF entry becomes an EXTDEF entry in place (external indices do not change; COMDEF and EXTDEF share them),
  - the LEDATA/LIDATA records of its virtual segment (0x4000+n) and their FIXUPP records go (THREAD subrecords in them are kept),
  - later virtual segments are renumbered down, and fixups/threads whose target was the dropped segment now target the external.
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
    ext_of, virt, nvirt = {}, {}, 0                                      # name -> external index, virtual number -> name
    ext = 0
    for t, b, _ in recs:
        if t == 0x8C:
            k = 0
            while k < len(b): n = b[k]; k += 1 + n; _, k = _idx(b, k); ext += 1
        elif t == 0xB0:
            for nm, raw, ti in _comdef_entries(b):
                ext += 1; nvirt += 1; virt[nvirt] = nm; ext_of[nm] = ext
    gone = {n for n, nm in virt.items() if nm in names}
    if not gone: return data, []
    newv = {n: n - sum(1 for g in gone if g < n) for n in virt if n not in gone}
    def seg(i):                                                         # -> ('seg', new index) or ('ext', external index) for a dropped one
        if i < 0x4000: return ('seg', i)
        n = i - 0x4000
        return ('ext', ext_of[virt[n]]) if n in gone else ('seg', 0x4000 + newv[n])
    def thread(raw):                                                     # THREAD subrecord: keep, remapping a segment target
        b0 = raw[0]
        if (b0 >> 6) & 1: return raw                                     # frame thread: frame method by segment is not used for these
        meth = (b0 >> 2) & 3
        if meth != 0: return raw
        i, _ = _idx(raw, 1); kind, v = seg(i)
        return bytes([(b0 & ~0x0c) | (0 if kind == 'seg' else 2) << 2]) + omf.index(v)
    out = []; dropping = False
    for t, b, _ in recs:
        if t == 0xB0:
            run = []
            for nm, raw, ti in _comdef_entries(b):
                if nm in names:
                    if run: out.append(omf.encode(0xB0, b''.join(run))); run = []
                    out.append(omf.encode(0x8C, omf.name(nm) + omf.index(ti)))
                else: run.append(raw)
            if run: out.append(omf.encode(0xB0, b''.join(run)))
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
                items.append(('fix', (m, lt, dofs, fd, frame_d, targ_d, disp)))
            if items: out.append(omf.fixupp_encode(items, t == 0x9D))
            continue
        dropping = False if t not in (0x88,) else dropping
        out.append(omf.encode(t, b))
    return b''.join(out), sorted(names & set(virt.values()))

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
