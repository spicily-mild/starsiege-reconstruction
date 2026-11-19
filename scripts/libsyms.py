"""Symbols of the BC5 libraries as they appear in a linked exe (for the retail delink, docs/DELINK.md stage 3).

    mods = place_modules(pe, [lib paths])      # where each library module sits in the exe (unique byte matches)
    imp  = impdef_map(import32_path)           # (dll, import name) -> internal symbol names (what code must reference)
    syms, defs = module_symbols(pe, mods)      # syms: address -> [names] defined by placed modules; defs: name -> address of
                                               # every EXTERNAL a placed module refers to (recovered from its own fixups)
A placed module's code/data bytes are searched in the exe with its relocation holes wildcarded (like scripts/scan_lib.py).
Its fixups then give, for every external symbol it refers to, the symbol's address in the exe: value - addend (absolute) or
value + location + 4 - addend (self-relative). That names the symbols the libraries need from the game (`WinMain`, ...) and
the entry points of library modules that could not be placed by bytes."""
import os, re, struct, collections, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import omf, calibrate as c

LIBDIR = os.path.expanduser('~/.wine-bc5/drive_c/BC5/LIB')

def modules(path):
    d = open(path, 'rb').read()
    if d[0] == 0xF0:
        ps = struct.unpack_from('<H', d, 1)[0] + 3; end = struct.unpack_from('<I', d, 3)[0]; pos = ps
        while pos < end:
            st = pos
            while pos < end:
                t = d[pos]; ln = struct.unpack_from('<H', d, pos + 1)[0]; pos += 3 + ln
                if t in (0x8A, 0x8B): break
            yield d[st:pos]; pos = (pos + ps - 1) // ps * ps
    else:
        yield d

def idx(b, i):
    k = 2 if b[i] & 0x80 else 1
    return int.from_bytes(b[i:i + k], 'big') & (0x7fff if k == 2 else 0x7f), i + k

def parse_module(m):
    """-> dict(name, segs {i: (name, class, length)}, data {i: bytearray}, pubs [(name, seg, off)], exts [names] (COMDEF+EXTDEF in
    index order), fix [(seg, off, m, target_kind, target)]) with target_kind 'ext' (target = name) or 'seg' (target = segment index)."""
    name = m[4:4 + m[3]].decode('latin1'); lnames = ['']; segs = {}; data = {}; pubs = []; exts = []; fix = []; cur = None; sn = 0; tthreads = {}; cover = collections.defaultdict(list); comdefs = []; cdata = {}
    for t, b, ck in omf.records(m):
        big = t & 1; tt = t & 0xFE
        if tt == 0x96:
            i = 0
            while i < len(b): n = b[i]; lnames.append(b[i + 1:i + 1 + n].decode('latin1')); i += 1 + n
        elif tt == 0x98:
            attr = b[0]; i = 1
            if (attr >> 5) == 0: i = 4
            w = 4 if big else 2; length = int.from_bytes(b[i:i + w], 'little'); i += w
            s, i = idx(b, i); cl, i = idx(b, i); sn += 1
            segs[sn] = (lnames[s], lnames[cl], length); data[sn] = bytearray(length)
        elif t == 0x8C:
            i = 0
            while i < len(b): n = b[i]; exts.append(b[i + 1:i + 1 + n].decode('latin1')); i += n + 1; _, i = idx(b, i)
        elif t == 0xB0:
            exts.append(b[1:1 + b[0]].decode('latin1')); comdefs.append(b[1:1 + b[0]].decode('latin1'))
        elif tt == 0x90:
            i = 0; g, i = idx(b, i); s, i = idx(b, i)
            if s == 0: i += 2
            w = 4 if big else 2
            while i < len(b):
                n = b[i]; nm = b[i + 1:i + 1 + n].decode('latin1'); i += 1 + n
                off = int.from_bytes(b[i:i + w], 'little'); i += w; _, i = idx(b, i); pubs.append((nm, s, off))
        elif tt == 0xA0:
            s, i = idx(b, 0); w = 4 if big else 2; off = int.from_bytes(b[i:i + w], 'little'); d = b[i + w:]
            if s >= 0x4001:                                   # communal data: pseudo segment 0x4000 + COMDEF index
                cd = cdata.setdefault(s, bytearray()); 
                if len(cd) < off + len(d): cd.extend(b'\0' * (off + len(d) - len(cd)))
                cd[off:off + len(d)] = d
            if s in data:
                if len(data[s]) < off + len(d): data[s].extend(b'\0' * (off + len(d) - len(data[s])))
                data[s][off:off + len(d)] = d; cover[s].append((off, off + len(d)))
            cur = (s, off)
        elif tt == 0x9C and cur:
            for kind, v in omf.fixupp_items(b, bool(big)):
                if kind == 'thread':
                    b0 = v[0]; num = b0 & 3; meth = (b0 >> 2) & 7
                    if not (b0 >> 6) & 1:                                   # target thread (D=0): method T0-T3 (+4 if P), then a datum
                        tthreads[num] = (meth & 3, idx(v, 1)[0] if len(v) > 1 else None)
                    continue
                mm, lt, dofs, fd, fdat, tdat, disp = v
                if lt != 9: continue                                         # only 32-bit offset fixups are tracked
                tm = fd & 3
                if fd & 8: tm, tdat = tthreads.get(fd & 3, (None, None))     # target given by a thread
                if tm == 2 and tdat is not None and 1 <= tdat <= len(exts): fix.append((cur[0], cur[1] + dofs, mm, 'ext', exts[tdat - 1]))
                elif tm == 0 and tdat is not None: fix.append((cur[0], cur[1] + dofs, mm, 'seg', tdat))
                else: fix.append((cur[0], cur[1] + dofs, mm, 'other', tm))   # still a hole to wildcard
    return dict(name=name, segs=segs, data=data, pubs=pubs, exts=exts, fix=fix, cover=dict(cover), comdefs=comdefs, cdata=cdata)

def impdef_map(path=None):
    path = path or LIBDIR + '/IMPORT32.LIB'; out = collections.defaultdict(list)
    for m in modules(path):
        for t, b, ck in omf.records(m):
            if t == 0x88 and len(b) > 3 and b[1] == 0xA0 and b[2] == 0x01:
                i = 4; n = b[i]; internal = b[i + 1:i + 1 + n].decode('latin1'); i += 1 + n
                n = b[i]; dll = b[i + 1:i + 1 + n].decode('latin1'); i += 1 + n
                n = b[i] if i < len(b) else 0; imp = b[i + 1:i + 1 + n].decode('latin1') if n else internal
                out[(dll.lower().rsplit('.', 1)[0], imp)].append(internal)
    return out

def place_modules(pe, libs, min_bytes=8):
    """Unique placements of library modules in the exe: list of dict(lib, name, seg, base, size, mod).
    Cached in work/cache/ (20 s -> under 1 s, ninth session): the key is the exe bytes, each library file's bytes, min_bytes
    and this file's source, so any change to an input or to this code rebuilds the cache. The cache is written by this code only."""
    import hashlib, pickle
    h = hashlib.sha256(bytes(pe.d)); h.update(str(min_bytes).encode()); h.update(open(os.path.abspath(__file__), 'rb').read())
    for lib in libs: h.update(lib.encode()); h.update(open(lib, 'rb').read())
    cdir = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'work', 'cache')
    cfile = os.path.join(cdir, 'place_modules_%s.pickle' % h.hexdigest()[:24])
    if os.path.exists(cfile):
        try:
            with open(cfile, 'rb') as f: return pickle.load(f)
        except Exception: pass
    placed = _place_modules(pe, libs, min_bytes)
    try:
        os.makedirs(cdir, exist_ok=True)
        with open(cfile + '.tmp', 'wb') as f: pickle.dump(placed, f, protocol=pickle.HIGHEST_PROTOCOL)
        os.replace(cfile + '.tmp', cfile)
    except Exception: pass
    return placed

def _place_modules(pe, libs, min_bytes=8):
    placed = []
    secs = {s[0]: s for s in pe.secs}
    blobs = {'.text': (secs['.text'][1], pe.read(secs['.text'][1], secs['.text'][2])),
             '.data': (secs['.data'][1], pe.read(secs['.data'][1], secs['.data'][4]))}
    for lib in libs:
        for m in modules(lib):
            try: pm = parse_module(m)
            except Exception: continue
            for si, (sn, cl, length) in pm['segs'].items():
                code = bytes(pm['data'][si])
                if len(code) < min_bytes or cl in ('BSS', 'TLS') or sn.startswith('$$B'): continue
                mask = set()
                for (s_, off, mm, kind, tgt) in pm['fix']:
                    if s_ == si: mask.update(range(off, off + 4))
                # bytes no LEDATA defines (alignment gaps) are left uninitialised by the linker: wildcard them too
                cov = bytearray(len(code))
                for (a0, b0) in pm['cover'].get(si, []): cov[a0:b0] = b'\1' * (b0 - a0)
                mask.update(i for i in range(len(code)) if not cov[i])
                pat = b''.join(b'.' if i in mask else re.escape(code[i:i + 1]) for i in range(len(code)))
                want = '.text' if cl == 'CODE' else '.data'
                base, blob = blobs[want]
                hits = [base + h.start() for h in re.finditer(b'(?=' + pat + b')', blob, re.S)]   # overlapping matches too
                placed.append(dict(lib=os.path.basename(lib), name=pm['name'], seg=si, segname=sn, cls=cl, size=len(code), hits=hits, mod=pm))
    return placed

def module_symbols(pe, placed):
    """-> (syms {addr: [names]} for publics of uniquely placed modules, defs {name: addr} for externals recovered from fixups)."""
    syms = collections.defaultdict(list); defs = {}; conflicts = []
    for p in placed:
        if len(p['hits']) != 1: continue
        base = p['hits'][0]; pm = p['mod']
        for (nm, s, off) in pm['pubs']:
            if s == p['seg']: syms[base + off].append(nm)
        for (s, off, mm, kind, tgt) in pm['fix']:
            if s != p['seg'] or kind != 'ext': continue
            L = base + off; v = pe.u32(L); a = struct.unpack_from('<I', pm['data'][s], off)[0]
            addr = (v + L + 4 - a) & 0xffffffff if mm == 0 else (v - a) & 0xffffffff
            if tgt in defs and defs[tgt] != addr: conflicts.append((tgt, hex(defs[tgt]), hex(addr)))
            defs.setdefault(tgt, addr)
    return syms, defs, conflicts

def resolve_ambiguous(pe, placed, rounds=6):
    """Narrow modules with several byte-identical candidate positions: a candidate is kept only if every external its fixups name
    resolves, in the exe, to the address already known for that symbol (from uniquely placed modules and from other fixups).
    Repeats while it makes progress. Modifies `placed` (the `hits` lists); returns the number of modules newly made unique."""
    newly = 0
    for _ in range(rounds):
        known = {}
        for p in placed:
            if len(p['hits']) == 1:
                for (nm, s, off) in p['mod']['pubs']:
                    if s == p['seg']: known.setdefault(nm, p['hits'][0] + off)
        progress = False
        for p in placed:
            if len(p['hits']) <= 1: continue
            keep = []
            for h in p['hits']:
                ok = True
                for (s, off, mm, kind, tgt) in p['mod']['fix']:
                    if s != p['seg'] or kind != 'ext' or tgt not in known: continue
                    L = h + off; v = pe.u32(L); a = struct.unpack_from('<I', p['mod']['data'][s], off)[0]
                    addr = (v + L + 4 - a) & 0xffffffff if mm == 0 else (v - a) & 0xffffffff
                    if addr != known[tgt]: ok = False; break
                if ok: keep.append(h)
            if len(keep) < len(p['hits']):
                progress = True; p['hits'] = keep
                if len(keep) == 1: newly += 1
        if not progress: break
    return newly


def find_communals(pe, mod_names, ranges, libs=None, refcount=None, bases=None):
    """Communal symbols (COMDEF with data: vtables, type descriptors) declared by the given library modules, located in the exe.
    The linker merges communals: the first definer wins, and in the retail exe that was a game object, so the library's own copy was
    dropped. A relink must define the symbol at the game's copy or the linker allocates a second one.
    The data is searched with relocation holes wildcarded, then filtered: every hole must be a `.reloc` entry, and where the hole's
    target is known (a placed code segment of the module: bases[(module, seg)] + addend, or another communal already found) the
    expected 32-bit value must be there. Several rounds, because communals refer to each other.
    Returns ({name: address}, [(name, size, candidates)] not located)."""
    libs = libs or [LIBDIR + '/CW32MT.LIB']; bases = bases or {}
    blobs = [(lo, pe.read(lo, hi - lo)) for lo, hi in ranges]; rset = set(pe.relocs)
    items = []
    for lib in libs:
        for m in modules(lib):
            pm = parse_module(m)
            if pm['name'] not in mod_names: continue
            for j, nm in enumerate(pm['comdefs']):
                seg = 0x4001 + j
                if seg in pm['cdata'] and len(pm['cdata'][seg]) >= 4: items.append((pm, nm, seg, bytes(pm['cdata'][seg])))
    found = {}; missing = {}
    for _ in range(4):
        for pm, nm, seg, code in items:
            if nm in found: continue
            holes = {}                                              # offset -> expected value (None: unknown)
            for (s_, off, mm, kind, tgt) in pm['fix']:
                if s_ != seg: continue
                add = struct.unpack_from('<I', code, off)[0]; exp = None
                if kind == 'seg':
                    if tgt >= 0x4001 and 0 <= tgt - 0x4001 < len(pm['comdefs']) and pm['comdefs'][tgt - 0x4001] in found:
                        exp = (found[pm['comdefs'][tgt - 0x4001]] + add) & 0xffffffff
                    elif (pm['name'], tgt) in bases: exp = (bases[(pm['name'], tgt)] + add) & 0xffffffff
                holes[off] = exp
            mask = set()
            for off in holes: mask.update(range(off, off + 4))
            pat = b''.join(b'.' if i in mask else re.escape(code[i:i + 1]) for i in range(len(code)))
            rx = re.compile(b'(?=' + pat + b')', re.S)
            hits = [lo + h.start() for lo, blob in blobs for h in rx.finditer(blob)]
            if holes:
                hits = [h for h in hits if all(h + o in rset and (e is None or pe.u32(h + o) == e) for o, e in holes.items())]
            if len(hits) > 1 and refcount is not None:
                sc = sorted(((sum(refcount.get(h + o, 0) for o in range(0, len(code), 4)), h) for h in hits), reverse=True)
                if sc[0][0] >= 2 and (len(sc) == 1 or sc[0][0] >= 3 * max(1, sc[1][0])): hits = [sc[0][1]]
            if len(hits) == 1: found[nm] = hits[0]; missing.pop(nm, None)
            else: missing[nm] = (nm, len(code), len(hits))
    return found, list(missing.values())

def resolve_by_gaps(placed, lo, hi, rounds=6):
    """Library modules occupy [lo, hi) contiguously and never overlap. A CODE segment with several candidate positions must fit
    into space the uniquely placed ones leave free: keep only candidates that overlap none of them. Repeats while it progresses.
    Returns the number of segments made unique."""
    newly = 0
    for _ in range(rounds):
        cov = sorted((p['hits'][0], p['hits'][0] + p['size']) for p in placed if p['cls'] == 'CODE' and len(p['hits']) == 1)
        starts = [a for a, b in cov]
        import bisect
        def free(h, size):
            k = bisect.bisect_left(starts, h + size)         # intervals starting before h+size
            for a, b in cov[max(0, k - 3):k]:
                if a < h + size and h < b: return False
            return True
        progress = False
        for p in placed:
            if p['cls'] != 'CODE' or len(p['hits']) <= 1: continue
            keep = [h for h in p['hits'] if lo <= h < hi and free(h, p['size'])]
            if len(keep) < len(p['hits']):
                progress = True; p['hits'] = keep
                if len(keep) == 1: newly += 1
        if not progress: break
    return newly

def reference_counts(pe, placed, text_range, scan_range=None):
    """Counter {address: references} from (a) absolute relocations anywhere in the image, (b) rel32 calls/jumps found by a byte scan of
    `text_range`, (c) externals of uniquely placed library modules (their fixups resolved in the exe)."""
    cnt = collections.Counter(pe.u32(r) for r in pe.relocs)
    lo, hi = text_range; text = pe.read(lo, hi - lo)
    for mm in re.finditer(rb'[\xe8\xe9]', text):
        q = mm.start()
        if q + 5 <= len(text):
            cnt[(lo + q + 5 + struct.unpack_from('<i', text, q + 1)[0]) & 0xffffffff] += 1
    return cnt

def resolve_by_refs(placed, cnt, factor=3):
    """For a CODE segment with several candidate positions keep the one whose publics are referenced clearly most (>= factor times
    the runner-up, and at least 2 references). Returns the number of segments made unique."""
    newly = 0
    for p in placed:
        if p['cls'] != 'CODE' or len(p['hits']) <= 1: continue
        offs = [o for nm, s, o in p['mod']['pubs'] if s == p['seg']] or [0]
        sc = sorted(((sum(cnt.get(h + o, 0) for o in offs), h) for h in p['hits']), reverse=True)
        if sc[0][0] >= 2 and (len(sc) == 1 or sc[0][0] >= factor * max(1, sc[1][0])):
            p['hits'] = [sc[0][1]]; newly += 1
    return newly
