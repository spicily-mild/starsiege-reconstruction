#!/usr/bin/env python3
"""Preflight for ONE new tools/swaps.txt line before the list is edited (strict compare with registers, owner by address, data placement, unresolved externals) in 4 s instead of a failed check_state run; `--at ADDR` says which swapped file owns an address.

usage (repo root):
  python3 -I scripts/swap_preflight.py SRC TEXT_ADDR [DATA_ADDR] [KEY=HEX ...] [--obj OBJ]    the three fields of a swaps.txt line
  python3 -I scripts/swap_preflight.py --at 0xADDR[-0xEND]                                     who owns this address or range (END exclusive)
SRC is compiled (calibrate.compile_at, calibrate.BASE: as tools/check_state does) into work/preflight/<stem>/; it must sit in a folder
named `code` (recon/<library>/code/, or a test copy work/<x>/code/). --obj takes a compiled object instead (an .asm line: the object
of work/m4). Nothing is written to tools/swaps.txt, recon/ or work/m4. SS_SWAPS / SS_WORK as tools/check_state (another list, another
work folder with its prep.log and objects).
First line: `PREFLIGHT PASS` or `PREFLIGHT FAIL (n reasons)`; exit status 0 / 1. Then one block per check:
  1 strict   every public function of the object against the retail bytes at TEXT_ADDR + its offset: raw bytes, fixup bytes masked
             (what the relink compares; scripts/accept_run.py's rule). Each function that is not exact: funcdiff.py's similarity, and what
             funcdiff says the difference is: `registers only` (funcdiff -S identical: record it as `functional`, do not try the swap),
             `stack slots only` (-s identical), instructions, or XT-MISMATCH. The object's _DATA bytes are compared the same way.
  2 owner    every active line of the swaps list whose text, data or BSS range overlaps the object's (its own line left out). Ranges come
             from the last placement check (<SS_WORK>/prep.log, lines `SWAP name.obj: text [..) data [..)`), else tables/split_verified.csv,
             else the line's start address only (said in the output). Found by ADDRESS: a file's name does not say whose code it holds.
  3 place    the placement pass itself: `delink_retail.py --swap OBJ ... --prep-only` on the object alone (1.6 s), its `SWAP FAILED` lines
             (quirk O3 shared string / not dword-aligned, two-piece _DATA, externals that resolve to no or several addresses, no data/BSS
             cut) and its O3 / O3b / DATAHEAD / MIDDW notes. A `_DATA ... not a multiple of 4` failure of a line WITHOUT _DATA is run again
             with the address its fixups imply (the mid-dword device, docs/HARNESS.md), and the line that passes is printed.
  4 extern   every external of the object, by the retail address its fixup sites give (as the delinker resolves it): one that lands inside
             ANOTHER swapped file must be a public or communal of that file's object under the same name, else ILINK32 says `Unresolved
             external` (printed demangled, with the name(s) the owning object has at that address); one that lands in library code must be
             the name the last relink's map holds there (scripts/probes/lib_extern_check.py's rule). In delinked code a name is fine
             unless the last relink's map defines that NAME at another address (`BOUND ELSEWHERE`: the linker binds the name, not the
             place; a class without its own getClass / destructor / override declaration names its base's). Since 2026-12-02 the sites
             inside the communals the object KEEPS (vtables, thunk blocks `@Class@3$vsn`, inline functions; placed by the object's own
             fixups) are read too: a GUI class's virtuals are named only by its vtable.
Not checked (the relink remains the proof): the bytes of communals the object keeps (inline functions, vtables after its code); names
OTHER swapped files use for addresses inside this object (it must define them: seen only by the relink); link order and communal
ownership between swaps (traps 17-18: check_state's own placement check over the whole list); externals referenced only from communals
the object does not keep, or keeps without a fixup of its own that places them;
import thunks and library data; _INIT_/_EXIT_ records; anything that needs the other objects of work/m4 to be current.

tools/swaps_batch_wip.txt is not read (tools/check_state does not use it; SS_SWAPS=tools/swaps_batch_wip.txt checks against it instead).

Gate (2026-11-30, scripts/probes/swap_preflight_gate.py; known truth: the four failed check runs of the hudChat addLine swap of
2026-11-29, as test parts cut from the draft at recon commit f899042, and the swapped files of the passing relink).
SCORE, round 1 of 2: G1 addLine alone at 0x524ef8: FAIL, placement `_DATA at 0x6ded9e is not a multiple of 4` and strict `14 bytes
differ, first at 0x524f0a: REGISTERS ONLY` (94.8%); G2 three functions at 0x524c48 6ded90: FAIL, owner simGuiHudIntDamage_p1.cpp text
and data (and simGuiHudChat_p2, _p3 text); G3: FAIL, `unresolved external SimGui::teamIndex(unsigned char) __fastcall`, retail 0x4194c4
inside teamHost_p1; G4 --at 0x524c48: the simGuiHudIntDamage_p1 line; G5 every 40th active line (25 lines, each as if new): 25 of 25
PASS, 0 false FAIL (166 functions, 25,476 B of _TEXT, 202 externals: 138 inside other swapped files, 21 in library code; one .asm line).
One run: median 3.8 s, 1.6 s to 4.5 s (compile 2.5 s, placement 1.5 s); a failing run with the two placement retries 7.5 s.
Gate met. Each failure kind has ONE known case: a PASS is a hint that the swap can work, tools/check_state --full is the proof.
Step 4 widened 2026-12-02 (146th; kept communals, BOUND ELSEWHERE), round 1 of 2. Known truth: the failed check of hudComboBox.cpp (11 data
bytes: vtable slot 5 named SimpleText::getClass). G6: the two DECLARE_PERSISTENT lines taken out of guiCombo_p.h / hudComboBox_p.h: FAIL
`external bound elsewhere: SimGui::SimpleText::getClass() __fastcall, retail 0x4c5cc4`, the map's 0x5c2750 named; with them: PASS (99
externals through 6 kept communals; 12 left unchecked). G5 again: 25 of 25 PASS, 0 false FAIL (154 functions, 259 externals). The other
cause of that failed check (two virtuals inside a swapped twin under a stand-in name) showed as UNRESOLVED once, not as a gate case.

2026-12-06 (191st), the three lines of the 190th that passed here and failed the relink; gate scripts/probes/preflight_next_gate.py:
  F1 BOUND ELSEWHERE never fired for a plain cdecl function: demangle() printed the repeated argument `t1` as `arg1` and the map spells
     `f(const void*,const void*)` without spaces, so the name was never found in the map. Now `t<n>` prints the n-th argument and the lookup
     ignores spaces; the reason names both addresses and the owning file (compareNames at 0x4aedb4, fearPlugin_p1.cpp, against retail 0x530f68).
  F2 step 2c `tail dword` (trap 17): a relocation of the retail image outside this part's text and own data whose target lies in the dword
     rounding of the placed _DATA, beyond the object's own bytes, is the literal of the next delinked function; the block after it loses its
     last reference and ILINK32 drops it. FAIL, with the line `DATAEND=<dword>` that the placement pass accepts (tried here, +1.5 s on a FAIL only).
  F3 step 2b `order`: delink_retail.py --prep-only's test (parts sorted by text address; the data / BSS of a part may not start below the
     dword-rounded end of an earlier part's) against every other active line, with owners()' ranges.
  F4 owners(): a line newer than prep.log whose object is in the work folder is placed by ONE placement pass on copies of the objects
     (not START ADDRESS ONLY any more); a line without an object stays start-only (the note says so). SS_PF_OUT = another folder for the
     tool's own objects (default work/preflight).
Still leaves out: the publics of a line newer than the last relink's map (F1 uses the map only); the 2c reference scan sees relocations,
not data a delinked block reaches by a computed address; the own-data end of 2c is the last non-zero byte of the object's _DATA + 1 (a
trailing 0.0f reads as padding); 2b for a new line without an object uses its start address only; two NEW parts sharing one dword with
neither in prep.log nor with an object are not seen. Gate figures: the report / the last run of the gate script."""
import os, re, sys, time
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
M4R = os.environ.get('SS_WORK', 'work/m4').rstrip('/'); M4 = os.path.join(ROOT, M4R)
SWAPS = os.environ.get('SS_SWAPS') or 'tools/swaps.txt'
SWAPS = SWAPS if os.path.isabs(SWAPS) else os.path.join(ROOT, SWAPS)
OUT = os.path.join(ROOT, os.environ.get('SS_PF_OUT', 'work/preflight'))
PY = ROOT + '/.venv/bin/python'
SWAP_RE = re.compile(r'SWAP (\S+)\.obj: text \[(0x[0-9a-f]+), (0x[0-9a-f]+)\) data (?:none|\[(0x[0-9a-f]+), (0x[0-9a-f]+)\))(?: bss \[(0x[0-9a-f]+), (0x[0-9a-f]+)\))?;')
rel = lambda p: os.path.relpath(p, ROOT)
rng = lambda r: '[%#x, %#x)' % r


def swaps_lines():
    """Active lines of the swaps list -> [(line number, line, src, text address, {segment: address})]."""
    out = []
    for k, l in enumerate(open(SWAPS, errors='replace'), 1):
        f = l.split('#')[0].split()
        if len(f) < 2 or not re.fullmatch(r'[0-9a-fA-F]+', f[1]): continue
        pl = {}
        for x in f[2:]:
            if '=' in x: s, v = x.split('=', 1); pl[s] = int(v, 16)
            else: pl['_DATA'] = int(x, 16)
        out.append((k, ' '.join(l.split('#')[0].split()), f[0], int(f[1], 16), pl))
    return out


def prep_ranges(path):
    """{object stem: (tlo, thi, dlo, dhi, blo, bhi)} from a placement log (None where the object has no such range)."""
    return prep_ranges_text(open(path, errors='replace').read()) if os.path.exists(path) else {}


def prep_ranges_text(txt):
    r = {}
    for l in txt.splitlines():
        if not l.startswith('SWAP '): continue
        m = SWAP_RE.match(l)
        if m: r[m.group(1)] = tuple(int(x, 16) if x else None for x in m.groups()[1:])
    return r


def owners():
    """Every active line with its ranges -> ([dict(no, line, src, stem, text, data, bss, how)], notes). Ranges are (lo, hi) or None."""
    pr = prep_ranges(M4 + '/prep.log'); sv = {}; notes = []
    p = ROOT + '/tables/split_verified.csv'
    if os.path.exists(p):
        import csv
        for row in csv.DictReader(open(p)): sv[row['file']] = row
    h = lambda s: int(s, 16) if s else None
    out = []; fallback = []
    for no, line, src, t, pl in swaps_lines():
        stem = os.path.basename(src).rsplit('.', 1)[0]; g = pr.get(stem); w = sv.get(src)
        if g and g[0] == t:
            o = dict(text=(g[0], g[1]), data=(g[2], g[3]) if g[2] else None, bss=(g[4], g[5]) if g[4] else None, how='prep.log')
        elif w and h(w['text_start']) == t:
            o = dict(text=(t, h(w['text_end'])), data=(h(w['data_start']), h(w['data_end'])) if w['data_start'] else None, bss=None, how='split_verified.csv')
        else:
            d = pl.get('_DATA'); b = pl.get('_BSS')
            o = dict(text=(t, t + 1), data=(d, d + 1) if d else None, bss=(b, b + 1) if b else None, how='START ONLY'); fallback.append(stem)
        o.update(no=no, line=line, src=src, stem=stem); out.append(o)
    new_ = [o for o in out if o['how'] == 'START ONLY' and os.path.exists('%s/%s.obj' % (M4, o['stem']))]
    if new_:                                                            # 2026-12-06 (F4): lines newer than prep.log whose object is in the work folder: ONE placement pass
        import shutil, subprocess; d_ = os.path.join(OUT, '_newlines'); shutil.rmtree(d_, ignore_errors=True); os.makedirs(d_); cmd = [PY, ROOT + '/scripts/delink_retail.py']
        for o in new_:                                                  # on copies (the pass writes o3/ beside its objects; work/m4 stays as it is)
            shutil.copyfile('%s/%s.obj' % (M4, o['stem']), '%s/%s.obj' % (d_, o['stem']))
            ln = next(x for x in swaps_lines() if x[0] == o['no']); cmd += ['--swap', '%s/%s.obj' % (d_, o['stem']), '_TEXT=%x' % ln[3]] + ['%s=%x' % kv for kv in sorted(ln[4].items())]
        pp = subprocess.run(cmd + ['--prep-only'], capture_output=True, text=True, cwd=ROOT); got = prep_ranges_text(pp.stdout + pp.stderr)
        for o in new_:
            g = got.get(o['stem'])
            if g: o.update(text=(g[0], g[1]), data=(g[2], g[3]) if g[2] else None, bss=(g[4], g[5]) if g[4] else None, how='placement pass on %s/%s.obj (newer than prep.log)' % (M4R, o['stem']))
        notes.append('%d line(s) newer than prep.log placed from their work/m4 object by one placement pass (the object may be older than its source): %s' % (
            len([o for o in new_ if o['how'].startswith('placement')]), ', '.join(o['stem'] for o in new_ if o['how'].startswith('placement'))[:200]))
    fallback = [o['stem'] for o in out if o['how'] == 'START ONLY']
    g = pr.get('m_matf')                                                # the one object tools/check_state adds itself
    if g: out.append(dict(no=0, line='recon/ml/m_matf.asm 64d6b0 (built into tools/check_state)', src='recon/ml/m_matf.asm', stem='m_matf',
                          text=(g[0], g[1]), data=None, bss=None, how='prep.log'))
    if not pr: notes.append('no %s/prep.log: ranges from tables/split_verified.csv or start addresses only' % M4R)
    if fallback: notes.append('%d active line(s) newer than %s/prep.log and the verified table: START ADDRESS ONLY, extent unknown: %s' % (
        len(fallback), M4R, ', '.join(fallback[:6]) + (' ...' if len(fallback) > 6 else '')))
    return out, notes


def overlaps(own, lo, hi, kinds=('text', 'data', 'bss')):
    """[(owner, kind, range)] of the owners whose text/data/bss range meets [lo, hi)."""
    return [(o, k, o[k]) for o in own for k in kinds if o[k] and o[k][0] < hi and lo < o[k][1]]


def at(arg):
    m = re.fullmatch(r'(?:0x)?([0-9a-fA-F]+)(?:-(?:0x)?([0-9a-fA-F]+))?', arg)
    if not m: sys.exit('--at 0xADDR[-0xEND]')
    lo = int(m.group(1), 16); hi = int(m.group(2), 16) if m.group(2) else lo + 1
    own, notes = owners(); hits = overlaps(own, lo, hi)
    for o, k, r in hits:
        print('%s:%d  %s   %s %s  (%s)' % (rel(SWAPS), o['no'], o['line'], k, rng(r), o['how']))
    if not hits:
        tx = sorted((o['text'], o) for o in own)
        before = [o for r, o in tx if r[1] <= lo][-1:]; after = [o for r, o in tx if r[0] >= hi][:1]
        print('no active line of %s owns %s: delinked from retail (or data/BSS of a file whose range the log does not give)' % (rel(SWAPS), rng((lo, hi))))
        for lab, x in (('code before', before), ('code after ', after)):
            for o in x: print('  %s: %s text %s' % (lab, o['line'], rng(o['text'])))
    for n in notes: print('note: ' + n)
    return 0


BT = {'v': 'void', 'c': 'char', 's': 'short', 'i': 'int', 'l': 'long', 'f': 'float', 'd': 'double', 'g': 'long double', 'b': 'wchar_t', 'o': 'bool', 'e': '...'}
OPS = {'ctr': None, 'dtr': None, 'new': 'operator new', 'dele': 'operator delete', 'nwa': 'operator new[]', 'dla': 'operator delete[]', 'asg': 'operator='}
nospace = lambda n: n.replace(' ', '')      # the map prints `f(const void*,const void*)`, demangle() `f(const void *, const void *)`
def demangle(n):
    """Borland C++ 5 mangled name -> the form ILINK32 prints (display only: templates, function pointers and arrays stay mangled)."""
    seen = []
    def ty(s, k):
        c = s[k]
        if c == 'x': t, k = ty(s, k + 1); return 'const ' + t, k
        if c == 'w': t, k = ty(s, k + 1); return 'volatile ' + t, k
        if c == 'u': t, k = ty(s, k + 1); return 'unsigned ' + t, k
        if s[k:k + 2] == 'zc': return 'signed char', k + 2
        if c == 'p': t, k = ty(s, k + 1); return t + ' *', k
        if c == 'r': t, k = ty(s, k + 1); return t + ' &', k
        if c.isdigit():
            j = k
            while s[j].isdigit(): j += 1
            L = int(s[k:j]); return s[j:j + L].replace('@', '::'), j + L
        if c == 't':                                    # t<n>: the n-th argument of this signature again (2026-12-06: was printed as `argN`)
            n = int(s[k + 1]); return (seen[n - 1] if 0 < n <= len(seen) else 'arg%d' % n), k + 2
        return BT[c], k + 1
    try:
        if not n.startswith('@') or '%' in n: return n
        m = re.search(r'\$[xw]*q', n[2:]); head = n[1:2 + m.start()] if m else n[1:]
        sc = head.split('@'); nm = sc[-1]
        if nm.startswith('$b'):
            op = nm[2:]
            if op not in OPS: return n
            nm = OPS[op] or ('~' if op == 'dtr' else '') + sc[-2]
        name = '::'.join(sc[:-1] + [nm])
        if not m: return name
        a = n[2 + m.end():]; cc = ''
        if a[:2] == 'qr': cc, a = ' __fastcall', a[2:]
        elif a[:2] == 'qs': cc, a = ' __stdcall', a[2:]
        args = []; k = 0
        while k < len(a): t, k = ty(a, k); args.append(t); seen.append(t)
        return '%s(%s)%s' % (name, ', '.join(x for x in args if x != 'void' or len(args) > 1), cc)
    except Exception: return n


KEEP_SEGS = ('_TEXT', '_DATA', '_BSS')


def keep_drops(W):
    """The delinked segments ILINK32 leaves out (trap 17) among the objects a `delink_retail.py --no-link` run wrote into W ->
    (drops [(object, segment, its first public)], counts {reason: n}). Rule (2026-12-06, 192nd), read from the delinker's output, not
    fitted: a _TEXT/_DATA/_BSS segment of a delinked part (gNN.obj) is kept when a fixup of ANOTHER segment refers to it: by one of its
    publics (an external, the keep references of delink_retail.py:536-600 included, or a communal reference that the part's public of the
    same name answers: s1359's @ChanceNode@3 keeps g1359's _DATA), or by segment from another segment of the same object (22 segments of
    the passing list are kept only that way, and its relink has them). Measured: the passing list (work/m4/all.swaps, 1,364 lines): 0
    drops of 774 segments; the same list with hostDelegate_x1f's DATAEND taken out: exactly `g926.obj _DATA (anc_6e29e4)`, the drop the
    real relink reported. First order only: a reference from a segment that is itself dropped still counts."""
    import collections, obj_externs as oe, calibrate as c
    segpubs = {}; refs = collections.defaultdict(set); intra = collections.defaultdict(set); n = collections.Counter()
    for f in sorted(x for x in os.listdir(W) if re.fullmatch(r'[gs]\d+\.obj', x)):
        p = W + '/' + f
        if f[0] == 'g':
            pubs, segs, fix, names = c.parse_omf(p)
            for nm, (si, off) in pubs.items(): segpubs.setdefault((f, names[si]), set()).add(nm)
            for si, nm in names.items():
                if nm not in KEEP_SEGS: n['segments not judged (%s: startup records, kept with the startup table)' % nm] += 1
                elif (f, nm) not in segpubs: n['segments not judged (no public)'] += 1
        for sg, off, selfrel, kind, tn, add in oe.fixups(p):
            if kind == 'ext' or tn not in KEEP_SEGS + ('_INIT_', '_EXIT_'): refs[tn].add((f, sg))      # by name (a communal by its name too)
            elif sg != tn: intra[(f, tn)].add(sg)                                                    # by segment, from another segment of the object
    drops = []
    for (f, sg), ns in sorted(segpubs.items()):
        if sg not in KEEP_SEGS: continue
        n['segments judged'] += 1
        if any(src != (f, sg) for nm in ns for src in refs.get(nm, ())): continue
        if intra.get((f, sg)): n['kept only by a fixup from another segment of its own object'] += 1; continue
        drops.append((f, sg, sorted(nm for nm in ns if nm.startswith('anc_'))[0] if any(nm.startswith('anc_') for nm in ns) else sorted(ns)[0]))
    return drops, n


def keep_check(obj, T, pl, others, d):
    """delink_retail.py --no-link on the other active lines + this one (objects of the work folder, linked into d/objs: the delinker writes
    its o3/ copies beside them) -> ([(object, segment, anchor, (lo, hi) or None)] from keep_drops(), or None when the run failed; info).
    About 23 s (the delinker reads the whole image). Lines whose object is missing from the work folder are left out of the run and counted."""
    import shutil, subprocess
    shutil.rmtree(d, ignore_errors=True); os.makedirs(d + '/objs'); t = time.time(); L = []; miss = []
    for o in others:
        f = o['line'].split()
        kv = ['_DATA=0'] if o['no'] == 0 else [x if '=' in x else '_DATA=' + x for x in f[2:]]   # no 0: m_matf, tools/check_state's own line
        p = '%s/%s.obj' % (M4, o['stem'])
        if not os.path.exists(p): miss.append(o['stem']); continue
        os.symlink(p, '%s/objs/%s.obj' % (d, o['stem'])); L.append('%s/objs/%s.obj _TEXT=%s %s' % (d, o['stem'], f[1], ' '.join(kv)))
    stem = os.path.basename(obj)[:-4]; os.symlink(os.path.abspath(obj), '%s/objs/%s.obj' % (d, stem))
    L.append('%s/objs/%s.obj _TEXT=%x %s' % (d, stem, T, ' '.join('%s=%x' % kv for kv in sorted(pl.items()))))
    open(d + '/list.swaps', 'w').write('\n'.join(L) + '\n')
    env = dict(os.environ, SS_WORK=rel(d), SS_RELINK=rel(d) + '/relink')
    pp = subprocess.run([PY, '-I', ROOT + '/scripts/delink_retail.py', '--swaps', d + '/list.swaps', '--no-link'], capture_output=True, text=True, cwd=ROOT, env=env)
    txt = pp.stdout + pp.stderr; open(d + '/run.log', 'w').write(txt)
    mi = ('; %d line(s) left out, no object in %s: %s' % (len(miss), M4R, ', '.join(miss[:5]))) if miss else ''
    if pp.returncode or not re.search(r'^wrote ', txt, re.M):
        return None, 'delink_retail.py --no-link failed (exit %d; %s): %s%s' % (pp.returncode, rel(d + '/run.log'), ' | '.join(txt.strip().splitlines()[-2:])[:200], mi)
    rg = {m.group(1): tuple(int(x, 16) for x in m.groups()[1:]) for m in re.finditer(r'^(g\d+\.obj): text (0x\w+)-(0x\w+) data (0x\w+)-(0x\w+) bss (0x\w+)-(0x\w+)', txt, re.M)}
    drops, n = keep_drops(d + '/relink')
    k = {'_TEXT': 0, '_DATA': 2, '_BSS': 4}
    out = [(f, sg, an, rg[f][k[sg]:k[sg] + 2] if f in rg else None) for f, sg, an in drops]
    return out, 'delink_retail.py --no-link on %d lines + this one, %.0f s: %s%s' % (len(L) - 1, time.time() - t, ', '.join('%s %d' % kv for kv in sorted(n.items())), mi)


def main(argv):
    try: import capstone                # delink.py and funcdiff.py need capstone: run again under .venv (as funcdiff.py does)
    except ImportError:
        v = ROOT + '/.venv/bin/python'
        if not os.path.exists(v) or sys.prefix != sys.base_prefix: raise
        os.execv(v, [v] + (['-I'] if sys.flags.isolated else []) + [os.path.abspath(__file__)] + argv)
    import collections, shutil, struct, subprocess
    sys.path.insert(0, ROOT + '/scripts'); sys.path.insert(0, ROOT + '/scripts/probes')
    import calibrate as c, obj_externs as oe, delink
    t0 = time.time(); tm = collections.OrderedDict()
    objarg = None
    if '--obj' in argv: k = argv.index('--obj'); objarg = argv[k + 1]; del argv[k:k + 2]
    if len(argv) < 2 or not re.fullmatch(r'[0-9a-fA-F]+', argv[1]): sys.exit(__doc__.split('\nFirst line')[0])
    src = os.path.abspath(argv[0]); T = int(argv[1], 16); pl = {}
    for x in argv[2:]:
        if '=' in x: s, v = x.split('=', 1); pl[s] = int(v, 16)
        else: pl['_DATA'] = int(x, 16)
    stem = os.path.basename(src).rsplit('.', 1)[0]; out = os.path.join(OUT, stem); os.makedirs(out, exist_ok=True)
    shutil.rmtree(out + '/o3', ignore_errors=True)
    reasons = []; warns = []; sec = collections.defaultdict(list); cur = [0]          # output blocks, printed in the order 0 object, 1, 2, 3, 4
    def say(l): sec[cur[0]].append(l)
    def finish():
        tm['total'] = time.time() - t0
        print('PREFLIGHT %s   %s %x%s' % ('FAIL (%d reason%s)' % (len(reasons), 's' * (len(reasons) != 1)) if reasons else 'PASS' + (' (%d WARNING)' % len(warns) if warns else ''), rel(src), T,
                                         ''.join(' %s=%x' % kv for kv in sorted(pl.items()))))
        for r in reasons: print('  reason: ' + r)
        for r in warns: print('  WARNING (trap 17 not decided: the relink may drop a delinked segment): ' + r)
        for k in sorted(sec):
            for l in sec[k]: print(l)
        print('time: ' + ', '.join('%s %.1f s' % kv for kv in tm.items()))
        return 1 if reasons else 0
    # ---- the object ------------------------------------------------------------------------------------------------------
    obj = out + '/' + stem + '.obj'
    if objarg or src.lower().endswith('.asm'):
        o0 = os.path.abspath(objarg) if objarg else M4 + '/' + stem + '.obj'
        if not os.path.exists(o0): reasons.append('no object %s (an .asm line is not assembled here: run tools/check_state --m4 once, or pass --obj)' % rel(o0)); return finish()
        shutil.copyfile(o0, obj); say('0 object  %s (not compiled here)' % rel(o0))
    else:
        if not os.path.exists(src): sys.exit('no such file: ' + src)
        if os.path.basename(os.path.dirname(src)).lower() != 'code': sys.exit('SRC must sit in a folder named `code` (calibrate.compile_at: __FILE__ is `code\\<file>`)')
        if not c.compile_at(src, out, c.BASE):
            log = [l for l in open(obj[:-4] + '.log', errors='replace').read().splitlines() if l.startswith(('Error', 'Fatal'))]
            reasons.append('compile failed (%d errors; %s)' % (len(log), rel(obj[:-4] + '.log')))
            for l in log[:8]: say('    ' + l[:170])
            return finish()
    tm['compile'] = time.time() - t0; t1 = time.time()
    lens, opubs = oe.layout(obj); comm = dict(oe.layout.communals)
    own, notes = owners()
    srcrel = rel(src)
    self_ = [o for o in own if o['src'] == srcrel]
    for o in own:
        if o['stem'] == stem and o['src'] != srcrel:
            reasons.append('object name: %s (line %d) compiles to the same %s/%s.obj' % (o['src'], o['no'], M4R, stem))
    others = [o for o in own if o['src'] != srcrel]
    # ---- 1 strict compare ---------------------------------------------------------------------------------------------------
    cur[0] = 1
    pubs, segs, fix, segn = c.parse_omf(obj)
    ti = next(k for k, v in segn.items() if v == '_TEXT'); tb = bytes(segs[ti]); fx = fix.get(ti, set())
    funs = sorted((off, nm) for nm, (si, off) in pubs.items() if si == ti)
    if tb and (not funs or funs[0][0] > 0): funs.insert(0, (0, '(code before the first public)'))
    exe = c.load_exe(); exact = []; nfun = nbad = 0; lines1 = []
    for k, (off, nm) in enumerate(funs):
        end = funs[k + 1][0] if k + 1 < len(funs) else len(tb)
        if end <= off: continue
        ob = tb[off:end]; rb = c.retail_bytes(exe, T + off, len(ob)) or b''; nfun += 1
        cmp_ = [i for i in range(len(ob)) if off + i not in fx]
        bad = [i for i in cmp_ if i >= len(rb) or ob[i] != rb[i]]
        if not bad: exact.append((off, end)); continue
        nbad += 1; what = 'no public name: not classified'; sim = None
        if nm.startswith(('@', '_')):
            res = {}
            for fl in ('', '-s', '-S'):
                p = subprocess.run([PY, '-I', ROOT + '/scripts/funcdiff.py', obj, nm, '%x' % (T + off)] + ([fl] if fl else []), capture_output=True, text=True, cwd=ROOT)
                o_ = p.stdout; ms = re.search(r'similarity ([\d.]+)%', o_)
                res[fl] = ('identical after normalisation' in o_, float(ms.group(1)) if ms else None, 'XT-MISMATCH' in o_)
                if res[fl][0]: break
            sim = res[''][1]
            what = ('XT-MISMATCH (a wrong cast target, funcdiff.py)' if res[''][2] else
                    'identical after normalisation, raw bytes differ (a constant or address no fixup covers)' if res[''][0] else
                    'stack slots only (funcdiff -s identical)' if res.get('-s', (0,))[0] else
                    'REGISTERS ONLY (funcdiff -S identical): record it as `functional`, the swap cannot work' if res.get('-S', (0,))[0] else
                    'instructions differ (funcdiff -S %s%%)' % res['-S'][1])
        lines1.append('    %#x %-44s %4d B  strict %s  %d bytes differ, first at +%#x (%#x): %s' % (
            T + off, demangle(nm)[:44], len(ob), '%.1f%%' % sim if sim is not None else '?', len(bad), bad[0], T + off + bad[0], what))
    say('1 strict  %d of %d functions exact at %#x (%d B of _TEXT, fixup bytes masked)' % (nfun - nbad, nfun, T, len(tb)))
    sec[1].extend(lines1)
    if nbad: reasons.append('strict compare: %d of %d functions differ from retail%s' % (nbad, nfun, ' (registers only: functional)' if all('REGISTERS ONLY' in l for l in lines1) else ''))
    tm['strict'] = time.time() - t1; t1 = time.time()
    # ---- 3 placement (the delinker's own pass, on this object alone) --------------------------------------------------------
    cur[0] = 3
    def prep(pl_):
        cmd = [PY, ROOT + '/scripts/delink_retail.py', '--swap', obj, '_TEXT=%x' % T] + ['%s=%x' % kv for kv in sorted(pl_.items())] + ['--prep-only']
        o_ = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT); txt = (o_.stdout + o_.stderr).replace(obj, stem + '.obj').replace(out + '/o3/', '')
        ls = txt.splitlines()
        fails = [l for l in ls if l.startswith('SWAP FAILED')]
        m = next((SWAP_RE.match(l) for l in ls if SWAP_RE.match(l)), None)
        nt = [l for l in ls if l.startswith(('O3', 'DATAHEAD', 'MIDDW', '_DATA placed', 'communals this object'))]
        if not fails and not m: fails = ['delink_retail.py --prep-only ended without a SWAP line: ' + ' | '.join(ls[-2:])[:300]]
        return fails, tuple(int(x, 16) if x else None for x in m.groups()[1:]) if m else None, nt
    fails, g, nt = prep(pl)
    say('3 place   %s' % ('placement pass OK: text %s data %s%s' % (rng(g[0:2]), rng(g[2:4]) if g[2] else 'none', ' bss ' + rng(g[4:6]) if g[4] else '') if g and not fails
                          else 'placement pass FAILS (delink_retail.py --prep-only)'))
    for l in fails: say('    ' + l[:260]); reasons.append('placement: ' + re.sub(r'^SWAP FAILED \S+ ', '', l)[:150])
    for l in nt: say('    ' + l[:200])
    placed = next((int(m.group(1), 16) for l in nt for m in [re.match(r'_DATA placed from its fixups at (0x[0-9a-f]+)', l)] if m), None)
    alt = None
    if fails and placed and '_DATA' not in pl and any('not a multiple of 4' in l for l in fails):
        tries = [placed]
        while tries:
            d_ = tries.pop(0); f2, g2, nt2 = prep(dict(pl, _DATA=d_))
            line2 = '%s %x %x%s' % (srcrel, T, d_, ''.join(' %s=%x' % kv for kv in sorted(pl.items())))
            say('    again with _DATA=%x given (mid-dword device, docs/HARNESS.md): %s' % (d_, 'the placement pass accepts the line `%s`' % line2 if not f2 else 'fails too: ' + re.sub(r'^SWAP FAILED \S+ ', '', f2[0])[:170]))
            for l in nt2:
                if l.startswith(('MIDDW', 'O3', 'DATAHEAD')): say('      ' + l[:200])
            if not f2 and g2: g = alt = g2; say('    (the owner, data and external checks use that placement; the line as given still fails)')
            m_ = next((m for l in nt2 for m in [re.match(r'O3b: \S+ header literals \((\d+) B', l)] if m), None)
            if f2 and m_ and d_ == placed: tries.append(placed + int(m_.group(1)))   # the object opens with header literals retail has not there: its own start that many bytes on (O3b)
    if not g or (fails and g[2] is None):                              # no SWAP line: ranges from the object's own lengths
        d0 = pl.get('_DATA') or placed
        g = (T, T + lens.get('_TEXT', 0), d0, d0 + lens.get('_DATA', 0) if d0 else None, pl.get('_BSS'), pl['_BSS'] + lens.get('_BSS', 0) if pl.get('_BSS') else None)
    cand = dict(text=(g[0], g[1]), data=(g[2], g[3]) if g[2] else None, bss=(g[4], g[5]) if g[4] else None)
    tm['place'] = time.time() - t1; t1 = time.time()
    # the object's _DATA bytes at its place (the copy the placement pass links: O3 / O3b / DATAHEAD / MIDDW applied)
    o3 = out + '/o3/' + stem + '.obj'; lobj = o3 if os.path.exists(o3) else obj
    pe = delink.PE(ROOT + '/data/builds/Starsiege_1000_retail.exe')
    if cand['data'] and (not fails or alt):
        p2, s2, f2_, n2 = c.parse_omf(lobj); di = next((k for k, v in n2.items() if v == '_DATA'), None)
        db = bytes(s2[di]) if di is not None else b''
        if db:
            rb = pe.read(g[2], len(db)) or b''; mk = f2_.get(di, set())
            bad = [i for i in range(len(db)) if i not in mk and (i >= len(rb) or db[i] != rb[i])]
            say('  data    %d B of _DATA at %#x: %s' % (len(db), g[2], 'equal to retail (fixup bytes masked)' if not bad else
                                                        '%d bytes differ, first at +%#x (%#x): object %r, retail %r' % (len(bad), bad[0], g[2] + bad[0], db[bad[0]:bad[0] + 12], rb[bad[0]:bad[0] + 12])))
            if bad: reasons.append('data bytes: %d of %d B of _DATA differ from retail at %#x (first at %#x)' % (len(bad), len(db), g[2], g[2] + bad[0]))
        else: say('  data    no _DATA of its own is linked (quirk O3, or only the communals at the given address): nothing to compare')
    # ---- 2 owner by address ---------------------------------------------------------------------------------------------------
    cur[0] = 2; hits = []
    for k in ('text', 'data', 'bss'):
        if cand[k]: hits += [(k, o, k2, r) for o, k2, r in overlaps(others, cand[k][0], cand[k][1])]
    say('2 owner   %s' % ('no other active line of %s overlaps text %s%s%s' % (rel(SWAPS), rng(cand['text']), ' data ' + rng(cand['data']) if cand['data'] else '',
                                                                               ' bss ' + rng(cand['bss']) if cand['bss'] else '') if not hits else '%d overlap(s) with swapped files:' % len(hits)))
    for k, o, k2, r in hits:
        say('    its %s %s overlaps %s %s of line %d: %s  (%s)' % (k, rng(cand[k]), k2, rng(r), o['no'], o['line'], o['how']))
    for o in sorted({o['no']: o for _, o, _, _ in hits}.values(), key=lambda o: o['no']):
        reasons.append('owner: %s (line %d) already holds %s' % (o['src'], o['no'], ' and '.join(sorted({'%s %s' % (k2, rng(r)) for _, o2, k2, r in hits if o2 is o}))))
    for o in self_: say('    own line %d left out: %s' % (o['no'], o['line']))
    for n in notes: say('    note: ' + n)
    # 2b data order (2026-12-06, F3): delink_retail.py --prep-only sorts the placed parts by TEXT address and refuses one whose data (or BSS)
    # starts below the dword-rounded end of the data (BSS) of an earlier part. The same test against every other active line, with the
    # ranges of owners() (a line newer than the last relink: its start address only, so the test can miss it).
    rd = lambda h: (h + 3) & ~3
    for kd in ('data', 'bss'):
        if not cand[kd]: continue
        seq = sorted([(o['text'][0], o) for o in others if o[kd]] + [(cand['text'][0], None)], key=lambda x: x[0]); prev = 0; pown = None
        for _, o in seq:
            r = cand[kd] if o is None else o[kd]
            if r[0] < prev:
                pn = (pown['src'], pown['no'], rng(pown['text'])) if pown else ('this part', 0, rng(cand['text']))
                if o is None: msg = 'order: this part\'s %s %s starts below the %s end %#x of %s (line %d, text %s), which comes earlier in code' % ((kd, rng(r), kd, prev) + pn)
                else: msg = 'order: %s (line %d, text %s) has %s %s below the %s end %#x of %s (text %s), which comes earlier in code' % (
                    o['src'], o['no'], rng(o['text']), kd, rng(r), kd, prev, pn[0], pn[2])
                reasons.append(msg[:260]); say('    ' + msg[:300])
            if rd(r[1]) > prev: prev, pown = rd(r[1]), o
    # 2c keep (trap 17; 2026-12-06, 192nd: the delinker's OWN keep decision replaces the 191st's model of it). keep_check() runs
    # delink_retail.py --no-link on the swaps list with this line in it (the objects it writes carry its keep references, quirk L3,
    # delink_retail.py:536-600) and keep_drops() names every delinked segment that no fixup of another segment refers to: the segment
    # ILINK32 leaves out (trap 17; the delinker's VERDICT `ILINK32 DROPPED` after the link). A drop is a FAIL. When the dropped segment is
    # the delinked _DATA after this part, the DATAEND= that ends this part's data before the first retail reference on a byte the object
    # does not hold as retail has it (padding of its last dword) is proposed, and checked by the placement pass and a second keep run.
    if fails:
        say('  keep    not run: the placement pass fails (the delinker stops on this line)')
    else:
        kd, kinfo = keep_check(obj, T, pl, others, out + '/keep')
        if kd is None: say('  keep    NOT RUN: ' + kinfo); warns.append('2c keep check not run: ' + kinfo[:250])
        elif not kd: say('  keep    %s: no delinked segment loses its last reference' % kinfo)
        else:
            say('  keep    %s: %d segment(s) no fixup of another segment refers to' % (kinfo, len(kd)))
            for f_, sg_, an_, r_ in kd: say('    dropped: %s %s %s (%s)' % (f_, sg_, rng(r_) if r_ else '', an_))
            fix_ = 'no DATAEND proposal (the dropped segment is not the delinked _DATA after this part, or no retail reference lands on a borrowed byte)'
            if cand['data'] and any(sg_ == '_DATA' and r_ and r_[0] == cand['data'][1] for f_, sg_, an_, r_ in kd):
                _p, _s, _f, _n = c.parse_omf(obj); _i = next((k for k, v in _n.items() if v == '_DATA'), None); db0 = bytes(_s[_i]) if _i is not None else b''
                D0, D1 = cand['data']; A_ = pl.get('_DATA') or placed or D0
                # the object's own bytes: _DATA as compiled starts at the segment base sb_ that its fixups imply (oe.resolve, as the delinker reads it).
                # A retail reference from outside lands on a BORROWED byte when the object's byte there is not retail's (the compiler's zero padding
                # where retail holds the next literal) or lies below the run's start; a byte equal to retail's (zero in both: real zero data) is the part's own.
                sb_ = min(oe.resolve(obj, {'_TEXT': T}, pe)[0].get('_DATA', {A_}))
                reach = []; ct = cand['text']; import bisect; rl = pe.relocs
                for nm_, b_, vs_, rp_, rs_ in pe.secs:                      # every relocation site of the image: its stored value is the retail target
                    for site in rl[bisect.bisect_left(rl, b_):bisect.bisect_left(rl, b_ + min(vs_, rs_))]:
                        if D0 <= site < D1 or ct[0] <= site < ct[1]: continue
                        v_ = struct.unpack_from('<I', pe.d, rp_ + site - b_)[0]
                        if not D0 <= v_ < D1: continue
                        i_ = v_ - sb_
                        if v_ >= A_ and i_ < len(db0) and db0[i_] == pe.read(v_, 1)[0]: continue          # the part's own byte
                        if overlaps(others, v_, v_ + 1): continue                                      # a swapped neighbour owns it
                        reach.append((site, v_))
                e_ = (min(v for _, v in reach) & ~3) if reach else None
                if e_ and e_ > D0:
                    f3, g3_, _n = prep(dict(pl, DATAEND=e_))
                    kd2, ki2 = keep_check(obj, T, dict(pl, DATAEND=e_), others, out + '/keep2') if not f3 else (None, 'not run')
                    fix_ = 'give DATAEND=%x (first reference on a borrowed byte at %#x -> %#x; the placement pass %s; the keep check with it: %s)' % (
                        e_, reach[0][0], reach[0][1], 'accepts it' if not f3 else 'refuses it: ' + re.sub(r'^SWAP FAILED \S+ ', '', f3[0])[:120],
                        'nothing dropped' if kd2 == [] else ki2 if kd2 is None else 'still drops ' + ', '.join('%s %s' % x[:2] for x in kd2))
            reasons.append(('trap 17: ILINK32 would drop %s: no fixup of another segment refers to it (delink_retail.py --no-link on the list with this line); %s' % (
                ', '.join('%s %s (%s)' % x[:3] for x in kd), fix_))[:420])
    # ---- 4 externals ------------------------------------------------------------------------------------------------------------
    cur[0] = 4
    import lib_extern_check as lec
    mine = set(oe.layout(lobj)[1]) | set(oe.layout.communals) | set(opubs) | set(comm)
    place = {'_TEXT': g[0]}
    if g[2]: place['_DATA'] = g[2]
    if g[4]: place['_BSS'] = g[4]
    # Kept communals (2026-12-02, 146th): the vtables, thunk blocks and inline functions that the placement pass says this object defines
    # first are placed where the object's own fixups put them (a vtable by its constructor, a thunk block by its vtable), so the names
    # THEY use are checked too. A code communal whose bytes differ from retail there is left out (its sites would not line up).
    keptn = {n for l in nt for m_ in [re.match(r'communals this object defines first \(placed after its code/data\): \[(.*)\]', l)] if m_
             for n in re.findall(r"'([^']+)'", m_.group(1))}
    cb_ = oe.communal_bytes(lobj) if keptn else {}; grew = bool(keptn)
    while grew:
        grew = False; f_, _b = oe.resolve(lobj, place, pe)
        for n in sorted(keptn - set(place)):
            v_ = f_.get(n, ())
            if len(v_) != 1: continue
            a_ = min(v_); bb_, mm_ = cb_.get(n, (b'', set()))
            if 0x401000 <= a_ < 0x6a6684 and not all(i in mm_ or pe.read(a_ + i, 1)[0] == bb_[i] for i in range(len(bb_))): keptn.discard(n); continue
            place[n] = a_; grew = True
    nkept = len([n for n in place if n not in ('_TEXT', '_DATA', '_BSS')])
    sites = collections.defaultdict(list); skipped = 0; unplaced = set()
    for seg, off, selfrel, kind, name, add in oe.fixups(lobj):
        if kind != 'ext' or name in mine: continue
        if seg not in place: unplaced.add(name); continue
        site = place[seg] + off; raw = pe.read(site, 4)
        if not raw or len(raw) < 4: skipped += 1; continue
        val = struct.unpack('<I', raw)[0]; tgt = (site + 4 + val - add) & 0xffffffff if selfrel else (val - add) & 0xffffffff
        sure = seg != '_TEXT' or any(a <= off < b for a, b in exact)
        if not sure and not (0x401000 <= tgt < 0x845f5c and (not selfrel or pe.read(site - 1, 1)[0] in (0xe8, 0xe9) or pe.read(site - 2, 1)[0] == 0x0f)):
            skipped += 1; continue                                   # a site of a function that differs and does not line up with retail
        sites[name].append((tgt, sure))
    mp = ROOT + '/' + os.environ.get('SS_RELINK', M4R + '/relink' if M4R != 'work/m4' else 'work/retail_relink').rstrip('/') + '/x.map'
    if not os.path.exists(mp) and os.path.exists(ROOT + '/work/retail_relink/x.map'):      # verifier 2026-12-06: with another SS_WORK the map was not found
        mp = ROOT + '/work/retail_relink/x.map'; say('  note    no map under SS_WORK: the last full relink\'s map %s is used for the name checks' % rel(mp))   # and BOUND ELSEWHERE passed silently
    libat = lec.map_publics(mp) if os.path.exists(mp) else None
    if libat is None: say('  note    NO MAP (%s): BOUND ELSEWHERE and the library names are NOT checked' % rel(mp))
    nameat = collections.defaultdict(set)                             # name as the map prints it (demangled) -> address(es) in the last relink
    for a_, ns_ in (libat or {}).items():
        for n_ in ns_: nameat[nospace(n_)].add(a_)
    unres = []; several = []; nlib = nsw = 0; ocache = {}
    for name, ss in sorted(sites.items()):
        addrs = {a for a, s in ss if s} or {a for a, s in ss}; unsure = not any(s for a, s in ss)
        if len(addrs) > 1: several.append(name); continue
        a = min(addrs)
        if any(cand[k] and cand[k][0] <= a < cand[k][1] for k in cand): continue
        ow = overlaps(others, a, a + 1)
        if ow:
            nsw += 1; o, k2, r = ow[0]; op = M4 + '/' + o['stem'] + '.obj'
            if not os.path.exists(op): unres.append((name, a, 'inside %s, whose object %s is missing: not checked' % (o['src'], rel(op)), False)); continue
            if o['stem'] not in ocache:
                l_, p_ = oe.layout(op); ocache[o['stem']] = (l_, p_, set(oe.layout.communals))
                p3 = M4 + '/o3/' + o['stem'] + '.obj'
                if os.path.exists(p3): l3, q3 = oe.layout(p3); ocache[o['stem']][1].update({n: v for n, v in q3.items() if n not in p_}); ocache[o['stem']][2].update(oe.layout.communals)
            l_, p_, c_ = ocache[o['stem']]
            if name in p_ or name in c_: continue
            there = sorted(n for n, (sn, of) in p_.items() if (sn == '_TEXT' and o['text'][0] + of == a) or (sn == '_BSS' and o['bss'] and o['bss'][0] + of == a)
                           or (sn == '_DATA' and o['data'] and o['data'][0] + of == a))
            unres.append((name, a, 'inside the swapped %s (line %d, %s %s), whose object defines there: %s%s' % (
                o['src'], o['no'], k2, rng(r), ', '.join('`%s` = %s' % (n, demangle(n)) for n in there) or 'no public (a communal or a local of it)',
                '; address read in a function that is not exact' if unsure else ''), True))
        elif lec.region(a) and libat is not None:
            nlib += 1
            if name in libat.get(a, ()) or lec.base_of_extern(name) in {lec.base_of_public(n) for n in libat.get(a, ())}: continue
            unres.append((name, a, '%s, where the last relink holds %s (it would pull another library module, or none)' % (
                lec.region(a), ', '.join('`%s`' % n for n in sorted(libat.get(a, []))) or 'no public'), True))
        elif nospace(demangle(name)) in nameat and a not in nameat[nospace(demangle(name))] and not unsure:
            # Bound elsewhere (2026-12-02): retail holds a function of delinked code at this site, but the relink already defines this
            # NAME at another address, and the linker binds the name, not the place. hudComboBox: its vtable's slot 5 named
            # SimpleText::getClass (swapped, 0x5c2750) where retail holds HudComboBox's own getClass 0x4c5cc4 (no DECLARE_PERSISTENT).
            x_ = min(nameat[nospace(demangle(name))]); o2_ = overlaps(others, x_, x_ + 1)
            unres.append((name, a, 'BOUND ELSEWHERE: retail holds delinked code here, but the last relink defines this name at %#x%s; the class lacks the declaration '
                                   'that gives it its own function here (getClass of DECLARE_PERSISTENT, a destructor, an override), or the name is wrong; a 1999 file-local function '
                                   'declared under its own name needs a unique stand-in name such as NAME_%x' % (
                                   x_, ' (%s)' % o2_[0][0]['src'] if o2_ else '', a), True))
    bad4 = [u for u in unres if u[3]]
    say('4 extern  %d externals with a fixup site in the placed segments%s (%d inside other swapped files, %d in library code): %d not defined by the relink under that name%s' % (len(sites),
        ' and %d kept communals' % nkept if nkept else '', nsw, nlib, len(bad4),
        '' if not several else '; %d give several addresses (see 3, or a function that differs): %s' % (len(several), ', '.join(demangle(n) for n in several[:4]))))
    for name, a, why, isbad in unres:
        say('    %s `%s` = %s -> %#x %s' % ('UNRESOLVED' if isbad else 'note', name, demangle(name), a, why))
        if isbad: reasons.append('%s %s (`%s`, retail %#x)%s' % ('external bound elsewhere:' if why.startswith('BOUND ELSEWHERE') else 'unresolved external', demangle(name), name, a,
                                 ' but the relink binds the name to %s' % re.search(r'defines this name at (0x[0-9a-f]+)( \([^)]*\))?', why).group(0)[len('defines this name at '):] if why.startswith('BOUND ELSEWHERE') else ''))
    left = []
    if skipped: left.append('%d fixup sites in functions that differ (they do not line up with retail)' % skipped)
    if unplaced - set(sites): left.append('%d externals referenced only from communals it does not keep%s' % (len(unplaced - set(sites)), '' if nkept or not keptn else ' (none of its kept communals could be placed by a fixup)'))
    if libat is None: left.append('library names (no map %s)' % rel(mp))
    if left: say('    not checked: ' + '; '.join(left))
    tm['owner+extern'] = time.time() - t1
    return finish()


if __name__ == '__main__':
    a = sys.argv[1:]
    if not a or a[0] in ('-h', '--help'): sys.exit(__doc__)
    if a[0] == '--at': sys.exit(at(a[1]) if len(a) > 1 else '--at 0xADDR[-0xEND]')
    sys.exit(main(a))
