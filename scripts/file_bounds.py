#!/usr/bin/env python3
"""Evidence for the extent of the 1999 source file that holds a Starsiege-only class run: constructors, a lower-bound code range, data.
Made 2026-11-20 (eighteenth session) because a class run of tables/match_status.csv is NOT the file: the GuiFancyList brief gave
0x4f7950-0x4f9f54, the file was 0x4f7804-0x4fa8c4 (ctor before the run, a second class and template functions after it).

usage (repo root): python3 -I scripts/file_bounds.py CLASS | START END              evidence for one class run or address range
                   python3 -I scripts/file_bounds.py --eval-class [-v]                  score the `class range` rule (see below)
                   python3 -I scripts/file_bounds.py --eval [--skip N] [--tol N] [-v]   score the range rule on the swapped files
Evidence (retail 1.000 only, no disassembly: the exe's .reloc table gives every absolute reference of the code):
  window        the nearest swapped files below and above (tables/split_verified.csv), at most 256 KB each side;
  at least      files are linked in the same order in code and data, so a file boundary at a function start c is possible only if
                one data address parts the references of the code below c from those of the code above it. The range from the
                last possible boundary before the core to the first after it is printed as `file, at least`. Only data that
                nothing outside the window references and that no swapped file owns is used (shared globals would join files);
  may reach     `at least` widened over neighbouring functions that reference no such data (they cannot be told apart);
  vtable users  functions that reference a vtable (constructors, destructors) inside `may reach`: a class's first constructor
                is usually the start of its file (GuiFancyList: 0x4f7804, exactly the file start).
MEASURED 2026-11-20 (--eval: 184 swapped files with data, core = the middle third of each file, the 3 nearest swapped files each
side hidden): `at least` is the real file in 10, lies inside the real file in 118, is too wide in 46, shifted in 10. So it is a
LOWER-BOUND HINT (right or too narrow in 70%), not the file: the real bounds still come from reading the neighbours (the hand
method of PROGRESS_LOG sixteenth session (4)) and are proven only by a swap. A vtable-order rule tried first was worse (3 exact).
--tol N lets N references disagree per boundary (fewer too-wide results, more too-narrow ones).
END HINTS (2026-11-20, scripts/probes/end_markers.py on 284 whole swapped files): a block of >= 2 RTTI type descriptors with no
function between them is the last item of its file in 30 of 48 (62%); a single descriptor in 140 of 388; INIT/EXIT records in
6 of 71 and 8 of 53. Missed the gate for a hard cut (two rounds), so they are only printed as `end hint` lines.
CLASS INSIDE A MERGED RUN (2026-11-25; `class range` line, class_range()): a class that starts no class run (`class:A+B+C`, the HUD
meters) gets lo = the first function that references its vtable and hi = the end of the next GUI file-end marker (>= 6 contiguous
8-byte Responder thunks, then a 252-byte block) when no other class's first constructor lies before that marker; otherwise only the
lower bound first-to-last vtable user. Gate (`--eval-class`, 155 classes whose first vtable user starts a known file): round 1 (any
marker within 64 KB) 4 of 10 marker ends right; round 2 (the other-constructor test) 4 of 4 right, 0 wrong (HudMtrCtrl, Radar, Shields,
AimReticle: the files decided by hand that week); the other 151 get the lower bound, which is not an end. make_brief.py uses it."""
import bisect, csv, os, struct, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXE = ROOT + '/data/builds/Starsiege_1000_retail.exe'
def rows(p): return list(csv.DictReader(open(ROOT + '/' + p, newline='', encoding='utf-8', errors='replace')))
d = open(EXE, 'rb').read(); pe = struct.unpack_from('<I', d, 0x3c)[0]
nsec, optsz = struct.unpack_from('<H', d, pe + 6)[0], struct.unpack_from('<H', d, pe + 20)[0]; base = struct.unpack_from('<I', d, pe + 52)[0]
secs = []
for i in range(nsec):
    o = pe + 24 + optsz + 40 * i; vs, va, rs, rp = struct.unpack_from('<IIII', d, o + 8); secs.append((base + va, max(vs, rs), rp, rs))
def off(a):
    for b, sz, rp, rs in secs:
        if b <= a < b + rs: return rp + a - b
    return None
CODE = (secs[0][0], secs[0][0] + secs[0][1])
rva, rsz = struct.unpack_from('<II', d, pe + 24 + 96 + 8 * 5); o = off(base + rva); end = o + rsz; refs = []      # (site, target) code -> non-code
while o < end:
    page, bs = struct.unpack_from('<II', d, o)
    if bs < 8: break
    for k in range((bs - 8) // 2):
        e = struct.unpack_from('<H', d, o + 8 + 2 * k)[0]
        if e >> 12 == 3:
            site = base + page + (e & 0xfff)
            if CODE[0] <= site < CODE[1]:
                so = off(site)
                if so is not None:
                    t = struct.unpack_from('<I', d, so)[0]
                    if not CODE[0] <= t < CODE[1] and off(t) is not None: refs.append((site, t))
    o += bs
refs.sort(); sites = [r[0] for r in refs]
ms = rows('tables/match_status.csv')
starts = sorted(set([int(r['addr'], 16) for r in ms] + [int(r['addr'], 16) for r in rows('tables/function_starts_extra.csv')]))
vts = []                                                   # (start, end, class)
for r in rows('tables/rtti_classes_retail.csv'):
    for v in r['vtables'].split(';'):
        if '(' in v: a = int(v.split('(')[0], 16); vts.append((a - 8, a + 4 * int(v.split('(')[1].rstrip(')')), r['name']))
vts.sort(); vstarts = [v[0] for v in vts]
def vt_of(t):
    i = bisect.bisect_right(vstarts, t) - 1
    return vts[i][2] if i >= 0 and t < vts[i][1] else None
ver = [(int(r['text_start'], 16), int(r['text_end'], 16), int(r['data_start'], 16) if r['data_start'] else None,
        int(r['data_end'], 16) if r['data_end'] else None, r['file']) for r in rows('tables/split_verified.csv')]
ver.sort()
def fstart(a): return starts[bisect.bisect_right(starts, a) - 1]
def fnext(a):
    i = bisect.bisect_right(starts, a); return starts[i] if i < len(starts) else CODE[1]
def secof(t):
    for i, (b_, sz, rp, rs) in enumerate(secs):
        if b_ <= t < b_ + sz: return i
    return -1
tcount = {}                                                # target -> (lowest, highest) referencing site: a wide spread = a shared global
for s_, t_ in refs:
    x = tcount.get(t_); tcount[t_] = (s_, s_) if x is None else (min(x[0], s_), max(x[1], s_))
msr = sorted((int(r['addr'], 16), int(r['size'] or 0)) for r in ms); msa = [a for a, _ in msr]
def first_use(_c={}):
    """{class: start of the first function that references one of its vtables} (its first constructor), made once."""
    if not _c:
        for s_, t_ in refs:
            n = vt_of(t_)
            if n: _c[n] = min(_c.get(n, s_), fstart(s_))
    return _c
def class_range(c, far=0x10000):
    """(lo, hi, how) for a class that starts no class run (it sits inside a merged run `class:A+B+C`): lo = the first function that
    references its vtable (the first constructor), hi = the end of the next GUI file-end marker (six or more contiguous 8-byte
    Responder thunks, then a 252-byte block) when one ends within `far` of lo, else the end of the last function that references the vtable."""
    mine = [(a, b) for a, b, n in vts if n == c]
    us = sorted(set(fstart(s_) for s_, t_ in refs if any(a <= t_ < b for a, b in mine)))
    if not us: return None, None, 'no function references a vtable of %s' % c
    i = bisect.bisect_left(msa, us[0])
    while i < len(msr) and msr[i][0] < us[0] + far:        # a 252 B row straight after >= 6 contiguous 8 B rows (8 or 9 thunks seen)
        k = 0
        while msr[i][1] == 252 and i - k - 1 >= 0 and msr[i - k - 1] == (msr[i][0] - 8 * (k + 1), 8): k += 1
        if k >= 6:
            other = sorted(n for n, a in first_use().items() if n != c and us[0] < a < msr[i][0] + 252)
            if other: return us[0], fnext(us[-1]), 'first to last vtable user (a lower bound: the next GUI file-end marker %#x is past the first constructor of %s)' % (msr[i][0], other[0])
            return us[0], msr[i][0] + 252, 'first vtable user to the GUI file-end marker (%d thunks %#x, 252 B block %#x)' % (k, msr[i - k][0], msr[i][0])
        i += 1
    return us[0], fnext(us[-1]), 'first to last vtable user (no GUI file-end marker within %d KB: a lower bound)' % (far >> 10)
SPAN = 0x40000                                             # the window is cut to this much code each side of the core
def estimate(lo, hi, known, tol=0):
    """known: verified files usable as the window. A cut (file boundary) at a function start c is possible only if the references
    from code below c and from code at or above c can be parted by one data address (per section); `tol` references may disagree."""
    below = [v for v in known if v[1] <= lo]; above = [v for v in known if v[0] >= hi]
    wlo = max([v[1] for v in below] + [lo - SPAN, CODE[0]]); whi = min([v[0] for v in above] + [hi + SPAN, CODE[1]])
    wlo, whi = fstart(wlo) if wlo > CODE[0] else wlo, whi
    kb = [(v[2], v[3]) for v in known if v[2]]
    loc = [(s, t) for s, t in refs[bisect.bisect_left(sites, wlo):bisect.bisect_left(sites, whi)]
           if wlo <= tcount[t][0] and tcount[t][1] < whi and not any(a <= t < b for a, b in kb)]      # private to the window, not a swapped file's data
    cand = [c for c in starts[bisect.bisect_right(starts, wlo):bisect.bisect_left(starts, whi)]]
    bysec = {}
    for s, t in loc: bysec.setdefault(secof(t), []).append((s, t))
    bad = {c: 0 for c in cand}
    for sec, l in bysec.items():
        ts = sorted(set(t for s, t in l)); idx = {t: i for i, t in enumerate(ts)}; n = len(ts)
        for c in cand:
            L = [0] * (n + 1); R = [0] * (n + 1)
            for s, t in l:
                if s < c: L[idx[t]] += 1
                else: R[idx[t]] += 1
            # cut index k: data below ts[k] to the left file. violations = left refs with idx >= k + right refs with idx < k
            lv = sum(L); rv = 0; best = lv
            for k in range(n):
                lv -= L[k]; rv += R[k]
                if lv + rv < best: best = lv + rv
            bad[c] += best
    ok = sorted([c for c in cand if bad[c] <= tol] + [wlo, whi])
    slo = ok[bisect.bisect_right(ok, lo) - 1]; shi = ok[bisect.bisect_left(ok, hi)]
    has = sorted(set(fstart(s) for s, t in loc))           # functions with a private data reference
    mlo, mhi = slo, shi
    while mlo > wlo:                                       # widen over neighbours that reference no private data at all
        p = fstart(mlo - 1)
        if p in has or p < wlo: break
        mlo = p
    while mhi < whi:
        if mhi in has: break
        mhi = fnext(mhi)
    dts = [t for s, t in loc if slo <= s < shi]
    vtu = sorted(set(t for t in dts if vt_of(t)))
    return dict(wlo=wlo, whi=whi, lo=slo, hi=shi, mlo=mlo, mhi=min(mhi, whi), data=(min(dts), max(dts) + 4) if dts else None, core=len(dts), cuts=len(ok) - 2)
if '--eval' in sys.argv:
    TOL = int(sys.argv[sys.argv.index('--tol') + 1]) if '--tol' in sys.argv else 0
    skip = int(sys.argv[sys.argv.index('--skip') + 1]) if '--skip' in sys.argv else 3
    files = [v for v in ver if v[2] and v[1] - v[0] >= 0x200]; res = {}
    for v in files:
        i = ver.index(v); known = ver[:max(0, i - skip)] + ver[i + skip + 1:]
        third = (v[1] - v[0]) // 3; e = estimate(fstart(v[0] + third), fnext(v[1] - third - 1), known, TOL)      # core = the middle third
        ex = (e['mlo'], e['mhi']) == (v[0], v[1])
        k = ('exact' if (e['lo'], e['hi']) == (v[0], v[1]) else 'inside truth (too narrow)' if e['lo'] >= v[0] and e['hi'] <= v[1] else 'too wide' if e['lo'] <= v[0] and e['hi'] >= v[1] else 'shifted')
        ok = e['mlo'] <= v[0] and e['mhi'] >= v[1]
        res.setdefault(k, []).append((v, e, ok, ex))
    print('file_bounds --eval: %d verified files with data (>= 512 B code), window made without the %d nearest files each side' % (len(files), skip))
    for k, l in sorted(res.items(), key=lambda x: -len(x[1])):
        print('  `at least` %-26s %4d   (truth inside `may reach`: %d; `may reach` exact: %d)' % (k, len(l), sum(1 for x in l if x[2]), sum(1 for x in l if x[3])))
        if '-v' in sys.argv:
            for v, e, ok, ex in l[:8]: print('      %s truth %#x-%#x sure %#x-%#x may %#x-%#x' % (os.path.basename(v[4]), v[0], v[1], e['lo'], e['hi'], e['mlo'], e['mhi']))
    sys.exit()
if '--eval-class' in sys.argv:                             # score class_range on every class whose first vtable user starts a known file
    truth = {}
    for r in rows('tables/class_runs.csv'):                # whole 1999 files decided by a class run (the retail_range column)
        m_ = r['retail_range'].split('-')
        if len(m_) == 2 and ' file' in r['file']: truth[int(m_[0], 16)] = (int(m_[1], 16), r['file'])
    for v in ver:
        if not __import__('re').search(r'_p\d+\w*\.cpp$|_[0-9a-f]{6}\.cpp$', v[4]): truth.setdefault(v[0], (v[1], os.path.basename(v[4])))
    n = ok = mk = mkok = 0; bad = []
    for c in sorted(set(v[2] for v in vts)):
        lo, hi, how = class_range(c)
        if lo not in truth: continue
        n += 1; m_ = how.startswith('first vtable user to the GUI'); mk += m_
        if hi == truth[lo][0]: ok += 1; mkok += m_
        else: bad.append('  %-44s %#x-%#x truth end %#x (%s)%s' % (c, lo, hi, truth[lo][0], truth[lo][1], ' [marker]' if m_ else ''))
    print('file_bounds --eval-class: %d classes whose first vtable user starts a known file; end right %d; with the GUI marker %d, right %d' % (n, ok, mk, mkok))
    if '-v' in sys.argv: print('\n'.join([b for b in bad if b.endswith('[marker]')] + [b for b in bad if not b.endswith('[marker]')][:10]))
    sys.exit()
args = [a for a in sys.argv[1:] if not a.startswith('-')]
if len(args) >= 2: lo, hi, cls = int(args[0], 16), int(args[1], 16), None
else:
    cls = args[0]; rr = sorted([r for r in ms if r['tu'].startswith('class:') and r['tu'][6:].split('+')[0] == cls], key=lambda r: int(r['addr'], 16))
    if not rr:                                             # inside a merged run (`class:A+B+C`): the vtable and the file-end marker
        lo, hi, how = class_range(cls)
        if lo is None: sys.exit('no class run starts with %s (%s); give START END' % (cls, how))
        print('class range     %#x-%#x  (%s: no class run starts with it; %s)' % (lo, hi, cls, how))
    else:
        cl = [[rr[0]]]
        for r in rr[1:]:
            if int(r['addr'], 16) - int(cl[-1][-1]['addr'], 16) - int(cl[-1][-1]['size']) < 0x1000: cl[-1].append(r)
            else: cl.append([r])
        rr = max(cl, key=lambda c: sum(int(r['size']) for r in c)); lo = int(rr[0]['addr'], 16); hi = int(rr[-1]['addr'], 16) + int(rr[-1]['size'])
e = estimate(lo, hi, ver)
print('core            %#x-%#x%s' % (lo, hi, '  (class run of %s)' % cls if cls else ''))
print('window          %#x-%#x  (nearest swapped files)' % (e['wlo'], e['whi']))
print('file, at least  %#x-%#x  (%d B; lower-bound hint: no file boundary is possible inside it by reference order)' % (e['lo'], e['hi'], e['hi'] - e['lo']))
print('file, may reach %#x-%#x  (the neighbours up to here reference no private data)' % (e['mlo'], e['mhi']))
print('data referenced %s  (private data of `at least`; %d possible boundaries in the window)' % ('%#x-%#x' % e['data'] if e['data'] else 'none', e['cuts']))
if cls or True:
    names = set([cls]) if cls else set(); users = {}
    for s, t in refs[bisect.bisect_left(sites, e['mlo']):bisect.bisect_left(sites, e['mhi'])]:
        c = vt_of(t)
        if c and (not names or c in names or e['lo'] <= s < e['hi']): users.setdefault(c, set()).add(fstart(s))
    for c in sorted(users): print('vtable users    %-40s %s' % (c, ' '.join('%#x' % a for a in sorted(users[c]))))
td = sorted(int(r['tpid'], 16) for r in rows('tables/rtti_classes_retail.csv') if r['tpid'])
tpname = {int(r['tpid'], 16): r['name'] for r in rows('tables/rtti_classes_retail.csv') if r['tpid']}
blk = []
for m in td:
    if not e['mlo'] <= m < e['mhi']: continue
    if blk and bisect.bisect_right(starts, m) == bisect.bisect_right(starts, blk[-1][-1]): blk[-1].append(m)
    else: blk.append([m])
for b in blk:
    if len(b) >= 2: print('end hint        %#x  (block of %d type descriptors: %s; a file end follows in 62%% of such blocks)' % (fnext(b[-1]), len(b), ', '.join(tpname[m] for m in b)[:90]))

