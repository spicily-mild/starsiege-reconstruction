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

def _is_vtable(nm):
    """2026-11-28 (tc_dataorder): a dropped VTABLE communal keeps a 1-byte placeholder size. With size 0, an object whose _DATA is empty (O3
    strip) crashes ILINK32 (IMPORT.CPP 1565 lsegs [seg]); sizes 1, 4 and the real size link (measured)."""
    return nm.endswith('@3') and not nm.startswith('@$xt$')

def _extdef_records(names, limit=1000):
    """EXTDEF records for NAMES in order, each body at most about LIMIT bytes: ILINK32 stops with `Error processing module X.OBJ` on a
    record of 32,768 B or more (quirk L8; delink.py splits the same way). 166th (2026-12-04): guiPersTags drops about 230 communals,
    whose single EXTDEF reached 34,091 B and failed the relink; split, the relink passed."""
    recs = []; body = b''
    for nm in names:
        e = omf.name(nm) + omf.index(0)
        if body and len(body) + len(e) > limit: recs.append(omf.encode(0x8C, body)); body = b''
        body += e
    if body: recs.append(omf.encode(0x8C, body))
    return recs

def pad_externals(data, n):
    """Append N EXTDEF entries (copies of the object's first external name) after its last external-defining record: the external
    count changes, nothing else (indices of existing externals and virtual segments stay). Quirk L9 (docs/BORLAND_QUIRKS.md, 168th,
    2026-12-04): ILINK32 silently lays out NO data for some kept communals of a big rewritten object (s568, guiPersTags: 1,759
    externals, 681 kept communals) and gives their names the next communal's address; which ones depends on the object's external
    count alone (measured, scripts/probes/communal_room_bisect.py and pertag7: +0 loses the ArrayCtrl and Vector<TickerEntry*>
    descriptors, +1..+19 ArrayCtrl only, +21 TickerEntry only, +30 neither). Set per swaps line as PADEXT=hex (tools/swaps.txt)."""
    if not n: return data
    recs = omf.records(data)
    last = max(k for k, (t, b, _) in enumerate(recs) if t in (0x8C, 0xB0))
    first = None
    for t, b, _ in recs:
        if t == 0x8C and b: first = b[1:1 + b[0]].decode('latin-1'); break
        if t == 0xB0 and b: first = _comdef_entries(b)[0][0]; break
    out = []
    for k, (t, b, _) in enumerate(recs):
        out.append(omf.encode(t, b))
        if k == last: out.extend(_extdef_records([first] * n))
    return b''.join(out)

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
                    body += omf.name('@$dropped$%d' % n) + omf.index(ti) + bytes([dt]) + (b'\x00\x00' if dt == 0x61 else b'\x01' if _is_vtable(nm) else b'\x00')
                else: body += raw
            out.append(omf.encode(0xB0, body))
            if k_rec == last_ext: out.extend(_extdef_records([virt[n] for n in sorted(gone)]))
            continue
        if t == 0x8C and k_rec == last_ext:
            out.append(omf.encode(t, b)); out.extend(_extdef_records([virt[n] for n in sorted(gone)]))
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

HEADER_LITERALS = (b'.dtb\0', b'.dtf\0', b'.sae\0', b'.bay\0')   # default-argument literals of grdBlock.h, grdFile.h, simAction.h, BayWatch

def _blank_trailing_literals(path, data, img, lens, pubs, retail_head, seg):
    """O3b, trailing form (vehCustController_p8c, 2026-11-23): the header literals come AFTER the part's own data (an array initialiser
    first). Retail has zeros there, the segment keeps its length (nothing after it moves). -> (new object bytes, blanked bytes) when a run
    of HEADER_LITERALS lies after every referenced offset and public, nothing points into it, and retail_head (which must cover the whole
    segment) is zero over it; the run's bytes become zeros in the LEDATA. Else None."""
    import obj_externs
    L = lens[seg]; fx = obj_externs.fixups(path)
    for S in range(L):
        k = S; run = 0
        while True:
            h = next((x for x in HEADER_LITERALS if img[k:].startswith(x)), None)
            if not h: break
            k += len(h)
        if k > S and not any(img[k:L]): break
    else: return None
    refs = [f[5] for f in fx if f[3] == 'seg' and f[4] == seg] + [o for sn, o in pubs.values() if sn == seg]
    if any(r >= S for r in refs) or any(f[0] == seg and f[1] >= S for f in fx): return None
    if len(retail_head) < L or any(retail_head[S:k]): return None
    lnames = ['']; segnames = ['']; out = []
    for t, b, _ in omf.records(data):
        if t == 0x96:
            j = 0
            while j < len(b): n = b[j]; lnames.append(b[j + 1:j + 1 + n].decode('latin-1')); j += 1 + n
        elif t in (0x98, 0x99):
            j = 1 + (2 if t == 0x98 else 4); ni = b[j] if b[j] < 128 else ((b[j] & 0x7f) << 8 | b[j + 1]); segnames.append(lnames[ni])
        elif t in (0xA0, 0xA1):
            v, j = _idx(b, 0)
            if v < len(segnames) and segnames[v] == seg:
                w = 4 if t == 0xA1 else 2; off = int.from_bytes(b[j:j + w], 'little'); body = bytearray(b[j + w:])
                for a in range(max(S, off), min(k, off + len(body))): body[a - off] = 0
                out.append(omf.encode(t, b[:j + w] + bytes(body))); continue
        out.append(omf.encode(t, b))
    return b''.join(out), bytes(img[S:k])

def strip_leading_literals(path, retail_head, seg='_DATA'):
    """Quirk O3b (docs/BORLAND_QUIRKS.md, 2026-11-23): a partial file (a TAIL part of a 1999 file) that includes the GUI headers gets
    their unreferenced default-argument literals (".dtb" ".dtf" ".sae": HEADER_LITERALS) at the start of its _DATA, before its own
    literals; in retail the 1999 file holds them once, at its first literal, owned by its first part. -> (new object bytes, stripped
    bytes) when SEG starts with a run of HEADER_LITERALS that retail_head (retail's bytes at the part's _DATA address) does NOT start
    with, and no public, fixup site or fixup target lies in that run; else None. Every later offset moves down by the run's length:
    LEDATA offsets, the first record's fixup locations, public offsets, and the dword at every fixup site that targets SEG (Borland
    keeps the target offset there; a fixup with an explicit displacement is refused).
    Gate (2026-11-23): fired on none of the 574 swapped files; hudManager_p6 (5 B) then matched retail, ALL CHECKS PASSED 577 files."""
    import obj_externs
    lens, pubs = obj_externs.layout(path)
    if not lens.get(seg): return None
    data = open(path, 'rb').read()
    # the segment's bytes, to measure the run
    lnames = ['']; segnames = ['']; img = bytearray(lens[seg])
    for t, b, _ in omf.records(data):
        if t == 0x96:
            k = 0
            while k < len(b): n = b[k]; lnames.append(b[k + 1:k + 1 + n].decode('latin-1')); k += 1 + n
        elif t in (0x98, 0x99):
            k = 1 + (2 if t == 0x98 else 4); ni = b[k] if b[k] < 128 else ((b[k] & 0x7f) << 8 | b[k + 1]); segnames.append(lnames[ni])
        elif t in (0xA0, 0xA1):
            v, k = _idx(b, 0)
            if v < len(segnames) and segnames[v] == seg:
                off = struct.unpack_from('<I' if t == 0xA1 else '<H', b, k)[0]; body = b[k + (4 if t == 0xA1 else 2):]
                img[off:off + len(body)] = body
    P = 0
    while True:
        h = next((x for x in HEADER_LITERALS if img[P:].startswith(x)), None)
        if not h: break
        P += len(h)
    if not P:
        return _blank_trailing_literals(path, data, img, lens, pubs, retail_head, seg)
    if bytes(retail_head[:P]) == bytes(img[:P]): return None
    if any(sn == seg and o < P for sn, o in pubs.values()): return None
    fx = obj_externs.fixups(path)
    if any(f[0] == seg and f[1] < P for f in fx): return None
    if any(f[3] == 'seg' and f[4] == seg and f[5] < P for f in fx): return None
    # an aligned item after the run (an array initialiser: vehCustController saveEditFieldFocus' 84-byte template) starts at the next
    # dword: take the zero padding up to it too, so that it stays aligned (only when the first referenced offset is exactly there)
    A = (P + 3) & ~3; refs = [f[5] for f in fx if f[3] == 'seg' and f[4] == seg]
    if A > P and refs and min(refs) == A and not any(img[P:A]) and not any(sn == seg and P <= o < A for sn, o in pubs.values()) \
       and bytes(retail_head[:P]) != bytes(img[:P]):
        P = A
    L = lens[seg]; pad = (-(L - P)) % 4 if L % 4 == 0 else 0   # keep the dword padding: the linker fills a gap with 0x90, retail has 0
    # Trailing cut (FearDynamicDataPlugin_p2, 2026-11-24): the object's own padding (up to 3 zero bytes) counts from its old start, so
    # after the strip the run can end past retail's: 15 B stripped, 709 B left of which the last is old padding, padded to 712, while
    # retail's run ends at 708 (0x6e82e0, the class's vtable block, a relocated dword). Cut whole dwords off the end while they hold
    # only the object's padding (zero, no public, no fixup) and retail's bytes there are not zero (another item, not padding).
    NL = L - P + pad; fx = obj_externs.fixups(path)
    while NL - 4 >= L - P - 3 and NL <= len(retail_head):
        lo = NL - 4
        if any(img[P + k] for k in range(lo, min(NL, L - P))) or not any(retail_head[lo:NL]): break
        if any(sn == seg and o - P >= lo for sn, o in pubs.values()): break
        if any(f[0] == seg and f[1] - P >= lo for f in fx) or any(f[3] == 'seg' and f[4] == seg and f[5] - P >= lo for f in fx): break
        NL -= 4
    pad = max(0, NL - (L - P))
    out = []; nseg = 0; si = None; k_fix = 0; pend = None   # pend: [type, seg name, seg index, offset, body(bytearray), trim, prefix bytes]
    segnames2 = ['']; pend_fix = []                           # the FIXUPP records after the pending LEDATA, emitted after it
    def flush():
        nonlocal pend
        if pend:
            t, sn, sidx, off, body, trim, pre = pend
            if sn == seg:
                off = off - P if off >= P else 0
                del body[max(0, NL - off):]                             # the trailing cut above
            out.append(omf.encode(t, pre + struct.pack('<I' if t == 0xA1 else '<H', off) + bytes(body)))
            pend = None
        out.extend(pend_fix); pend_fix.clear()
    for t, b, _ in omf.records(data):
        if t in (0x98, 0x99):
            nseg += 1; w = 2 if t == 0x98 else 4; k = 1 + w
            ni = b[k] if b[k] < 128 else ((b[k] & 0x7f) << 8 | b[k + 1]); segnames2.append(lnames[ni])
            if lnames[ni] == seg:
                si = nseg; ln = int.from_bytes(b[1:1 + w], 'little')
                flush(); out.append(omf.encode(t, b[:1] + NL.to_bytes(w, 'little') + b[k:])); continue
        if t in (0xA0, 0xA1):
            flush()
            v, k = _idx(b, 0); off = struct.unpack_from('<I' if t == 0xA1 else '<H', b, k)[0]; body = bytearray(b[k + (4 if t == 0xA1 else 2):])
            sn = segnames2[v] if v < len(segnames2) else None; trim = 0
            if sn == seg and off < P:
                trim = P - off; body = body[trim:]
            pend = [t, sn, v, off, body, trim, b[:k]]
            # remember the absolute offsets this record covers, for the fixups that follow
            continue
        if t in (0x9C, 0x9D):
            items = omf.fixupp_items(b, t == 0x9D); new = []
            for kind, v in items:
                if kind == 'thread': new.append((kind, v)); continue
                f = fx[k_fix]; k_fix += 1
                m, lt, dofs, fd, frame_d, targ_d, disp = v
                if pend and pend[5]: dofs -= pend[5]
                if f[3] == 'seg' and f[4] == seg:
                    if disp is not None: return None
                    if pend is None: return None
                    body = pend[4]; cur = struct.unpack_from('<I', body, dofs)[0]; struct.pack_into('<I', body, dofs, cur - P)
                new.append((kind, (m, lt, dofs, fd, frame_d, targ_d, disp)))
            (pend_fix if pend else out).append(omf.fixupp_encode(new, t == 0x9D)); continue
        if t in (0x90, 0x91, 0xB6, 0xB7):
            flush(); w = 4 if t & 1 else 2
            g, k = _idx(b, 0); s, k = _idx(b, k)
            if s == si:
                nb = bytearray(b[:k])
                while k < len(b):
                    n = b[k]; nm = b[k:k + 1 + n]; k += 1 + n; o = int.from_bytes(b[k:k + w], 'little'); k += w
                    ti, k2 = _idx(b, k); tb = b[k:k2]; k = k2
                    nb += nm + (o - P).to_bytes(w, 'little') + tb
                out.append(omf.encode(t, bytes(nb))); continue
            out.append(omf.encode(t, b)); continue
        if t in (0x8A, 0x8B) and pad: flush(); out.append(omf.ledata(si, L - P, bytes(pad)))   # before MODEND
        flush(); out.append(omf.encode(t, b))
    flush()
    assert si is not None and k_fix == len(fx), (si, k_fix, len(fx))
    return b''.join(out), bytes(img[:P])

def borrow_data_edges(path, retail, head, reloc_free, seg='_DATA', end=None):
    """Mid-dword _DATA (docs/HARNESS.md "Mid-dword _DATA", 2026-11-24): a partial file whose retail literal run starts and/or ends
    mid-dword. In the 1999 link the run sat inside the file's one _DATA; a compiled object's _DATA is dword-aligned and ILINK32 lays
    every contribution out dword-aligned (measured: a SEGDEF with byte alignment A=1 is still placed on a dword, the gap filled with
    0x90). The part's _DATA is therefore widened to the enclosing dwords with retail's own bytes of the neighbouring (delinked) data:
    `head` bytes before (retail[0:head], retail = its bytes from the dword below the run), and after the part's own bytes up to the
    next dword; trailing zero bytes of the object that follow another zero (padding after the last literal's terminator) and lie
    where retail is NOT zero are replaced by retail's bytes the same way (at most 7: the compiler's dword padding plus the padding O3b keeps). Refused (None) when a public, a fixup site or a
    fixup target lies in replaced padding, a fixup that targets the segment carries an explicit displacement, or reloc_free(lo, hi)
    (segment offsets) says retail relocates a borrowed byte. -> (new object bytes, head bytes, tail bytes) or None when nothing changes.
    Every _DATA offset moves up by `head`: LEDATA offsets, public offsets, the dword at every fixup site that targets SEG.
    Gate (2026-11-24): fired on none of the 613 swapped files (relink unchanged, ALL CHECKS PASSED); with staticShape_p2c
    (inspectRead/inspectWrite, 5,581 B, run 0x6ba3da-0x6ba46d), staticShape_p1h, vehicle_m3d and simCameraOrbit_p8 (end only) added,
    4 of 4 matched retail: ALL CHECKS PASSED, 618 lines. First round (SEGDEF byte alignment) failed: ILINK32 still dword-aligns.
    2026-11-30: also fires on an aligned run of odd length whose retail tail is not 0x90 (dustManager_p1c); 1064 lines ALL CHECKS PASSED.
    2026-12-03 (156th): the tail LEDATA goes right after SEG's last LEDATA and its fixups, not before MODEND: after other segments'
    records ILINK32 ignored it (joinDelegate_sx2 'cDe', debriefDelegate_st1 '$' came out 00 although the copy held them). Gate: both
    in, 1278 lines ALL CHECKS PASSED.
    2026-12-05 (176th), END (swaps key DATAEND=ADDR, given as an offset from the dword below the run): the part's run ends mid-dword
    and the NEXT swapped part already starts in that dword (its own MIDDW head borrows retail's bytes there); two contributions cannot
    share a dword, so this part's _DATA ends at END (a dword, inside its own bytes) instead of widening: the bytes it drops must equal
    retail's and no public, fixup site or fixup target may lie in them (flyer_rb4 against flyer_rb7 at 0x6b9437). Gate: flyer_rb4, the merged
    simGuiHudBase_vd1 (against ri3) and vehicle_p1n (so that vehicle_p1o can borrow 0x6c6154) with it: ALL CHECKS PASSED, 1314 lines."""
    import obj_externs
    lens, pubs = obj_externs.layout(path)
    L = lens.get(seg)
    if not L: return None
    data = open(path, 'rb').read()
    lnames = ['']; segnames = ['']; img = bytearray(L)
    for t, b, _ in omf.records(data):
        if t == 0x96:
            j = 0
            while j < len(b): n = b[j]; lnames.append(b[j + 1:j + 1 + n].decode('latin-1')); j += 1 + n
        elif t in (0x98, 0x99):
            j = 1 + (2 if t == 0x98 else 4); ni = b[j] if b[j] < 128 else ((b[j] & 0x7f) << 8 | b[j + 1]); segnames.append(lnames[ni])
        elif t in (0xA0, 0xA1):
            v, j = _idx(b, 0)
            if v < len(segnames) and segnames[v] == seg:
                w = 4 if t == 0xA1 else 2; off = int.from_bytes(b[j:j + w], 'little'); body = b[j + w:]; img[off:off + len(body)] = body
    if len(retail) < head + L + 4: return None
    fx = obj_externs.fixups(path)
    refs = [f[5] for f in fx if f[3] == 'seg' and f[4] == seg] + [o for sn, o in pubs.values() if sn == seg] + [f[1] + 3 for f in fx if f[0] == seg]
    N = L
    while L - N < 7 and N >= 2 and img[N - 1] == 0 and img[N - 2] == 0 and retail[head + N - 1] != 0 and not any(r >= N - 1 for r in refs):
        N -= 1
    T = (head + N + 3) & ~3                                              # the segment ends on the next dword after the part's own bytes
    if end is not None:                                                  # DATAEND: the next part owns the dword the run ends in
        if end & 3 or not head < end < head + N or any(r >= end - head for r in refs) or bytes(img[end - head:N]) != bytes(retail[end:head + N]):
            return None
        N = end - head; T = end
    if head == 0 and N == L and all(c == 0x90 for c in retail[N:T]): return None   # aligned, no padding on retail bytes, and
    # ILINK32's own 0x90 fill to the next dword is what retail has: nothing to do. (2026-11-30: before, an aligned run whose length is
    # not a dword was always let through; dustManager_p1c's 225-B table 0x6bb238 then got 0x90 0x90 0x90 where retail has 0 0 0.
    # Borrowing ILINK's own 0x90 fill instead broke the TASM module ts_shadow (2 B at 0x7007aa), so that case still returns here.)
    if not reloc_free(0, head) or not reloc_free(head + N, T): return None
    hb = bytes(retail[:head]); tb = bytes(retail[head + N:T])
    out = []; segnames = ['']; nseg = 0; si = None; k_fix = 0; pend = None   # pend: [type, prefix, seg index, offset, body]
    big_ = True; hb_done = b''
    pend_fix = []; last_si = [None]                                     # out index just after SEG's last LEDATA and its fixups
    def flush():
        nonlocal pend
        if pend and pend[0] == 'drop': pend = None
        own = False
        if pend:
            t, pre, v, off, body = pend
            if v == si: off += head; own = True
            out.append(omf.encode(t, pre + struct.pack('<I' if t == 0xA1 else '<H', off) + bytes(body)))
            pend = None
        out.extend(pend_fix); pend_fix.clear()
        if own: last_si[0] = len(out)
    for t, b, _ in omf.records(data):
        if t in (0x98, 0x99):
            nseg += 1; w = 2 if t == 0x98 else 4; j = 1 + w
            ni = b[j] if b[j] < 128 else ((b[j] & 0x7f) << 8 | b[j + 1]); segnames.append(lnames[ni])
            if lnames[ni] == seg:
                si = nseg; big_ = t == 0x99; flush(); out.append(omf.encode(t, b[:1] + T.to_bytes(w, 'little') + b[j:])); continue
        if t in (0xA0, 0xA1):
            flush()
            v, j = _idx(b, 0); w = 4 if t == 0xA1 else 2; off = int.from_bytes(b[j:j + w], 'little'); body = bytearray(b[j + w:])
            if v == si and hb:                                            # ILINK32 wants a segment's LEDATA in offset order (measured: a
                out.append(omf.ledata(si, 0, hb, big=big_)); hb_done = hb; hb = b''   # record at 0 after the others landed at their end)
            if v == si:
                if off >= N: body = None                                  # padding only (O3b appends such a record)
                else: body = body[:N - off]
            pend = [t, b[:j], v, off, body] if body is not None else ['drop']
            continue
        if t in (0x9C, 0x9D):
            items = omf.fixupp_items(b, t == 0x9D); new = []
            for kind, v in items:
                if kind == 'thread': new.append((kind, v)); continue
                f = fx[k_fix]; k_fix += 1
                m, lt, dofs, fd, frame_d, targ_d, disp = v
                if pend is None or pend[0] == 'drop': return None
                if f[0] == seg and dofs + 4 > N - pend[3] + 0 and pend[2] == si: return None
                if f[3] == 'seg' and f[4] == seg:
                    if disp is not None: return None
                    body = pend[4]; cur = struct.unpack_from('<I', body, dofs)[0]; struct.pack_into('<I', body, dofs, cur + head)
                new.append((kind, v))
            pend_fix.append(omf.fixupp_encode(new, t == 0x9D)); continue
        if t in (0x90, 0x91, 0xB6, 0xB7):
            flush(); w = 4 if t & 1 else 2
            g, k = _idx(b, 0); s_, k = _idx(b, k)
            if s_ == si:
                nb = bytearray(b[:k])
                while k < len(b):
                    n = b[k]; nm = b[k:k + 1 + n]; k += 1 + n; o = int.from_bytes(b[k:k + w], 'little'); k += w
                    ti, k2 = _idx(b, k); tbb = b[k:k2]; k = k2
                    nb += nm + (o + head).to_bytes(w, 'little') + tbb
                out.append(omf.encode(t, bytes(nb))); continue
            out.append(omf.encode(t, b)); continue
        flush()
        if t in (0x8A, 0x8B) and tb:                                      # the record type of the segment's own LEDATA (0xA0 in a SEGDEF 0x98
            # object), right after SEG's last LEDATA and its fixups (2026-12-03, 156th: before MODEND, after other segments' LEDATA, ILINK32
            # dropped it: joinDelegate_sx2 / debriefDelegate_st1 got 00 where the borrowed tail bytes were)
            rec = omf.ledata(si, head + N, tb, big=big_)
            if last_si[0] is None: out.append(rec)
            else: out.insert(last_si[0], rec)
        out.append(omf.encode(t, b))
    flush()
    assert si is not None and k_fix == len(fx) and not hb, (si, k_fix, len(fx))
    return b''.join(out), hb_done, tb

def segment_image(path, seg='_DATA'):
    """-> bytes of segment SEG of an OMF object as its LEDATA records give them (zero where none does; fixup sites hold the addend)."""
    import obj_externs
    L = obj_externs.layout(path)[0].get(seg, 0); img = bytearray(L); lnames = ['']; segnames = ['']
    for t, b, _ in omf.records(open(path, 'rb').read()):
        if t == 0x96:
            j = 0
            while j < len(b): n = b[j]; lnames.append(b[j + 1:j + 1 + n].decode('latin-1')); j += 1 + n
        elif t in (0x98, 0x99):
            j = 1 + (2 if t == 0x98 else 4); ni = b[j] if b[j] < 128 else ((b[j] & 0x7f) << 8 | b[j + 1]); segnames.append(lnames[ni])
        elif t in (0xA0, 0xA1):
            v, j = _idx(b, 0)
            if v < len(segnames) and segnames[v] == seg:
                w = 4 if t == 0xA1 else 2; off = int.from_bytes(b[j:j + w], 'little'); body = b[j + w:]; img[off:off + len(body)] = body
    return bytes(img)

def split_data_head(path, P, extname, seg='_DATA'):
    """Two-piece _DATA (docs/DELINK.md "Two-piece _DATA", 2026-11-24): a partial file whose _DATA opens with a piece of P bytes that
    retail keeps ELSEWHERE (in the 1999 file it came first, before the literals of an earlier part: netCSDelegate_p2's 8 B static
    data at 0x713dd8 precedes part 1's literals at 0x713de0, its own literals follow from 0x714087). ILINK32 lays one object's _DATA
    out as one contribution, so the piece is cut out: its bytes are linked from retail (the delinked neighbour) and the object refers
    to them through a new external EXTNAME (defined by the delinked part at the piece's retail address). The caller checks the piece's
    bytes and relocations against retail first. -> (new object bytes, piece bytes) or None. Changes: [0, P) leaves the LEDATA records
    (with the fixups whose site lies there); fixups targeting SEG below P target EXTNAME instead (the site dword, Borland's target
    offset, stays: EXTNAME is the piece's start); those at or above P have P taken off the site dword; publics and the SEGDEF length
    move down by P (the dword padding is kept). Refused when a public lies in the piece or a fixup carries an explicit displacement."""
    import obj_externs
    lens, pubs = obj_externs.layout(path)
    L = lens.get(seg)
    if not L or P <= 0 or P >= L: return None
    if any(sn == seg and o < P for sn, o in pubs.values()): return None
    data = open(path, 'rb').read(); recs = omf.records(data)
    fx = obj_externs.fixups(path)
    lnames = ['']; nseg = 0; si = None; ext = 0; img = bytearray(L); segnames = ['']
    for t, b, _ in recs:
        if t == 0x96:
            j = 0
            while j < len(b): n = b[j]; lnames.append(b[j + 1:j + 1 + n].decode('latin-1')); j += 1 + n
        elif t in (0x98, 0x99):
            j = 1 + (2 if t == 0x98 else 4); ni = b[j] if b[j] < 128 else ((b[j] & 0x7f) << 8 | b[j + 1]); segnames.append(lnames[ni])
        elif t == 0x8C:
            j = 0
            while j < len(b): n = b[j]; j += 1 + n; _, j = _idx(b, j); ext += 1
        elif t == 0xB0: ext += len(_comdef_entries(b))
        elif t in (0xA2, 0xA3):
            v, j = _idx(b, 0)
            if v < len(segnames) and segnames[v] == seg: return None            # iterated data in the segment: not handled
        elif t in (0xA0, 0xA1):
            v, j = _idx(b, 0)
            if v < len(segnames) and segnames[v] == seg:
                w = 4 if t == 0xA1 else 2; off = int.from_bytes(b[j:j + w], 'little'); body = b[j + w:]; img[off:off + len(body)] = body
    newext = ext + 1
    last_ext = max(k for k, (t, b, _) in enumerate(recs) if t in (0x8C, 0xB0))
    pad = (-(L - P)) % 4 if L % 4 == 0 else 0
    out = []; k_fix = 0; pend = None; pend_fix = []; segnames2 = ['']; nseg = 0; tthreads = {}
    def flush():
        nonlocal pend
        if pend and pend[0] != 'drop':
            t, pre, v, off, body = pend[:5]
            out.append(omf.encode(t, pre + struct.pack('<I' if t == 0xA1 else '<H', off) + bytes(body)))
        pend = None
        out.extend(pend_fix); pend_fix.clear()
    big_ = True
    for k_rec, (t, b, _) in enumerate(recs):
        if t in (0x98, 0x99):
            nseg += 1; w = 2 if t == 0x98 else 4; j = 1 + w
            ni = b[j] if b[j] < 128 else ((b[j] & 0x7f) << 8 | b[j + 1]); segnames2.append(lnames[ni])
            if lnames[ni] == seg:
                si = nseg; big_ = t == 0x99; flush(); out.append(omf.encode(t, b[:1] + (L - P + pad).to_bytes(w, 'little') + b[j:])); continue
        if t in (0xA0, 0xA1):
            flush()
            v, j = _idx(b, 0); w = 4 if t == 0xA1 else 2; off = int.from_bytes(b[j:j + w], 'little'); body = bytearray(b[j + w:])
            trim = 0
            if v == si:
                if off + len(body) <= P: pend = ['drop', 0, v, off, None, P - off]; continue
                trim = max(0, P - off); body = body[trim:]; off = max(off, P) - P
            pend = [t, b[:j], v, off, body, trim]
            continue
        if t in (0x9C, 0x9D):
            new = []
            for kind, v in omf.fixupp_items(b, t == 0x9D):
                if kind == 'thread':
                    b0 = v[0]
                    if not (b0 >> 6) & 1: tthreads[b0 & 3] = v
                    new.append((kind, v)); continue
                f = fx[k_fix]; k_fix += 1
                m, lt, dofs, fd, frame_d, targ_d, disp = v
                if pend is None: return None
                if pend[2] == si:                                           # a site inside the segment itself
                    if pend[0] == 'drop' or dofs < pend[5]: continue          # in the piece: goes with it
                    dofs -= pend[5]
                if f[3] == 'seg' and f[4] == seg:
                    if disp is not None: return None
                    body = pend[4]; cur = struct.unpack_from('<I', body, dofs)[0]
                    if cur < P:                                             # into the piece: the new external, explicit target
                        fd = (fd & ~0x0b) | 2; targ_d = newext
                    else: struct.pack_into('<I', body, dofs, cur - P)
                new.append((kind, (m, lt, dofs, fd, frame_d, targ_d, disp)))
            (pend_fix if pend else out).append(omf.fixupp_encode(new, t == 0x9D)); continue
        if t in (0x90, 0x91, 0xB6, 0xB7):
            flush(); w = 4 if t & 1 else 2
            g, k = _idx(b, 0); s_, k = _idx(b, k)
            if s_ == si:
                nb = bytearray(b[:k])
                while k < len(b):
                    n = b[k]; nm = b[k:k + 1 + n]; k += 1 + n; o = int.from_bytes(b[k:k + w], 'little'); k += w
                    ti, k2 = _idx(b, k); tbb = b[k:k2]; k = k2
                    nb += nm + (o - P).to_bytes(w, 'little') + tbb
                out.append(omf.encode(t, bytes(nb))); continue
            out.append(omf.encode(t, b)); continue
        if t in (0x8A, 0x8B) and pad: flush(); out.append(omf.ledata(si, L - P, bytes(pad), big=big_))
        flush(); out.append(omf.encode(t, b))
        if k_rec == last_ext: out.append(omf.encode(0x8C, omf.name(extname) + omf.index(0)))   # after the last external-defining record
    flush()
    assert si is not None and k_fix == len(fx), (si, k_fix, len(fx))
    return b''.join(out), bytes(img[:P])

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
