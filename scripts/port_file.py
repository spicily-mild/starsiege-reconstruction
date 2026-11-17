"""One command for the back-port inner loop (HANDOFF_MATCHING.md §6): build a recon file, report it function by function, check
that its code and data occur whole in retail, and say what to add to tools/swaps.txt.

usage: .venv/bin/python scripts/port_file.py NAME [--init] [--all] [--disp|--disp-all]
  NAME        file name without .cpp (e.g. simTreeView), or a path under recon/
  --init      if recon/<library>/code/NAME.cpp does not exist, copy it from tribes/darkstar/<Library>/code/ first
  --all       list every function (default: only the ones not EXACT/CALLS, plus a tally)
  --disp      pass through to tu_report.py (offset table compiled vs retail)
Output: compile errors (first 15) or the function table, the find_whole line, and the swaps.txt line when the object is whole.
When _TEXT is whole but _DATA occurs several times, the hit between the neighbouring swapped files' data whose pointers match
the file's own code is chosen (place_data); otherwise the candidates are listed.
Next step after that: tools/check_state --m4 while iterating, tools/check_state --full before a commit."""
import glob, os, re, shutil, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PY = ROOT + '/.venv/bin/python'
args = [a for a in sys.argv[1:] if not a.startswith('--')]
if not args: sys.exit(__doc__)
name = os.path.basename(args[0]).rsplit('.', 1)[0] if args[0].endswith('.cpp') else args[0]

def find(tree):
    """<lib>/code/NAME.cpp under tree, case-insensitive (Tribes uses Code/ and code/); skips Tools/ and Unused/ copies."""
    out = []
    for p in glob.glob(ROOT + '/' + tree + '/**/*.cpp', recursive=True):
        parts = [x.lower() for x in os.path.relpath(p, ROOT + '/' + tree).split(os.sep)]
        if parts[-1][:-4] == name.lower() and len(parts) >= 3 and parts[-2] == 'code' and 'tools' not in parts and 'unused' not in parts:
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
    log = ROOT + '/work/m4/%s.log' % name
    lines = open(log, errors='replace').read().splitlines() if os.path.exists(log) else []
    err = [l for l in lines if re.search(r'\b(Error|Fatal)\b', l)]
    print('COMPILE FAILED: %s (%d errors; log %s)' % (rel, len(err), os.path.relpath(log, ROOT)))
    print('\n'.join(l.strip()[:200] for l in err[:15])); sys.exit(1)

cmd = [PY, ROOT + '/scripts/tu_report.py', ROOT + '/work/m4', '--file', name] + [a for a in sys.argv if a in ('--disp', '--disp-all')]
out = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT).stdout.splitlines()
rows = [l for l in out[1:] if re.search(r'\s(EXACT|CALLS|DIFF|UNPLACED)\s', l)]
rest = [l for l in out[1:] if l not in rows]
bad = [l for l in rows if not re.search(r'\s(EXACT|CALLS)\s', l)]
print('%s: %d functions, %d EXACT/CALLS, %d to fix' % (rel, len(rows), len(rows) - len(bad), len(bad)))
if out and (bad or '--all' in sys.argv):
    print(out[0]); print('\n'.join(rows if '--all' in sys.argv else bad))
if any(l.strip() for l in rest): print('\n'.join(rest))

fw = subprocess.run([PY, ROOT + '/scripts/find_whole.py', ROOT + '/work/m4', name], capture_output=True, text=True).stdout.strip()
print(fw)
m = re.match(r'WHOLE\s+\S+\s+_TEXT (\S+)\s+_DATA (\S+)', fw)

def place_data(text_addr):
    """_DATA occurs several times (e.g. a header string every file has): keep the hits between the neighbouring swapped files'
    data (data follows code order), then prefer the hit whose relocated dwords point where the file's own retail code points."""
    sys.path.insert(0, ROOT + '/scripts'); import calibrate as c
    pubs, segs, fix, names = c.parse_omf(ROOT + '/work/m4/%s.obj' % name)
    seg = {sn: si for si, sn in names.items()}
    dat, tx = bytes(segs[seg['_DATA']]), bytes(segs[seg['_TEXT']])
    exe = c.load_exe(); d, secs = exe; reg = {b: (sz, rp) for b, sz, rp in secs}
    blob = d[reg[0x6b4000][1]:reg[0x6b4000][1] + reg[0x6b4000][0]]
    fm = fix.get(seg['_DATA'], set())
    pat = b''.join(b'.' if i in fm else re.escape(dat[i:i + 1]) for i in range(len(dat)))
    hits = [0x6b4000 + x.start() for x in re.finditer(b'(?=' + pat + b')', blob, re.S)]
    lo, hi = 0, 1 << 32                                                 # neighbours in tools/swaps.txt, by _TEXT address
    for l in open(ROOT + '/tools/swaps.txt'):
        f = l.split()
        if l.startswith('#') or len(f) < 3 or f[0] == rel: continue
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
mt = re.match(r'\s*\S+\s+_TEXT ([0-9a-f]+)\s+_DATA x\d+', fw)
if not m and mt and not bad:                                            # code whole, data ambiguous: place it by neighbours/pointers
    da = place_data(int(mt.group(1), 16))
    if da: seg_text, seg_data = mt.group(1), '%x' % da; print('_DATA placed at %s' % seg_data)
    else: print('_DATA not placed: no unique hit with matching pointers; choose by hand')
listed = any(l.split()[:1] == [rel] for l in open(ROOT + '/tools/swaps.txt') if not l.startswith('#'))
if listed: print('already in tools/swaps.txt')
elif seg_text and not bad: print('add to tools/swaps.txt:  %-32s %s %s' % (rel, seg_text, '' if seg_data == '-' else seg_data))
