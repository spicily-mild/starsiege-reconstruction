"""Stage 3 (docs/DELINK.md): delink the retail exe's game part as ONE giant object, relink it with c0w32.obj + the BC5 libraries and a
.res rebuilt from the exe, and report where the result differs from retail. Result (2026-11-17): same size, 0 bytes different outside
the documented uninitialised set (540 bytes) and the order of .reloc entries (same 73,434 entries).

usage: .venv/bin/python scripts/delink_retail.py [--no-link] [--cut N | --swap OBJ _TEXT=ADDR [_DATA=ADDR] ... | --swaps FILE [--prep-only]]        (repo root; needs work/out1000, BC5 under Wine, scripts/libsyms.py)
The giant object holds everything the game objects contributed: code [0x401108, 0x6a6684), data, BSS, and the startup-table entries
of the game (one `_INIT_` and one `_EXIT_` segment, synthesised from the table). Library parts (c0w32.obj, CW32MT.LIB modules,
IMPORT32.LIB thunks) are NOT included: the linker takes them from the original libraries, and the object refers to them by
symbol (names recovered from the libraries, scripts/libsyms.py) so that it pulls the same modules. Boundaries are estimates that the
relink checks (sizes and bytes); they are the parameters at the top of this file.
Output: work/retail_relink/ (game.obj, the response file, xrBStarsiege.exe) and a report of differing bytes by section."""
import sys, os, re, struct, subprocess, collections, csv, shutil
if __name__ != '__main__':                                          # eighth session: an `import delink_retail` for its PE reader ran the whole
    raise ImportError('delink_retail.py is a script: importing it would run the delinker and the relink. '   # delinker and relink as a side effect
                      'Use delink.PE(exe) for the PE reader and obj_externs / omf_communal for the object helpers.')
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
M4R = os.environ.get('SS_WORK', 'work/m4').rstrip('/'); M4 = os.path.join(ROOT, M4R)   # per-agent work folder (HARNESS: parallel agents)
RRR = os.environ.get('SS_RELINK', 'work/retail_relink').rstrip('/')   # relink output folder (per agent when SS_WORK is set)
sys.path.insert(0, ROOT + '/scripts')
import delink, libsyms as L

# ---- estimates (checked by the relink) -------------------------------------------------------------------------------------
TEXT0, TEXT1 = 0x401108, 0x6a6684            # game code: after c0w32's code, before the first RTL module
DATA0 = 0x6b47e4                              # after the startup table (0x6b4000-0x6b4768) and c0ntw's data (0x6b4770, 115 B)
DATA1 = None                                  # end of game data = start of the first library data module (computed below)
BSS0, BSS1 = None, 0x845f5c                   # game BSS: starts right after the last library _DATA contribution (computed below), ends at the first RTL BSS reference
OUTNAME = 'xrBStarsiege.exe'                  # the export directory stores the output name (retail: "xrBStarsiege.exe")

pe = delink.PE(ROOT + '/data/builds/Starsiege_1000_retail.exe')
sec = {s[0]: s for s in pe.secs}; dva = sec['.data'][1]
nolink = '--no-link' in sys.argv

# ---- library symbols ------------------------------------------------------------------------------------------------------
placed = L.place_modules(pe, [L.LIBDIR + '/C0W32.OBJ', L.LIBDIR + '/CW32MT.LIB'])
# a library module only counts as linked if its code sits in the library's own block: short segments also "match" by chance elsewhere
RTL_LO, RTL_HI = TEXT1, 0x6b301c
def code_range(lib): return (0x401000, TEXT0) if lib == 'C0W32.OBJ' else (RTL_LO, RTL_HI)
for p in placed:
    if p['cls'] == 'CODE': lo, hi = code_range(p['lib']); p['hits'] = [h for h in p['hits'] if lo <= h < hi]
linked = {(p['lib'], p['name']) for p in placed if p['cls'] == 'CODE' and p['hits']}
before = len(placed); placed = [p for p in placed if (p['lib'], p['name']) in linked]
print('library modules with code in the library block: %d; segments kept %d of %d' % (len(linked), len(placed), before))
L.resolve_ambiguous(pe, placed)
n_gap = L.resolve_by_gaps(placed, RTL_LO, RTL_HI); L.resolve_ambiguous(pe, placed)
cnt = L.reference_counts(pe, placed, (TEXT0, TEXT1))
n_ref = L.resolve_by_refs(placed, cnt); L.resolve_by_gaps(placed, RTL_LO, RTL_HI); L.resolve_ambiguous(pe, placed)
print('gap-filling made %d and reference counts %d more library segments unique; still ambiguous: %d' % (n_gap, n_ref, sum(1 for p in placed if p['cls'] == 'CODE' and len(p['hits']) > 1)))
syms, defs, conflicts = L.module_symbols(pe, placed)
weak = {n for n, a, b in conflicts} | {n for n, a in defs.items() if list(defs.values()).count(a) > 2}
def pick(names):
    good = [n for n in names if not n.startswith('___org_')]
    return (good or names)[0]
ext = {}                                                      # address -> symbol name to reference
for a, ns in syms.items(): ext[a] = pick(ns)
for n, a in defs.items():
    if n not in weak and a not in ext and not (TEXT0 <= a < TEXT1): ext[a] = n
# import thunks: ILINK32 generates `jmp [IAT]` for every internal import name referenced; name them via IMPORT32.LIB definitions
d = pe.d; p0 = pe.pe
def off(r):
    for nm, b, vs, rp, rs in pe.secs:
        if b - pe.base <= r < b - pe.base + max(vs, rs): return rp + r - (b - pe.base)
ia, _ = struct.unpack_from('<II', d, p0 + 24 + 96 + 8); o = off(ia); slots = {}
while struct.unpack_from('<I', d, o + 12)[0]:
    dll = d[off(struct.unpack_from('<I', d, o + 12)[0]):].split(b'\0')[0].decode(); ft = struct.unpack_from('<I', d, o + 16)[0]
    oft = struct.unpack_from('<I', d, o)[0] or ft; k = 0
    while struct.unpack_from('<I', d, off(oft) + 4 * k)[0]:
        v = struct.unpack_from('<I', d, off(oft) + 4 * k)[0]
        slots[pe.base + ft + 4 * k] = (dll.lower().rsplit('.', 1)[0], d[off(v) + 2:].split(b'\0')[0].decode()); k += 1
    o += 20
imp = L.impdef_map()
thunks = {}; no_def = []
a_ = 0x6b301c
while a_ < 0x6b376a:
    if pe.read(a_, 2) == b'\xff\x25':
        key = slots.get(pe.u32(a_ + 2)); names = imp.get(key, []) if key else []
        if names: ext[a_] = names[0]; thunks[a_] = names[0]
        else: no_def.append((hex(a_), key))
        a_ += 6
    else: a_ += 1
print('thunks: %d named from IMPORT32 definitions, %d without a definition %s' % (len(thunks), len(no_def), no_def[:4]))

# ---- communal symbols (vtables, type descriptors) that linked library modules declare and the game's objects defined first
bases = {(p['name'], p['seg']): p['hits'][0] for p in placed if len(p['hits']) == 1 and p['cls'] == 'CODE'}
comm, comm_missing = L.find_communals(pe, {n for lib, n in linked if lib == 'CW32MT.LIB'}, [(TEXT0, TEXT1), (DATA0, 0x71abfc)], refcount=cnt, bases=bases)
print('communals declared by linked library modules and found in game bytes: %d (%s); not found/ambiguous: %d %s' % (len(comm), list(comm)[:5], len(comm_missing), comm_missing[:5]))

# ---- game publics: symbols the libraries need from the game, and the exports ----------------------------------------------
publics = {}
for n, a in defs.items():
    if TEXT0 <= a < TEXT1: publics[n] = a                  # game data/BSS symbols are added below once the data boundary is known
for n, a in comm.items(): publics[n] = a
exp_names = []
ea, _ = struct.unpack_from('<II', d, p0 + 24 + 96); o = off(ea)
ch, ts, mj, mn, nmrva, base, nf, nn, af, an, ao = struct.unpack_from('<IIHHIIIIIII', d, o)
for i in range(nn):
    nr = struct.unpack_from('<I', d, off(an) + 4 * i)[0]; ordn = struct.unpack_from('<H', d, off(ao) + 2 * i)[0]; fr = struct.unpack_from('<I', d, off(af) + 4 * ordn)[0]
    nm = d[off(nr):].split(b'\0')[0].decode(); addr = pe.base + fr
    if TEXT0 <= addr < TEXT1: publics[nm] = addr; exp_names.append(nm)
print('game publics: %s' % {n: hex(a) for n, a in publics.items()})

# ---- library data boundary: lowest library `_DATA` placement that looks like RTL data ---------------------------------------
dhits = sorted((p['hits'][0], p['name'], p['size']) for p in placed if len(p['hits']) == 1 and p['cls'] in ('DATA',) and p['lib'] == 'CW32MT.LIB')
print('library data placements (lowest 6):', [(hex(a), n, s) for a, n, s in dhits[:6]])
if DATA1 is None:
    cand = [a for a, n, s in dhits if a >= 0x700000]
    DATA1 = (min(cand) if cand else 0x71abfc) & ~3
if BSS0 is None:
    BSS0 = (max(a + z for a, n, z in dhits) + 3) & ~3          # BSS follows the last initialised-data contribution (zero bytes pad .data to 0x71d400)
print('game data = [%#x, %#x)  (%d bytes), BSS = [%#x, %#x)' % (DATA0, DATA1, DATA1 - DATA0, BSS0, BSS1))
for n, a in defs.items():
    if DATA0 <= a < DATA1 or BSS0 <= a < BSS1: publics[n] = a
# externals into library data: add names of placed data publics
for a, ns in syms.items(): ext.setdefault(a, pick(ns))

# ---- startup table ----------------------------------------------------------------------------------------------------------
recs = []; a_ = dva
while True:
    t, p_ = pe.read(a_, 2); f = pe.u32(a_ + 2)
    if t not in (0, 1) or not (0x401000 <= f < 0x6b4000): break
    recs.append((t, p_, f)); a_ += 6
game_idx = [i for i, r in enumerate(recs) if TEXT0 <= r[2] < TEXT1]
runs = [];
for i in game_idx:
    if runs and i == runs[-1][-1] + 1: runs[-1].append(i)
    else: runs.append([i])
assert len(runs) == 2, 'expected an INIT run and an EXIT run of game entries, got %d' % len(runs)
init_recs = [recs[i] for i in runs[0]]
# the linker adds 2 to the priority of exit entries (an object's _EXIT_ record holds 32, the exe shows 34): give the object the pre-link value
exit_recs = [(t, p_ - 2, f) for (t, p_, f) in (recs[i] for i in runs[1])]
print('startup entries: INIT %d (priority %s), EXIT %d (object priority %s, exe shows +2)' % (len(init_recs), sorted({r[1] for r in init_recs}), len(exit_recs), sorted({r[1] for r in exit_recs})))

# ---- segments ---------------------------------------------------------------------------------------------------------------
fs = sorted((int(x['start'], 16), int(x['size'])) for x in csv.DictReader(open(ROOT + '/work/out1000/functions.csv')))
sweep = [(s_, min(s_ + z, TEXT1)) for s_, z in fs if TEXT0 <= s_ < TEXT1]
S = delink.Seg
# --cut N: split the giant object into two at the Nth game INIT record (trial of stage 4: code cut = that stub's function start, data/BSS cuts =
# lowest data/BSS address the stub touches). Any aligned cut must relink to the same bytes; a failure points at a mechanics problem.
cut = None
if '--cut' in sys.argv:
    n_cut = int(sys.argv[sys.argv.index('--cut') + 1]); fcut = init_recs[n_cut][2]
    import startup_refs
    dr, br = startup_refs.refs(pe, fcut)
    cut = (fcut & ~3, min(dr) & ~3 if dr else DATA0 + 4 * ((DATA1 - DATA0) // 8), min(br) & ~3 if br else BSS0 + 4 * ((BSS1 - BSS0) // 8))
    print('CUT at INIT[%d]: text %#x data %#x bss %#x' % ((n_cut,) + cut))
# --swap OBJ _TEXT=ADDR [_DATA=ADDR] (M4), repeatable, or --swaps FILE (lines "OBJ _TEXT=ADDR [_DATA=ADDR]"): the given compiled/assembled objects
# are placed at those addresses and delinked chunks fill the code, data and BSS between them (all in link order = address order). Per object:
# its externals are resolved from retail at its fixup sites (scripts/obj_externs.py) and game-code ones become publics of the delinked chunks;
# references into the object use its own publics; _DATA (if not given) and _BSS are placed where its own fixups point; communals it defines
# first (inline functions, vtables, type descriptors) are found after its code/data; its _INIT_/_EXIT_ records replace the delinked ones.
def prep_swap(sobj, pl):
    import obj_externs
    lens, opubs = obj_externs.layout(sobj)
    for sn, ln in lens.items():
        assert sn in pl or ln == 0 or sn.startswith('$$') or sn in ('_DATA', '_BSS', '_INIT_', '_EXIT_'), 'segment %s (%d B) of %s needs a placement' % (sn, ln, sobj)
    # _INIT_/_EXIT_ need nothing special: the delinked parts drop the records whose function is in the swapped range, the object brings its own
    spubs = {n: pl[sn] + o for n, (sn, o) in opubs.items() if sn in pl}
    # communals (Borland virtual segments: inline functions, template members, vtables) that this object is the first to define are placed by
    # the linker right after its _TEXT (code) or _DATA (vtables), dword-aligned; follow the chain found in retail, place them, resolve again
    comm = obj_externs.layout.communals; kept = []; outside = {}
    ends = {'_TEXT': pl['_TEXT'] + lens['_TEXT']}
    if lens.get('_DATA') and not pl.get('_DATA'):                       # _DATA base not given: where the object's own _DATA fixups point
        f0, _ = obj_externs.resolve(sobj, pl, pe)
        assert len(f0.get('_DATA', ())) == 1, ('cannot place _DATA from the fixups; give _DATA=', f0.get('_DATA'))
        pl['_DATA'] = min(f0['_DATA']); print('_DATA placed from its fixups at %#x' % pl['_DATA'])
    if pl.get('_DATA'): ends['_DATA'] = pl['_DATA'] + lens.get('_DATA', 0)   # a zero-length _DATA may be given: the vtables it keeps follow it
    # Shared-string _DATA (BORLAND_QUIRKS O3, WORK_PACKAGES D3): some 1999 objects had no copy of their own of a short string from a shared
    # header (".sae", ".dtb"), so a _DATA placed on another file's copy shifts the relink by its length. Two signs, checked here so that
    # the case costs seconds in --prep-only and not a relink: an address that is not dword-aligned, or at most 16 bytes that occur more
    # than once in retail's data while none of the object's own code fixups points into the given place.
    if lens.get('_DATA') and pl.get('_DATA'):
        if pl['_DATA'] & 3:
            sys.exit('SWAP FAILED %s: shared-string _DATA (BORLAND_QUIRKS O3): _DATA at %#x is not a multiple of 4' % (sobj, pl['_DATA']))
        if lens['_DATA'] <= 16:
            own = obj_externs.resolve(sobj, {'_TEXT': pl['_TEXT']}, pe)[0].get('_DATA', set())   # _DATA bases its code fixups imply
            if pl['_DATA'] not in own:
                import calibrate as cal_
                _, sg_, fx_, sn_ = cal_.parse_omf(sobj); di_ = next(i for i, n in sn_.items() if n == '_DATA')
                db_ = bytes(sg_[di_]); mk_ = fx_.get(di_, set())
                pat_ = b''.join(b'.' if i in mk_ else re.escape(db_[i:i + 1]) for i in range(len(db_)))
                dsec = next(x for x in pe.secs if x[0] == '.data')
                occ_ = len(re.findall(b'(?=' + pat_ + b')', pe.d[dsec[3]:dsec[3] + dsec[4]], re.S))
                if occ_ > 1:
                    sys.exit('SWAP FAILED %s: shared-string _DATA (BORLAND_QUIRKS O3): its %d B occur %d times in retail data and no fixup of its own code points into %#x'
                             % (sobj, lens['_DATA'], occ_, pl['_DATA']))
    while True:
        found, bad = obj_externs.resolve(sobj, pl, pe)
        at = {min(v): n for n, v in found.items() if n in comm and n not in pl}
        grew = False
        for a, n in sorted(at.items()):                                 # a communal of this object found AFTER its code/data was kept by it
            sg = '_TEXT' if TEXT0 <= a < TEXT1 else '_DATA' if DATA0 <= a < DATA1 else None   # (an earlier definer would have placed it before)
            # Outside-communal rule (2026-11-21, vehicle_m1a): a kept communal continues the chain, i.e. starts at most 3 bytes (dword
            # alignment) after the end of the object's code/data or of a communal kept before it (measured over the 469 swaps of
            # 2026-11-21: 1,694 kept communals, every gap 0..3 B). One whose retail copy (located by the object's own fixups) lies further
            # away was laid out by ANOTHER file of the 1999 link (vehicle_m1a's ESDestroyEvent vtable, descriptor and deleting destructor
            # at 0x47acb0.., 28 KB on, after vehicle_m1b and others): it does not extend this object's range; its references go to the
            # retail copy (a public of the delinked part, like any external) and its definition is dropped from the object (below), so
            # ILINK32 does not lay the object's copy out first. The gap may be filled by communals found by bytes in a later round.
            if sg in ends and pl[sg] + lens[sg] <= a <= ends[sg] + 3:
                kept.append(n); pl[n] = a; ends[sg] = max(ends[sg], a + comm[n]); grew = True; outside.pop(n, None)
            elif sg in ends and a > ends[sg] + 3: outside[n] = a
        if not grew:                                                    # communals this object keeps but never references itself (a later file
            cb_ = obj_externs.communal_bytes(sobj)                       # calls them): find by bytes, only where they continue or fill the chain
            order = {n: k for k, n in enumerate(cb_)}                    # the object's own order of its communals
            for sg in ends:
                lo_ = pl[sg] + lens[sg]; occ = sorted((pl[n], pl[n] + comm[n]) for n in kept if lo_ <= pl[n] < ends[sg] + 1)
                spots = [(lo_ + 3) & ~3] + [(e + 3) & ~3 for _, e in occ]
                free = lambda a, L: all(not (x < a + L and a < y) for x, y in occ)
                def reloc_ok(a, bb, mm):                                 # a data communal (vtable, descriptor table) has absolute fixups only, so retail
                    st = set(); run = 0                                  # must relocate exactly those dwords. Without this a vtable, which is zero
                    for i in sorted(mm):                                 # outside its fixups, "matches" any zero bytes after the file's data
                        run = run + 1 if (i - 1) in mm else 0            # (2026-11-18: @TS@RenderItem@3 on 20 zero bytes after terrainPlugin's data,
                        if run % 4 == 0: st.add(i)                       # while retail's copy is at 0x6b5524; the file then came out 20 B short)
                    return {r - a for r in pe.relocs_in(a, a + len(bb))} == st
                def consistent(n, a):                                    # a byte match must agree with what fixups establish: the communal's own
                    if KNOWN.get(n, a) != a: return False                # address (some swap references it), and the targets of ITS fixups read at
                    f2, _ = obj_externs.resolve(sobj, dict(pl, **{n: a}), pe)   # the candidate place (2026-11-18: @TS@RenderItem@3, zero outside its
                    for m_, v_ in f2.items():                            # fixups, "matched" the first 20 B of SimCollideable's 192 B vtable after
                        if len(v_) > 1 or (m_ in KNOWN and KNOWN[m_] not in v_) or (len(found.get(m_, ())) == 1 and v_ != found[m_]): return False
                        # KNOWN_AT rule (2026-12-05, 184th): refuse the place when a fixup target of the communal, read there, is an address the
                        # swaps' fixups know under ANOTHER name (hudMtrCtrl_p1's unreferenced VectorPtr<void*>::front/back, `call begin; ret`, had
                        # "matched" simGuiHud_p8's `call HudMtrCtrl::onRemove; ret` at 0x523cec and overlapped that part). A segment name (_BSS,
                        # _DATA, _TEXT: m_ in lens) is exempt: a segment's base IS the address of its first variable, which other swaps know by name
                        # (first form, same day: ecm_p2, aiManeuver_p49 and missionBrief_p2 lost correctly matched tails, 504 B of rows).
                        # Gate and limits: docs/HARNESS.md "KNOWN_AT rule".
                        if m_ not in lens and any(KNOWN_AT.get(x_) not in (None, m_) for x_ in v_):
                            print('KNOWNAT-REFUSE %s: %s at %#x: its target %s is %s' % (os.path.basename(sobj), n, a, m_, [KNOWN_AT.get(x_) for x_ in v_])); return False
                    return True                                          # esfObjectPersTags; the tail became an unreferenced block the linker dropped)
                hits = []
                for n, (bb, mm) in cb_.items():
                    if n in pl or n in found or not bb: continue                # referenced ones are located by their fixups
                    for a in spots:
                        if free(a, len(bb)) and all(i in mm or pe.read(a + i, 1)[0] == bb[i] for i in range(len(bb))) and a <= ends[sg] + 3 \
                           and (sg != '_DATA' or reloc_ok(a, bb, mm)) and consistent(n, a):
                            hits.append((a, n)); break
                if hits:
                    # several communals can have identical bytes (e.g. Vector<T>::~Vector for different T). The linker keeps the first
                    # definition, so a wrong pick is one some earlier object defines, and the bytes vanish from here (seen 2026-11-17:
                    # MissionSelect, ~Vector<const char*> vs ~Vector<SelectionSet::Undo::Entry>, -48 B). Take the candidate nearest in
                    # the object's communal order to a kept neighbour of its spot (retail lays a file's communals out in object order).
                    a0 = min(a for a, _ in hits)
                    nb = [order[k] for k in kept if k in order and (pl[k] + comm[k] in (a0, a0 - 1, a0 - 2, a0 - 3) or pl[k] >= a0)]
                    near = lambda n: min([abs(order[n] - o) for o in nb] or [0])
                    a, n = min((h for h in hits if h[0] == a0), key=lambda h: (near(h[1]), order[h[1]]))
                    kept.append(n); pl[n] = a; ends[sg] = max(ends[sg], a + len(cb_[n][0])); grew = True
                if grew: break
        if not grew: break
    if not (not bad and all(len(v) == 1 for v in found.values())):
        sys.exit('SWAP FAILED %s: externals resolve to no or several retail addresses (wrong object, or a symbol defined twice in retail): %s %s' % (sobj, bad, [n for n, v in found.items() if len(v) > 1]))
    blo = bhi = None
    if lens.get('_BSS'):                                                # BSS base: where the object's own references to _BSS point in retail
        if '_BSS' not in pl:
            assert len(found.get('_BSS', ())) == 1, ('cannot place _BSS from the fixups', found.get('_BSS'))
            pl['_BSS'] = min(found['_BSS'])
        blo = pl['_BSS']; bhi = blo + lens['_BSS']
    tlo = pl['_TEXT']; thi = ends['_TEXT']
    spubs.update({n: pl[n] for n in kept})                              # communal names: references into the object use them
    spubs.update({n: pl[sn] + o for n, (sn, o) in opubs.items() if sn in pl and n not in spubs})   # publics of segments placed above (_BSS): 2026-11-19, gOGLFn
    if kept: print('communals this object defines first (placed after its code/data): %s' % kept)
    if outside: print('communals this object defines whose retail copy lies outside its range (dropped from it; references go to retail): %s'
                      % ', '.join('%s %#x' % (n, a) for n, a in sorted(outside.items(), key=lambda x: x[1])))
    if pl.get('_DATA'):
        dlo = pl['_DATA']; dhi = ends['_DATA']; cd = dlo; cb = BSS0 + 4 * ((BSS1 - BSS0) // 8)
        import startup_refs
        for n_cut in (j for j, r in enumerate(init_recs) if r[2] >= thi):
            dr, br = startup_refs.refs(pe, init_recs[n_cut][2])
            if br: cb = min(br) & ~3; break
    else:
        dlo = dhi = None
        import startup_refs
        for n_cut in (j for j, r in enumerate(init_recs) if r[2] >= thi):    # first INIT record after the object that touches both data and BSS
            dr, br = startup_refs.refs(pe, init_recs[n_cut][2])
            if dr and br: break
        else: dr = br = None
        if not dr or not br:
            sys.exit('SWAP FAILED %s: no _DATA given and no startup record after %#x touches both data and BSS, so the data/BSS cut '
                     'cannot be placed; give _DATA (an address of data it owns, e.g. its vtable) in tools/swaps.txt or park it' % (sobj, thi))
        cd, cb = min(dr) & ~3, min(br) & ~3
    game = lambda a: TEXT0 <= a < TEXT1 or DATA0 <= a < DATA1 or BSS0 <= a < BSS1
    own = lambda a: tlo <= a < thi or (dlo is not None and dlo <= a < dhi) or (blo is not None and blo <= a < bhi)
    if blo is not None: cb = blo
    found = {n: v for n, v in found.items() if n not in pl}
    refd = set(found)                                                    # names its own fixups (code, data, kept communals) use
    newpub = {n: min(v) for n, v in found.items() if game(min(v)) and not own(min(v)) and n not in publics}
    swap = dict(kept=list(kept), defines=set(comm), obj=sobj, tlo=tlo, thi=thi, tnext=(thi + 3) & ~3, dlo=dlo, dhi=dhi, dnext=None if dhi is None else (dhi + 3) & ~3, cd=cd, cb=cb, pubs=spubs, newpub=newpub, outside=dict(outside), refd=refd, blo=blo, bnext=None if bhi is None else (bhi + 3) & ~3)
    print('SWAP %s: text [%#x, %#x) data %s; %d publics; externals %d, of them game symbols now public in the delinked parts: %s; data cut %#x, bss cut %#x' % (
        os.path.basename(sobj), tlo, thi, ('[%#x, %#x)' % (dlo, dhi) if dlo else 'none') + (' bss [%#x, %#x)' % (blo, bhi) if blo else ''), len(spubs), len(found), sorted(newpub), cd, cb))
    return swap

swap_args = []
for k, x in enumerate(sys.argv):
    if x == '--swap':
        pl = {}
        for y in sys.argv[k + 2:]:
            if '=' not in y or y.startswith('--'): break
            pl[y.split('=')[0]] = int(y.split('=')[1], 16)
        swap_args.append((sys.argv[k + 1], pl))
    if x == '--swaps':
        for l in open(sys.argv[k + 1]):
            f = l.split('#')[0].split()
            if f: swap_args.append((f[0], {y.split('=')[0]: int(y.split('=')[1], 16) for y in f[1:]}))
# PADEXT=hex on a swaps line (quirk L9, 168th): N extra EXTDEF entries in that object's rewritten copy (omf_communal.pad_externals); not a placement.
PAD_EXT = {os.path.basename(o): pl.pop('PADEXT') for o, pl in swap_args if 'PADEXT' in pl}
# DATAEND=hex on a swaps line (176th): the part's _DATA run ends mid-dword in a dword the next swapped part owns; see the MIDDW step.
DATA_END = {os.path.basename(o): pl.pop('DATAEND') for o, pl in swap_args if 'DATAEND' in pl}
# Quirk O3 (docs/BORLAND_QUIRKS.md; owner's decision 2026-11-18): retail has no _DATA for an object whose _DATA nothing references (an
# unused header literal such as ".sae"); bcc32 5.02 + ILINK32 keep it. Model of the 1999 toolchain: such a swapped object is linked from a
# copy without that segment (work/m4/o3/NAME.obj; the compiled object is not changed). Its swaps line gives no _DATA, or the address of
# its first vtable (a zero-length _DATA: the communals it keeps follow).
import omf_communal as _oc
import obj_externs
for k_, (o, pl) in enumerate(swap_args):
    r_ = _oc.strip_unreferenced_data(o)
    if r_:
        d_ = os.path.join(os.path.dirname(o), 'o3'); os.makedirs(d_, exist_ok=True); o2_ = os.path.join(d_, os.path.basename(o))
        open(o2_, 'wb').write(r_[0]); swap_args[k_] = (o2_, pl)
        print('O3: %s: unreferenced _DATA (%d B, %r) left out, as in retail' % (os.path.basename(o), len(r_[1]), r_[1]))
        continue
    # Quirk O3b (2026-11-23): a tail part's _DATA that OPENS with the unreferenced header literals (".dtb" ".dtf" ".sae"), followed by
    # its own literals, while retail's bytes at its _DATA address do not: those literals are the 1999 file's single copy, owned by its
    # first part. Linked from a copy without the run (work/m4/o3/NAME.obj); every later _DATA offset moves down by its length.
    if pl.get('_DATA'):
        r_ = _oc.strip_leading_literals(o, d[off(pl['_DATA'] - pe.base):off(pl['_DATA'] - pe.base) + 0x1000])
        if r_:
            d_ = os.path.join(os.path.dirname(o), 'o3'); os.makedirs(d_, exist_ok=True); o2_ = os.path.join(d_, os.path.basename(o))
            open(o2_, 'wb').write(r_[0]); swap_args[k_] = (o2_, pl)
            print('O3b: %s: header literals (%d B, %r) stripped (leading) or blanked (trailing), as in retail' % (os.path.basename(o), len(r_[1]), r_[1]))
    # Two-piece _DATA (docs/DELINK.md "Two-piece _DATA", 2026-11-24): the object's own code fixups into _DATA imply TWO bases, the swaps
    # line gives one of them (A), and the offsets read with the other (B) all lie below the first offset read with A: the object's
    # _DATA opens with a piece that retail keeps at B, apart from the rest (netCSDelegate_p2: 8 B at 0x713dd8, before part 1's
    # literals; its literals from 0x71407f + 8). The piece's bytes must equal retail's at B (outside its fixups) and retail must
    # relocate exactly its fixup dwords; it is then linked from retail (delinked) and the object refers to it through a new external
    # (omf_communal.split_data_head); _DATA becomes A + piece length (then the mid-dword device below may widen it).
    if pl.get('_DATA'):
        o_ = swap_args[k_][0]; a_ = pl['_DATA']; by_ = collections.defaultdict(set)
        fx_ = obj_externs.fixups(o_)
        for f_ in fx_:
            if f_[0] == '_TEXT' and not f_[2] and f_[3] == 'seg' and f_[4] == '_DATA':
                by_[struct.unpack_from('<I', pe.read(pl['_TEXT'] + f_[1], 4))[0] - f_[5]].add(f_[5])
        if len(by_) == 2 and a_ in by_:
            b_ = next(x for x in by_ if x != a_); P_ = min(by_[a_]); L_ = obj_externs.layout(o_)[0]['_DATA']
            if max(by_[b_]) < P_:      # the cut: the first offset after the piece's last reference from which the object's bytes up to
                im_ = _oc.segment_image(o_)          # its first reference to the rest equal retail's there (unreferenced header
                lo_ = max([max(by_[b_]) + 1] + [f_[1] + 4 for f_ in fx_ if f_[0] == '_DATA' and f_[1] < P_])   # literals go with the rest;
                ok_ = [p for p in range(lo_, P_ + 1) if im_[p:P_] == pe.read(a_ + p, P_ - p)]   # not inside a pointer of the piece;
                hd_ = {}                                                        # or the rest opens with header literals (O3b) that retail
                for p in range(lo_, P_ + 1):                                    # has not there: the 1999 file's one copy is elsewhere
                    h = 0
                    while True:
                        x = next((x for x in _oc.HEADER_LITERALS if im_[p + h:].startswith(x)), None)
                        if not x: break
                        h += len(x)
                    if h and p + h <= P_ and im_[p + h:P_] == pe.read(a_ + p + h, P_ - p - h): hd_[p] = h
                c_ = sorted(set(ok_) | set(hd_))
                P_ = min([p for p in c_ if not p & 3] or c_)                    # on a dword when one fits: the piece's last item is no shorter)
                H_ = 0 if P_ in ok_ else hd_[P_]
            if max(by_[b_]) < P_ and (b_ + P_ <= a_ or b_ >= a_ + L_):
                ext_ = '$dh$' + os.path.basename(o)[:-4]
                r_ = _oc.split_data_head(o_, P_, ext_)
                if not r_: sys.exit('SWAP FAILED %s: two-piece _DATA (%#x + %d B, rest at %#x) not cut: a public or an explicit displacement in it' % (o, b_, P_, a_))
                sites_ = {f_[1] for f_ in fx_ if f_[0] == '_DATA' and f_[1] < P_}
                mk_ = {s + i for s in sites_ for i in range(4)}; rb_ = pe.read(b_, P_)
                bad_ = [i for i in range(P_) if i not in mk_ and rb_[i] != r_[1][i]]
                rel_ = {x - b_ for x in pe.relocs_in(b_, b_ + P_)}
                if bad_ or rel_ != sites_:
                    sys.exit('SWAP FAILED %s: two-piece _DATA: its %d B piece differs from retail at %#x (bytes at %s; relocations %s, fixups %s)'
                             % (o, P_, b_, bad_[:8], sorted(rel_), sorted(sites_)))
                d_ = os.path.join(os.path.dirname(o), 'o3'); os.makedirs(d_, exist_ok=True); o2_ = os.path.join(d_, os.path.basename(o))
                open(o2_, 'wb').write(r_[0])
                if H_:                                                          # header literals that open the rest: as quirk O3b
                    r2_ = _oc.strip_leading_literals(o2_, pe.read(a_ + P_, 0x1000))
                    if not r2_ or r2_[1] != im_[P_:P_ + H_]: sys.exit('SWAP FAILED %s: two-piece _DATA: header literals %r after the piece not stripped' % (o, im_[P_:P_ + H_]))
                    open(o2_, 'wb').write(r2_[0])
                pl = dict(pl, _DATA=a_ + P_ + H_); swap_args[k_] = (o2_, pl)
                print('DATAHEAD: %s: _DATA piece [0, %d) linked from retail at %#x (external %s); %sthe rest at %#x' % (os.path.basename(o), P_, b_, ext_,
                      'header literals %r left out (O3b), ' % im_[P_:P_ + H_] if H_ else '', a_ + P_ + H_))
    # Mid-dword _DATA (docs/HARNESS.md, 2026-11-24): a partial file whose retail literal run starts mid-dword (swaps line _DATA=ADDR with
    # ADDR & 3) or ends mid-dword (the object's trailing zero padding lies on retail's next, delinked, literal). ILINK32 lays every
    # contribution out dword-aligned (a byte-aligned SEGDEF too, measured), so the part is linked from a copy whose _DATA is widened to
    # the enclosing dwords with retail's bytes of the neighbouring data (no relocation may lie in them); its _DATA address becomes
    # ADDR & ~3. Only when the object's own code fixups imply ADDR (else prep_swap reports quirk O3, a shared string, as before).
    if pl.get('_DATA'):
        o_ = swap_args[k_][0]; a_ = pl['_DATA']; B_ = a_ & ~3
        own_ = obj_externs.resolve(o_, {'_TEXT': pl['_TEXT']}, pe)[0].get('_DATA', set()) if a_ & 3 else {a_}
        if a_ in own_:
            e_ = DATA_END.get(os.path.basename(o))                              # 176th: the run ends in a dword the next part owns (omf_communal)
            r_ = _oc.borrow_data_edges(o_, d[off(B_ - pe.base):off(B_ - pe.base) + 0x10000], a_ - B_,
                                       lambda lo, hi: not pe.relocs_in(B_ + lo, B_ + hi), end=None if e_ is None else e_ - B_)
            if e_ is not None and not r_: sys.exit('SWAP FAILED %s: DATAEND=%#x refused (not a dword inside its own run, a reference in the dropped bytes, or they differ from retail)' % (o, e_))
            if r_:
                d_ = os.path.join(os.path.dirname(o), 'o3'); os.makedirs(d_, exist_ok=True); o2_ = os.path.join(d_, os.path.basename(o))
                open(o2_, 'wb').write(r_[0]); pl = dict(pl, _DATA=B_); swap_args[k_] = (o2_, pl)
                print('MIDDW: %s: _DATA run at %#x widened to %#x with retail bytes %r before and %r after' % (os.path.basename(o), a_, B_, r_[1], r_[2]))
# What the swaps' own fixups say about where symbols are in retail (authoritative: a fixup site was read), collected over ALL swaps
# before any is prepared. prep_swap uses it to refuse a communal located only by its bytes (the weak method) at another address.
KNOWN = {}
if len(swap_args) > 1:
    import obj_externs as _oe
    _all = collections.defaultdict(set)
    for o, pl in swap_args:
        try:
            for n, v in _oe.resolve(o, {k_: a_ for k_, a_ in pl.items() if a_}, pe)[0].items(): _all[n] |= v
        except Exception: pass
    KNOWN = {n: min(v) for n, v in _all.items() if len(v) == 1}
KNOWN_AT = {}                                                           # address -> the one name the swaps' fixups know there (several: none)
for n_, a_ in KNOWN.items(): KNOWN_AT[a_] = n_ if a_ not in KNOWN_AT else None
# A pinned communal's retail address is known too (165th: guiPersTags' copy of @$xt$8SimEvent, referenced by no swap's fixup, matched by bytes
# at 0x4c9d18, another descriptor's place, while retail's is 0x4079bc): the byte fill must not place a pinned name anywhere else.
if os.path.exists(ROOT + '/tools/communal_pins.txt'):
    for l in open(ROOT + '/tools/communal_pins.txt'):
        f_ = l.split('#')[0].split()
        if len(f_) == 2: KNOWN.setdefault(f_[0], int(f_[1], 16))
if '--prep-only' in sys.argv:                                        # check every swap's placement, report all failures, do not link
    bad_ = 0
    ok_ = []
    for o, pl in swap_args:
        try: ok_.append(prep_swap(o, dict(pl)))
        except SystemExit as e: print(e); bad_ += 1
        except Exception as e: print('SWAP FAILED %s: %r' % (o, e)); bad_ += 1
    ok_.sort(key=lambda w: w['tlo'])
    for k, w in enumerate(ok_):                                          # the linker lays a communal out with the FIRST object that
        for n in w['kept']:                                              # defines it: a communal retail has in a later swap's range
            if any(n in v['kept'] for v in ok_[:k]): continue             # (an earlier swap keeping it too is the owner)
            first = next((v for v in ok_[:k] if n in v['defines']), None)   # but an earlier swap also defines moves to the earlier one
            if first:
                print('SWAP INFO %s keeps communal %s, which %s (earlier in link order) defines too: dropped from %s (trap 18)'
                      % (os.path.basename(w['obj']), n, os.path.basename(first['obj']), os.path.basename(first['obj'])))
    for lo_, hi_, sname in (('tlo', 'tnext', 'text'), ('dlo', 'dnext', 'data'), ('blo', 'bnext', 'bss')):
        prev, pobj = 0, None
        for w in ok_:
            if w[lo_] is None: continue
            if w[lo_] < prev:
                print('SWAP FAILED %s: %s at %#x overlaps or precedes %s (%s ends %#x); one of the two placements is wrong'
                      % (os.path.basename(w['obj']), sname, w[lo_], os.path.basename(pobj), sname, prev)); bad_ += 1
            prev, pobj = max(prev, w[hi_]), w['obj']
    print('PREP: %d of %d swaps fail' % (bad_, len(swap_args))); sys.exit(1 if bad_ else 0)
swaps = sorted((prep_swap(o, dict(pl)) for o, pl in swap_args), key=lambda w: w['tlo'])
# Trap 18: ILINK32 lays a communal out with the FIRST object in link order that defines it. When a later swap keeps communal X (retail has
# it in that swap's range) and an earlier swap defines X too, drop X's definition from the earlier object (scripts/omf_communal.py) so its
# references resolve to the later copy, as in the 1999 link.
import omf_communal
drop_from = collections.defaultdict(set)
for k, w in enumerate(swaps):
    for n in w['kept']:
        if any(n in v['kept'] for v in swaps[:k]): continue             # an earlier swap keeps it too: that one is retail's owner (it is
        for v in swaps[:k]:                                              # laid out first anyway); the later claim is a false keep
            if n in v['defines']: drop_from[v['obj']].add(n)
if os.environ.get('DROP_ONLY'):                                         # debugging: drop only from this object ('none': nowhere)
    drop_from = {o: ns for o, ns in drop_from.items() if os.path.basename(o)[:-4] == os.environ['DROP_ONLY']}
for w in swaps:                                                         # outside-communal rule (prep_swap): the object's copy goes, retail's stays
    if w['outside']: drop_from[w['obj']] |= set(w['outside'])
for w in swaps: publics.update(w['newpub'])
# Communal pins (tools/communal_pins.txt: NAME ADDR): communals whose retail copy lies in a delinked part, exported there by name, so the
# linker uses that copy and discards the swapped objects' communal copies. Needed when a swapped object's communal references them only
# indirectly (a type descriptor naming its base class's), so no fixup reveals the address (2026-11-18, @$xt$11CMDCallback at 0x404374).
# Since 2026-11-20 a pinned name is also dropped from the swapped objects that define it (below), whichever comes first in link order.
if os.path.exists(ROOT + '/tools/communal_pins.txt'):
    for l in open(ROOT + '/tools/communal_pins.txt'):
        f_ = l.split('#')[0].split()
        if len(f_) == 2 and not any(w['tlo'] <= int(f_[1], 16) < w['thi'] for w in swaps):
            publics[f_[0]] = int(f_[1], 16)
            # Later-communal rule (2026-11-20, InputConfig): ILINK32 lays a communal out with the FIRST object that defines it, so a
            # swapped object's copy wins over a pinned copy in a delinked part that comes LATER in link order (retail 0x4233d0
            # Vector<const char*> vs inputConfig at 0x40c8c0). Drop the pinned name from every swapped object that defines it but does
            # not keep it in its own range: its references then resolve to the delinked copy, as in the 1999 link.
            for w in swaps:
                if f_[0] in w['defines'] and f_[0] not in w['kept']: drop_from[w['obj']].add(f_[0])
# Exported-communal rule (2026-11-23, simCameraOrbit_p7; generalises the later-communal rule to every name the delinked parts export):
# a swapped object's communal copy is laid out even when a delinked part exports the same name as a public (both appear in the map; the
# references take one of them). p7 (findObject<SimContainer>, 50 B) defines ~SimNetObject without keeping it; the delinked part after
# it exports ~SimNetObject at 0x407a2c, yet p7's copy was laid out at 0x4078e0 and moved all code after it by +52. Rule: drop from every
# swap each communal it is the first swap to define, neither keeps nor references itself, and whose name a delinked part LATER in link
# order exports (outside every swapped range; an earlier public already wins). Without "later" (79 drops on the 537-swap list) tank_p3e
# lost 104 B: its kept descriptor of TaggedClass<Tank> came out empty (cause not known; the drops of @$xt$ names are the suspects). A broad first try
# (every communal not kept and not referenced by its object that other swaps name: 3,607 drops) crashed ILINK32 (IMPORT.CPP 1565).
# SS_NO_LOOSE=1 turns the rule off.
if swaps and not os.environ.get('SS_NO_LOOSE'):
    loose_n = 0; inswap = lambda a: any(v['tlo'] <= a < v['thi'] or (v['dlo'] is not None and v['dlo'] <= a < v['dhi']) for v in swaps)
    earlier = set()                                                    # only where this swap is the first definer (others: an earlier copy wins)
    for w in swaps:
        loose = {n for n in set(w['defines']) - set(w['kept']) - set(w['outside']) - w['refd'] - earlier - drop_from.get(w['obj'], set())
                 if n in publics and publics[n] >= w['thi'] and not inswap(publics[n])}
        earlier |= set(w['defines']) - loose                             # a copy this rule dropped is no earlier copy (2026-11-24: p8
        if loose:                                                        # dropped ~SimNetObject, so p7 must too; else p7's is laid out, +52)
            drop_from[w['obj']] |= loose; loose_n += len(loose)
            print('exported-communal rule: %s defines %s; the delinked parts export them: dropped' % (os.path.basename(w['obj']), ', '.join('%s %#x' % (n, publics[n]) for n in sorted(loose)[:8]) + (' ... %d more' % (len(loose) - 8) if len(loose) > 8 else '')))
    print('exported-communal rule: %d communal definitions dropped' % loose_n)
for o, ns in drop_from.items():
    print('communals dropped from %s (a later swap keeps them, retail has them outside it, or loose): %s' % (os.path.basename(o), sorted(ns)[:12] + (['... %d more' % (len(ns) - 12)] if len(ns) > 12 else [])))
if swaps:
    # one boundary pair per swap and section: (lo, next) of its contribution, or a single point when it has none (the startup-record guess,
    # clamped between its neighbours so the chunks stay in order)
    for sname, lo_, nx_, guess, S0, S1 in (('data', 'dlo', 'dnext', 'cd', DATA0, DATA1), ('bss', 'blo', 'bnext', 'cb', BSS0, BSS1)):
        prev = S0
        for j, w in enumerate(swaps):
            if w[lo_] is None:
                later = [v[lo_] for v in swaps[j + 1:] if v[lo_] is not None] + [S1]
                w[lo_] = w[nx_] = min(max(w[guess], prev), later[0])
            assert w[lo_] >= prev, ('swaps out of link order in', sname, os.path.basename(w['obj']), hex(w[lo_]), hex(prev))
            prev = w[nx_]
    for j in range(1, len(swaps)): assert swaps[j]['tlo'] >= swaps[j - 1]['tnext'], 'overlapping swaps'
    cut = tuple(w['tlo'] for w in swaps)
def clip(lo, hi): return [(max(a, lo), min(b, hi)) for a, b in sweep if a < hi and b > lo]
warn = []; misses = []; keep_carry = []; W = os.path.join(ROOT, RRR); os.makedirs(W, exist_ok=True)
if cut is None:
    segments = [S('_TEXT', 'CODE', 0xA9, TEXT0, TEXT1 - TEXT0, sweep=sweep), S('_DATA', 'DATA', 0xA9, DATA0, DATA1 - DATA0),
                S('_BSS', 'BSS', 0xA9, BSS0, BSS1 - BSS0, bss=True),
                S('_INIT_', 'INITDATA', 0x49, 0, 0, records=init_recs), S('_EXIT_', 'EXITDATA', 0x49, 0, 0, records=exit_recs)]
    objs = [('game.obj', delink.delink_tu(pe, 'game.cpp', segments, ext, sorted(publics.items()), warn, exports=exp_names, misses=misses))]
elif not swaps:
    ct, cd, cb = cut
    # anchors every 0x2000 so that cross-object references are `symbol+addend` with a short addend; the object that contains an address defines it
    anchors = {}
    for lo, hi in [(TEXT0, TEXT1), (DATA0, DATA1), (BSS0, BSS1)]:
        for a in list(range(lo, hi, 0x2000)) + [c for c in cut if lo <= c < hi]: anchors['anc_%x' % a] = a
    ext2 = dict(ext)
    for n, a in anchors.items(): ext2.setdefault(a, n)
    parts = [('game_a.obj', (TEXT0, ct), (DATA0, cd), (BSS0, cb)), ('game_b.obj', (ct, TEXT1), (cd, DATA1), (cb, BSS1))]
else:
    holes = [h for w in swaps for h in ((w['tlo'], w['tnext']), (w['dlo'], w['dnext']), (w['blo'], w['bnext'])) if h[1] > h[0]]
    parts = []; t0, d0_, b0 = TEXT0, DATA0, BSS0
    for j, w in enumerate(swaps + [None]):
        t1, d1_, b1 = (w['tlo'], w['dlo'], w['blo']) if w else (TEXT1, DATA1, BSS1)
        parts.append(('g%02d.obj' % j, (t0, t1), (d0_, d1_), (b0, b1)))
        if w: parts.append(('SWAP', w)); t0, d0_, b0 = w['tnext'], w['dnext'], w['bnext']
    anchors = {}
    for lo, hi in [(TEXT0, TEXT1), (DATA0, DATA1), (BSS0, BSS1)]:
        for a in range(lo, hi, 0x2000): anchors['anc_%x' % a] = a
    anchors = {n: a for n, a in anchors.items() if not any(lo <= a < hi for lo, hi in holes)}
    for p_ in parts:
        if p_[0] != 'SWAP':
            for lo, hi in p_[1:]:
                if hi > lo: anchors['anc_%x' % lo] = lo
    ext2 = dict(ext)
    for w in swaps:
        for n, a in w['pubs'].items(): ext2[a] = n                      # references into a swapped object go to its own publics
    for n, a in anchors.items(): ext2.setdefault(a, n)
    # Keep references (quirk L3, trap 17; 2026-11-21): every listed object is in retail, so the 1999 link kept it (a dead block shared a
    # live file's object). Each delinked part with bytes references the objects after it up to the next such part (a swapped object by
    # its first own public, a delinked part by its anchor) through a byte-neutral self-relative fixup (delink.delink_tu keep=), so the
    # chain from g00 keeps every object and ILINK32 drops none. SS_NO_KEEPREFS=1 turns it off (to reproduce trap 17).
    keep_for = collections.defaultdict(list); host = None
    for p_ in parts:
        if p_[0] == 'SWAP':
            w = p_[1]; own_ = sorted((a, n) for n, a in w['pubs'].items() if n not in w['defines'])
            own_t = [x for x in own_ if w['tlo'] <= x[0] < w['thi']]
            tgt = (own_t or own_ or [None])[0]
            nhost = host
        else:
            rg_ = [lo for lo, hi in p_[1:] if hi > lo]
            tgt = ('anc_%x' % rg_[0], rg_[0]) if rg_ else None
            tgt = (tgt[1], tgt[0]) if tgt else None
            nhost = p_[0] if (p_[1][1] > p_[1][0] or p_[2][1] > p_[2][0]) else host
        if tgt and host and not os.environ.get('SS_NO_KEEPREFS'): keep_for[host].append((tgt[1], tgt[0]))
        host = nhost
    # The chain has no link INTO g00 (2026-11-26, netStats_p1 at 0x401218): when g00's code is only unreferenced functions (retail
    # 0x401108-0x401218, 272 B of inline helpers before the first swap), ILINK32 keeps g00 for its data but drops its _TEXT segment, and
    # all code after it moves -272 (the trap 17 check did not see it: g00's data anchor is in the map). The next delinked part with
    # bytes references g00's code anchor.
    g0 = parts[0] if parts and parts[0][0] != 'SWAP' else None
    if g0 and g0[1][1] > g0[1][0] and not os.environ.get('SS_NO_KEEPREFS') and not os.environ.get('SS_NO_G0REF'):   # SS_NO_G0REF=1 reproduces the drop (tests the guard below)
        nxt = next((p_[0] for p_ in parts[1:] if p_[0] != 'SWAP' and (p_[1][1] > p_[1][0] or p_[2][1] > p_[2][0])), None)
        if nxt: keep_for[nxt].append(('anc_%x' % g0[1][0], g0[1][0]))
    objs = []; keep_carry = []
    # Keep references a part has no room for (no 4 free bytes left: 2026-11-29, DatPlugin_p1 took g38's data down to 4 B and eight of its
    # nine references, two of them the only hold on helper sets s42/s44, were dropped as a hidden warning: code -268) go to the next
    # delinked part with bytes; a reference from a later kept part keeps the object as well. Printed, so a loss is never silent again.
    for p_ in parts:
        # short file names: ILINK32 misorders objects once the object FILE NAMES add up past some limit (2026-11-17: with 28 swaps named
        # swap_<name>.obj, swap_netEventManager.obj landed after the next chunk; renaming that one file fixed it). Keep names short.
        if p_[0] == 'SWAP':
            ob = open(p_[1]['obj'], 'rb').read()
            if p_[1]['obj'] in drop_from: ob = omf_communal.drop_communals(ob, drop_from[p_[1]['obj']])[0]
            if os.path.basename(p_[1]['obj']) in PAD_EXT: ob = omf_communal.pad_externals(ob, PAD_EXT[os.path.basename(p_[1]['obj'])])
            objs.append(('s%02d.obj' % sum(1 for f, _ in objs if f.startswith('s')), ob)); continue
        fname, (t0, t1), (d0_, d1_), (b0, b1) = p_
        inr = lambda a: t0 <= a < t1 or d0_ <= a < d1_ or b0 <= a < b1
        pubs = {n: a for n, a in publics.items() if inr(a)}; pubs.update({n: a for n, a in anchors.items() if inr(a)})
        ir = [r for r in init_recs if t0 <= r[2] < t1]; er = [r for r in exit_recs if t0 <= r[2] < t1]
        segs = [S('_TEXT', 'CODE', 0xA9, t0, t1 - t0, sweep=clip(t0, t1))] if t1 > t0 or not swaps else []
        if d1_ > d0_: segs.append(S('_DATA', 'DATA', 0xA9, d0_, d1_ - d0_))
        if b1 > b0: segs.append(S('_BSS', 'BSS', 0xA9, b0, b1 - b0, bss=True))
        if ir: segs.append(S('_INIT_', 'INITDATA', 0x49, 0, 0, records=ir))
        if er: segs.append(S('_EXIT_', 'EXITDATA', 0x49, 0, 0, records=er))
        ex = [n for n in exp_names if inr(publics[n])]
        e2 = {a: n for a, n in ext2.items()}
        # A carried reference never lands in the object it points into (2026-11-29, teamHost_p3: the reference to g52 = 0x419934-0x419970,
        # dead code between two swaps, was carried past the 52 B part before it and placed in g52 itself; a self-reference keeps nothing,
        # ILINK32 dropped g52 and the code after it moved -176). It waits for the next part with room after it.
        own_carry = [x for x in keep_carry if inr(x[1])]
        carry_in = [x for x in keep_carry if not inr(x[1])]
        kp = carry_in + list(keep_for.get(fname, ()))
        objs.append((fname, delink.delink_tu(pe, fname, segs, e2, sorted(pubs.items()), warn, exports=ex, misses=misses, keep=kp)))
        left = list(getattr(delink.delink_tu, 'keep_left', []))
        placed = [n for n, a in carry_in if (n, a) not in left]
        if placed: print('KEEP %s: holds %d keep reference(s) an earlier part had no room for: %s' % (fname, len(placed), placed[:4]))
        keep_carry = own_carry + left
        print('%s: text %#x-%#x data %#x-%#x bss %#x-%#x init %d exit %d' % (fname, t0, t1, d0_, d1_, b0, b1, len(ir), len(er)))
for fname, o in objs: open(W + '/' + fname, 'wb').write(o)
print('wrote %s: %s bytes' % ([f for f, o in objs], [len(o) for f, o in objs]))
if keep_carry: print('KEEP WARNING: %d keep reference(s) found no delinked part with room after them (objects may be dropped): %s' % (len(keep_carry), keep_carry[:4]))
print('warnings:', len(warn))
for w in warn[:6]: print('  warning:', w)
print('absolute references with no symbol: %d; by target region: %s' % (len(misses), dict(collections.Counter(
    ('RTL code' if 0x6a6684 <= v < 0x6b301c else 'thunks' if 0x6b301c <= v < 0x6b376a else 'startup' if v < TEXT0 else '.data(lib)' if DATA1 <= v < BSS0 else 'BSS(lib)' if v >= BSS1 else 'other') for _, v, _ in misses))))
for m in misses[:8]: print('  miss at %#x -> %#x (%s)' % m)
un = getattr(delink.delink_tu, 'unnamed_rel', {})
print('rel32 targets outside the game range with no symbol: %d distinct (%d sites); ones that are RTL-block function starts: %s' % (
    len(un), sum(un.values()), [hex(t) for t in sorted(un) if 0x6a6684 <= t < 0x6b376a and un[t] > 0][:10]))
if nolink: sys.exit(0)

# ---- relink and compare -----------------------------------------------------------------------------------------------------
for f in os.listdir(W):
    if not (f.startswith('game') or re.match(r'[gs]\d+\.obj$', f)) and os.path.isfile(W + '/' + f): os.remove(W + '/' + f)
import rsrc_to_res
rsrc_to_res.write_res(rsrc_to_res.read_resources(ROOT + '/data/builds/Starsiege_1000_retail.exe'), W + '/retail.res')   # the original .res is not available
rsp = '\r\n'.join(['-LC:\\BC5\\LIB -c -w-dup -V4.0 -s -m -v -Tpe -aa c0w32.obj+'] + [f + ('+' if k < len(objs) - 1 else '') for k, (f, o) in enumerate(objs)] + [OUTNAME, 'x.map', 'import32.lib cw32mt.lib', '', 'retail.res', ''])
open(W + '/x.rsp', 'w').write(rsp)
p = subprocess.run([ROOT + '/tools/ilink32', '@x.rsp'], cwd=W, capture_output=True, text=True)
out = [l for l in (p.stdout + p.stderr).replace('\r', '').splitlines() if l.strip() and 'Turbo Incremental' not in l and not l.startswith('wine:')]
unres = [l for l in out if 'Unresolved' in l]
print('ilink32: %d messages; %d unresolved externals' % (len(out), len(unres)))
for l in out[:25]: print('  ', l)
exe = W + '/' + OUTNAME
if not os.path.exists(exe): sys.exit('no relinked exe produced')
# ILINK32 silently leaves out a listed object that no linked object references (seen 2026-11-17: a delinked dead-code block,
# simWinConsolePlugin, cut off by the shellOpenPlugin swap). Every object we list must show at least one public in the map.
def _publics(path):
    import calibrate
    out = []
    for n in calibrate.parse_omf(path)[0]:                       # the map prints C++ names demangled: @A@B$qqrv -> A::B
        if n.startswith('@'):
            q = n[1:].split('$')[0].split('@'); sp = n.split('$')[1] if '$' in n else ''
            if q and q[-1] == '' and len(q) >= 2 and sp in ('bctr', 'bdtr'):   # @A@$bctr -> A::A(, @A@$bdtr -> A::~A(
                cls = q[-2]; out.append('::'.join(q[:-1]) + '::' + ('~' if sp == 'bdtr' else '') + cls + '(')
            elif q and q[-1] and not q[-1].isdigit() and not q[-1].startswith('%'):   # data publics (no $) print without '(' (165th: s568 guiPersTags)
                out.append('::'.join(q) + ('(' if '$' in n else ''))
        else: out.append(n)
    return out
_map = open(W + '/x.map', errors='replace').read()
dropped = []
for f, o in objs:
    pub = _publics(W + '/' + f)
    if pub and not any(x in _map for x in pub[:50]): dropped.append('%s (%s)' % (f, pub[0]))
# Segment form of trap 17 (2026-11-26): an object kept for one segment can lose another one that nothing references (g00 kept for its
# data, its 272 B _TEXT dropped, all code after it -272; the object check above passed because the data anchor was in the map). Every
# delinked part has an anchor public at the start of each of its ranges, so each segment's anchors are looked up on their own.
# Scored 2026-11-26: SS_NO_G0REF=1 on the 757-swap list names g00.obj _TEXT (anc_401108); the same list without it: no report (759 delinked parts).
import calibrate as _cal
_seen = set(re.findall(r'\banc_[0-9a-f]+\b', _map))
for f, o in objs:
    if not f.startswith('g'): continue
    by_seg = collections.defaultdict(list)
    for n, v in _cal.parse_omf(W + '/' + f)[0].items():
        if n.startswith('anc_'): by_seg[v[0]].append(n)
    for sg, names in sorted(by_seg.items()):
        if not any(n in _seen for n in names):
            a = int(names[0][4:], 16)
            dropped.append('%s %s (%s)' % (f, '_TEXT' if TEXT0 <= a < TEXT1 else '_DATA' if DATA0 <= a < DATA1 else '_BSS', names[0]))
if dropped:
    print('VERDICT: ILINK32 DROPPED %d listed object(s) or segment(s), nothing references them: %s. See HANDOFF_MATCHING.md §8 trap 17.' % (len(dropped), ', '.join(dropped)))
    sys.exit(1)
new = delink.PE(exe); ref = pe
print('relinked: %d bytes (retail %d); sections: %s' % (len(new.d), len(ref.d), [(s[0], hex(s[2])) for s in new.secs]))
junk = ref.uninitialised_fields()
for nm in ('.text', '.data', '.tls', '.rdata', '.idata', '.edata', '.rsrc'):
    if nm not in {s[0] for s in new.secs}: print('  %-7s missing in the relink' % nm); continue
    a = sec[nm]; b = new.section(nm); n = min(a[4], b[4])
    A = ref.d[a[3]:a[3] + n]; B = new.d[b[3]:b[3] + n]
    diff = [i for i in range(n) if A[i] != B[i] and (a[3] + i) not in junk]
    print('  %-7s retail %#x raw, relink %#x raw: %d differing bytes%s' % (nm, a[4], b[4], len(diff), '' if not diff else '  first at VA %#x' % (a[1] + diff[0])))

# ---- verdict: identical except documented uninitialised bytes and the order of .reloc entries -----------------------------------
mask = set(ref.uninitialised_fields())
rs = ref.section('.rsrc'); rd = ref.d
def u32_(o): return struct.unpack_from('<I', rd, o)[0]
def u16_(o): return struct.unpack_from('<H', rd, o)[0]
def walk(off, base):                                           # resource directory timestamps (4 bytes at +4 of every directory)
    mask.update(range(base + off + 4, base + off + 8))
    for i in range(u16_(base + off + 12) + u16_(base + off + 14)):
        e = u32_(base + off + 20 + 8 * i)
        if e & 0x80000000: walk(e & 0x7fffffff, base)
walk(0, rs[3])
t0 = sec['.text'][3] - sec['.text'][1]                         # file offset = VA + t0 inside .text
a_ = 0x6b301c
while a_ < 0x6b376a:                                           # thunk block: 2 spare bytes after each 6-byte thunk followed by padding, and the 2 bytes after the last
    if pe.read(a_, 2) == b'\xff\x25':
        n = 6 if pe.read(a_ + 6, 2) == b'\xff\x25' or a_ + 6 >= 0x6b376a else 8
        mask.update(range(a_ + t0 + 6, a_ + t0 + n)); a_ += n
    else: a_ += 1
mask.update((0x6b376a + t0, 0x6b376b + t0))                     # the last thunk's 2 spare bytes (both leak; 0x6b376b seen in cut 80 and the WinTools swap)
d0 = sec['.data'][3] - sec['.data'][1]; mask.update(range(0x6b4768 + d0, 0x6b4770 + d0))     # 8 bytes between the startup table and c0ntw's data
# 1999 linker leftovers in uninitialised (dup (?)) arrays of swapped asm modules: tables/linker_leftovers.csv (owner, 2026-11-19).
# Masked only where the relink has 0 there (a fresh link leaves zeros); any nonzero difference still counts.
import csv as _csv
_lo = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'tables', 'linker_leftovers.csv')
leftover = set()
if os.path.exists(_lo):
    for r_ in _csv.DictReader(open(_lo, newline='')):
        for va_ in range(int(r_['va_start'], 16), int(r_['va_end'], 16)):
            fo_ = ref.va2off(va_) if hasattr(ref, 'va2off') else va_ + d0
            if fo_ is not None and fo_ < len(new.d) and new.d[fo_] == 0: leftover.add(fo_)
diff = [i for i in range(min(len(ref.d), len(new.d))) if ref.d[i] != new.d[i] and i not in mask and i not in leftover] + list(range(min(len(ref.d), len(new.d)), max(len(ref.d), len(new.d))))
rl = sec['.reloc']; outside_reloc = [i for i in diff if not rl[3] <= i < rl[3] + rl[4]]
same_set = set(ref.relocs) == set(new.relocs)
print('VERDICT: file sizes %s; %d bytes differ outside the documented uninitialised set (mask %d bytes), %d of them outside .reloc; relocation entries: same set %s (%d), same order %s' % (
    'equal' if len(ref.d) == len(new.d) else 'DIFFER', len(diff), len(mask), len(outside_reloc), same_set, len(ref.relocs),
    sorted(ref.reloc_order, key=ref.reloc_order.get) == sorted(new.reloc_order, key=new.reloc_order.get)))
if outside_reloc: print('  differing offsets outside .reloc (first 10):', [hex(i) for i in outside_reloc[:10]])
if leftover: print('  linker leftovers masked (tables/linker_leftovers.csv, relink byte 0): %d bytes differ there' % sum(1 for i in leftover if ref.d[i] != new.d[i]))
if outside_reloc:                                              # differing ranges as VAs (merged when under 16 bytes apart), first 12
    rg_ = []
    for i in outside_reloc:
        if rg_ and i - rg_[-1][1] <= 16: rg_[-1][1] = i
        else: rg_.append([i, i])
    def _va(o):
        for nm_, b_, vs_, rp_, rs_ in ref.secs:
            if rp_ <= o < rp_ + rs_: return '%s %#x' % (nm_, b_ + o - rp_)
        return 'off %#x' % o
    print('  differing ranges (%d): %s' % (len(rg_), '; '.join('%s +%d' % (_va(a), b - a + 1) for a, b in rg_[:12])))
# .reloc agreement metric: how many of the .reloc bytes equal retail's (a correct cut should move this towards 100%)
rl_new = new.section('.reloc'); rl_ref = ref.section('.reloc'); nn = min(len(rl_new[0:0]) or rl_ref[4], rl_new[4])
eq = sum(1 for i in range(nn) if ref.d[rl_ref[3] + i] == new.d[rl_new[3] + i])
print('RELOC-AGREEMENT: %d / %d bytes equal (%.2f%%)' % (eq, nn, 100.0 * eq / nn))
