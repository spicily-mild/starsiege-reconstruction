"""One command for the back-port inner loop (HANDOFF_MATCHING.md §6): build a recon file, report it function by function, check
that its code and data occur whole in retail, and say what to add to tools/swaps.txt.

usage: .venv/bin/python scripts/port_file.py NAME [--init] [--all] [--disp|--disp-all]
  NAME        file name without .cpp (e.g. simTreeView), or a path under recon/
  --init      if recon/<library>/code/NAME.cpp does not exist, copy it from tribes/darkstar/<Library>/code/ first
  --all       list every function (default: only the ones not EXACT/CALLS, plus a tally)
  --disp      pass through to tu_report.py (offset table compiled vs retail)
  --apply     when the object is whole, write its line into tools/swaps.txt, or the list named by SS_SWAPS (replacing the file's parked line, else appending)
Output: compile errors (first 15) or the function table, the find_whole line, and the swaps.txt line when the object is whole.
When _TEXT is whole but _DATA occurs several times, the hit between the neighbouring swapped files' data whose pointers match
the file's own code is chosen (place_data); otherwise the candidates are listed.
When the code is whole and the data is not (data_help): an object whose _DATA nothing references (quirk O3) gets its own vtable as
the data address; otherwise the base(s) the code fixups imply and the first difference at each are printed.
An UNPLACED function (tu_report found no retail address) is looked up under the file's Tribes path in tables/match_status.csv (column `tu`);
the unplaced-by-others candidate address of similar size with the best compare is run through funcdiff.py and the row reads
`UNPLACED (99.8% at 0x5ceb04)` (2026-11-30; shown on GRAM.CPP with its row forced to UNPLACED: `UNPLACED (100.0% at 0x5ceb04)`). NAME may be
upper case (GRAM.CPP). Gate: tu_report.py rows of the 1300 swapped objects before/after: see docs/WORK_PACKAGES.md 4a.
Next step after that: tools/check_state --m4 while iterating, tools/check_state --full before a commit."""
import glob, os, re, shutil, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
M4R = os.environ.get('SS_WORK', 'work/m4').rstrip('/'); M4 = os.path.join(ROOT, M4R)   # per-agent work folder (HARNESS: parallel agents)
PY = ROOT + '/.venv/bin/python'
SWAPS = os.environ.get('SS_SWAPS') or 'tools/swaps.txt'                 # the swaps list in use (HARNESS: parallel agents); 2026-11-20: --apply and the
SWAPS = SWAPS if os.path.isabs(SWAPS) else os.path.join(ROOT, SWAPS)      # neighbour lookups used the real list even under SS_SWAPS (an agent's --apply wrote there)
args = [a for a in sys.argv[1:] if not a.startswith('--')]
if not args: sys.exit(__doc__)
name = os.path.basename(args[0]).rsplit('.', 1)[0] if args[0].lower().endswith('.cpp') else args[0]

def find(tree):
    """<lib>/code/NAME.cpp under tree, case-insensitive (Tribes uses Code/ and code/); skips Tools/ and Unused/ copies."""
    out = []
    for p in glob.glob(ROOT + '/' + tree + '/**/*.cpp', recursive=True) + glob.glob(ROOT + '/' + tree + '/**/*.CPP', recursive=True):   # PERSIST.CPP, GRAM.CPP (2026-11-24)
        parts = [x.lower() for x in os.path.relpath(p, ROOT + '/' + tree).split(os.sep)]
        if parts[-1][:-4] == name.lower() and len(parts) >= 3 and parts[-2] == 'code' and 'tools' not in parts and 'unused' not in parts \
           and parts[0] not in ('notes', 'twins'):     # recon/notes (saved variants, reports) and recon/twins are never the file (2026-11-21)
            out.append(p)
    return out

src = find('recon')
if not src and '--init' in sys.argv:
    t = find('tribes/darkstar')
    if len(t) != 1: sys.exit('tribes copy of %s: %s' % (name, t or 'not found'))
    lib = os.path.relpath(t[0], ROOT + '/tribes/darkstar').split(os.sep)[0].lower()
    lib = {'dgfx': 'gfx'}.get(lib, lib)                               # recon/ names Dgfx as gfx (g_pal, g_bitmap, ...)
    dst = '%s/recon/%s/code/%s' % (ROOT, lib, os.path.basename(t[0]))
    os.makedirs(os.path.dirname(dst), exist_ok=True); shutil.copy2(t[0], dst); src = [dst]
    print('copied', os.path.relpath(t[0], ROOT), '->', os.path.relpath(dst, ROOT))
if len(src) != 1: sys.exit('recon copy of %s: %s (use --init to copy it from tribes/)' % (name, src or 'not found'))
src = src[0]; rel = os.path.relpath(src, ROOT); name = os.path.basename(src)[:-4]

r = subprocess.run([PY, ROOT + '/scripts/recon_build.py', src], capture_output=True, text=True)
if r.returncode:
    log = M4 + '/%s.log' % name
    lines = open(log, errors='replace').read().splitlines() if os.path.exists(log) else []
    err = [l for l in lines if re.search(r'\b(Error|Fatal)\b', l)]
    print('COMPILE FAILED: %s (%d errors; log %s)' % (rel, len(err), os.path.relpath(log, ROOT)))
    print('\n'.join(l.strip()[:200] for l in err[:15])); sys.exit(1)

cmd = [PY, ROOT + '/scripts/tu_report.py', M4, '--file', name] + [a for a in sys.argv if a in ('--disp', '--disp-all')]
out = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT).stdout.splitlines()
rows = [l for l in out[1:] if re.search(r'\s(EXACT|CALLS|DIFF|UNPLACED)\s', l)]
rest = [l for l in out[1:] if l not in rows]

def unplaced_diff(rows):
    """UNPLACED rows (2026-11-30): tu_report found no retail address, so the file's Tribes path (match_status.csv column `tu`) lists the
    retail functions of the file; the candidate (not placed by another row, size within 25%) with the best calibrate.compare is run
    through funcdiff.py with that address and its similarity printed beside UNPLACED. -> {row text: ' (99.8% at 0x5ceb04)'}"""
    import csv; sys.path.insert(0, ROOT + '/scripts'); import calibrate as c
    un = [l for l in rows if re.search(r'\sUNPLACED\s', l)]
    if not un: return {}
    placed = {int(l.split()[1], 16) for l in rows if re.fullmatch(r'[0-9a-f]{5,6}', l.split()[1])}
    cand = [(int(r['addr'], 16), int(r['size'])) for r in csv.DictReader(open(ROOT + '/tables/match_status.csv'))
            if os.path.basename(r['tu']).lower() == name.lower() + '.cpp' and int(r['addr'], 16) not in placed]
    if not cand: return {}
    pubs, segs, fix, names = c.parse_omf(M4 + '/%s.obj' % name); exe = c.load_exe(); res = {}
    for l in un:
        pre = l.split()[0]; sym = [n for n in pubs if n.startswith(pre)]
        if len(sym) != 1: continue
        si, off = pubs[sym[0]]; lst = sorted(o for n, (s_, o) in pubs.items() if s_ == si)
        end = next((o for o in lst if o > off), len(segs[si])); raw = bytes(segs[si][off:end])
        mask = {x - off for x in fix[si] if off <= x < end}; cb = bytes(0 if i in mask else b for i, b in enumerate(raw))
        best = max(((c.compare(cb, mask, c.retail_bytes(exe, a, sz))[0], a, sz) for a, sz in cand if sz * 4 >= len(cb) * 3 and sz * 3 <= len(cb) * 4), default=None)
        if not best: continue
        o = subprocess.run([PY, ROOT + '/scripts/funcdiff.py', M4 + '/%s.obj' % name, sym[0], '%#x' % best[1], str(best[2])],
                           capture_output=True, text=True, cwd=ROOT).stdout
        m = re.search(r'similarity ([\d.]+)%', o)
        res[l] = ' (%s%% at %#x)' % (m.group(1) if m else '%.1f' % best[0], best[1])
    return res
_ud = unplaced_diff(rows)
rows = [l.replace('UNPLACED', 'UNPLACED' + _ud[l], 1) if l in _ud else l for l in rows]
bad = [l for l in rows if not re.search(r'\s(EXACT|CALLS)\s', l)]
print('%s: %d functions, %d EXACT/CALLS, %d to fix' % (rel, len(rows), len(rows) - len(bad), len(bad)))
if out and (bad or '--all' in sys.argv):
    print(out[0]); print('\n'.join(rows if '--all' in sys.argv else bad))
if any(l.strip() for l in rest): print('\n'.join(rest))

fw = subprocess.run([PY, ROOT + '/scripts/find_whole.py', M4, name], capture_output=True, text=True).stdout.strip()
print(fw)
m = re.match(r'WHOLE\s+\S+\s+_TEXT (\S+)\s+_DATA (\S+)', fw)

def place_data(text_addr):
    """_DATA occurs several times (e.g. a header string every file has): keep the hits between the neighbouring swapped files'
    data (data follows code order), then prefer the hit whose relocated dwords point where the file's own retail code points."""
    sys.path.insert(0, ROOT + '/scripts'); import calibrate as c
    pubs, segs, fix, names = c.parse_omf(M4 + '/%s.obj' % name)
    seg = {sn: si for si, sn in names.items()}
    dat, tx = bytes(segs[seg['_DATA']]), bytes(segs[seg['_TEXT']])
    exe = c.load_exe(); d, secs = exe; reg = {b: (sz, rp) for b, sz, rp in secs}
    blob = d[reg[0x6b4000][1]:reg[0x6b4000][1] + reg[0x6b4000][0]]
    fm = fix.get(seg['_DATA'], set())
    pat = b''.join(b'.' if i in fm else re.escape(dat[i:i + 1]) for i in range(len(dat)))
    hits = [0x6b4000 + x.start() for x in re.finditer(b'(?=' + pat + b')', blob, re.S)]
    lo, hi = 0, 1 << 32                                                 # neighbours in tools/swaps.txt, by _TEXT address
    for l in open(SWAPS):
        f = l.split("#")[0].split()                                    # a trailing "# comment" is not a data address
        if l.startswith('#') or len(f) < 3 or '=' in f[2] or f[0] == rel: continue
        t, da = int(f[1], 16), int(f[2], 16)
        if t < text_addr: lo = max(lo, da)
        elif t > text_addr: hi = min(hi, da)
    win = [h for h in hits if lo < h < hi]
    def starts(fs):                                                     # dword starts: each run of fixup bytes, in steps of 4
        out, o = [], None
        for x in sorted(fs):
            if o is None or x >= o + 4:
                if all(x + k in fs for k in range(4)): out.append(x); o = x
        return out
    rt = c.retail_bytes(exe, text_addr, len(tx))
    targets = {int.from_bytes(rt[o:o + 4], 'little') for o in starts(fix.get(seg['_TEXT'], set())) if o + 4 <= len(rt)}
    ptr = {h: sum(int.from_bytes(c.retail_bytes(exe, h + o, 4), 'little') in targets for o in starts(fm)) for h in win}
    inside = {h: sum(h <= t < h + len(dat) for t in targets) for h in win}        # the file's code points into its own data
    score = {h: ptr[h] + inside[h] for h in win}
    best = [h for h in win if score[h] == max(score.values())] if win else []
    print('_DATA: %d hits, %d between the neighbours\' data (%x..%x)%s' % (len(hits), len(win), lo, hi if hi < 1 << 32 else 0,
          ''.join('\n  %x  %d of %d data pointers also used by the code; %d code references into it' % (h, ptr[h], len(starts(fm)),
          inside[h]) for h in win)))
    if len(win) == 1: return win[0]                                     # the only hit between the neighbours
    return best[0] if len(best) == 1 and score[best[0]] > 0 else None

seg_text, seg_data = (m.group(1), m.group(2)) if m else (None, None)
mx = re.search(r'_TEXT x(\d+)\s+_DATA (\S+)', fw)
if not m and mx and not bad and rows and mx.group(2) == '-':          # e.g. a partial file whose bytes occur twice in retail (two event
    fa = rows[0].split()[1]                                           # classes with the same code): the address of its first function
    if re.fullmatch(r'[0-9a-f]{6}', fa):
        seg_text, seg_data = fa, '-'
        print('_TEXT occurs %s times in retail: address %s is where the first function was placed (check it is the run you mean)' % (mx.group(1), fa))
def place_o3():
    """-> not None when nothing references the object's _DATA (quirk O3; data_help below handles it)."""
    sys.path.insert(0, ROOT + '/scripts'); import omf_communal
    return omf_communal.strip_unreferenced_data(M4 + '/%s.obj' % name)
mt = re.match(r'\s*\S+\s+_TEXT ([0-9a-f]+)\s+_DATA x\d+', fw)
if not m and mt and not bad and place_o3() is None:                     # code whole, data ambiguous: place it by neighbours/pointers
    da = place_data(int(mt.group(1), 16))
    if da: seg_text, seg_data = mt.group(1), '%x' % da; print('_DATA placed at %s' % seg_data)
    else: print('_DATA not placed: no unique hit with matching pointers; choose by hand')
def data_help(text_addr):
    """Code whole, _DATA not found whole. Either nothing references the object's _DATA (quirk O3: retail has none, the relink leaves it
    out; the swaps line names the file's own vtable), or the 1999 file's data differs: print the base(s) its code fixups imply and
    the first difference at each, with the global that sits there. -> data address for the swaps line, '' for none, None if unknown."""
    sys.path.insert(0, ROOT + '/scripts'); import obj_externs as oe, omf_communal as oc, obj_data, delink
    obj = M4 + '/%s.obj' % name; pe = delink.PE(ROOT + '/data/builds/Starsiege_1000_retail.exe')
    lo, hi = 0x6b4000, 1 << 32                                           # neighbours in tools/swaps.txt, by _TEXT address
    for l in open(SWAPS):
        f = l.split('#')[0].split()
        if len(f) < 3 or '=' in f[2] or f[0] == rel: continue
        t, da = int(f[1], 16), int(f[2], 16)
        if t < text_addr: lo = max(lo, da)
        elif t > text_addr: hi = min(hi, da)
    r = oc.strip_unreferenced_data(obj)
    if r:
        tmp = M4 + '/o3'; os.makedirs(tmp, exist_ok=True); o2 = tmp + '/%s.obj' % name; open(o2, 'wb').write(r[0])
        oe.layout(o2); comm = dict(oe.layout.communals)
        found, _ = oe.resolve(o2, {'_TEXT': text_addr}, pe)
        own = sorted((min(v), n) for n, v in found.items() if n in comm and v and lo <= min(v) < hi)
        print('_DATA: %d B %r that nothing references: retail has none (quirk O3), the relink leaves it out' % (len(r[1]), r[1][:24]))
        if own: print('  data address = its own first data communal between the neighbours\' data: %s at %x' % (own[0][1], own[0][0])); return '%x' % own[0][0]
        print('  no data communal of its own between the neighbours\' data (%x..%x): no data address; if the placement pass asks for one, give the next file\'s' % (lo, hi if hi < 1 << 32 else 0)); return ''
    L, b = obj_data.segment_bytes(obj); _, pubs = oe.layout(obj)
    dp = sorted((off, n) for n, (sn, off) in pubs.items() if sn == '_DATA')
    fixed = {f[1] + k for f in oe.fixups(obj) if f[0] == '_DATA' for k in range(4)}
    bases = sorted(oe.resolve(obj, {'_TEXT': text_addr}, pe)[0].get('_DATA', ()))
    print('_DATA (%d B) does not occur whole; bases its code fixups imply: %s%s' % (L, ', '.join('%x' % x for x in bases) or 'none',
          '  (several bases: a global the 1999 file has more or fewer between them)' if len(bases) > 1 else ''))
    for base in bases[:3]:
        rt = pe.read(base, L); diff = [i for i in range(L) if i not in fixed and rt[i] != b[i]]
        if not diff: print('  %x: equal outside fixups (the difference is a pointer target)' % base); continue
        i = diff[0]; at = [n for off, n in dp if off <= i]
        print('  %x: %d bytes differ, first at +%d (%#x)%s\n     ours   %s\n     retail %s' % (base, len(diff), i, base + i,
              ', at or after public %s' % at[-1] if at else '', b[i:i + 24].hex(' '), rt[i:i + 24].hex(' ')))
    return None

mn = re.search(r'_TEXT ([0-9a-f]+)\s+_DATA (\S+)', fw)
if mn and not bad:
    sys.path.insert(0, ROOT + '/scripts'); import omf_communal as _oc
    o3 = _oc.strip_unreferenced_data(M4 + '/%s.obj' % name) is not None    # O3 overrides any byte hit of its unused literal
    if o3 or not seg_data:
        dh = data_help(int(mn.group(1), 16))
        if dh is not None: seg_text, seg_data = mn.group(1), dh or '-'
listed = any(l.split()[:1] == [rel] for l in open(SWAPS) if not l.startswith('#'))
if listed: print('already in %s' % os.path.relpath(SWAPS, ROOT))
elif seg_text and (not bad or m):
    if bad: print('note: the object is WHOLE in retail although %d verdict(s) are not exact (the report misplaces tiny unpadded functions): the full check decides' % len(bad))
    line = ('%s %s %s' % (rel, seg_text, '' if seg_data == '-' else seg_data)).rstrip()
    if '--apply' in sys.argv:                                           # write it: the file's parked line is replaced in place (its position
        sw = SWAPS; L = open(sw).read().split('\n')   # in the list is kept), else the line is appended
        hit = [i for i, l in enumerate(L) if l.startswith('#') and re.search(r'(^|\s)%s(\s|$)' % re.escape(rel), l)]
        if hit: old_ = L[hit[0]]; L[hit[0]] = line
        else:
            old_ = None
            while L and not L[-1]: L.pop()
            L.append(line)
        open(sw, 'w').write('\n'.join(L) + ('' if hit else '\n'))
        print('%s: %s  %s' % (os.path.relpath(SWAPS, ROOT), 'replaced its parked line:' if hit else 'appended:', line))
        if old_: print('  was: ' + old_[:200])
        print('next: tools/check_state --m4 (then --full before a commit); the list is NOT committed until --full passes')
    else: print('add to %s:  %s   (or run again with --apply)' % (os.path.relpath(SWAPS, ROOT), line))
