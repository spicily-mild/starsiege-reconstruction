#!/usr/bin/env python3
"""Probe (2026-11-23): compile every file of tribes/program/code (the Tribes GAME layer; compile_coverage.py --all walks darkstar/ only,
so 204 of its 205 files were never compiled) with the calibrated flags and search retail 1.000 for each compiled function by bytes
(find_in_retail.search: fixups and call distances are wildcards). Question: how much Tribes game code is in retail under other names
(SimGui::SmackerCtrl = FearGui::SmackerCtrl was found by chance)?
usage (repo root): .venv/bin/python -I scripts/probes/tribes_program_sweep.py [-j 4] [--min 24] [--darkstar] > LOG
  --darkstar  every darkstar .cpp instead (not Tools/3DMax/obs/Unused; same-named files: the first wins), objects in work/cov/darkstar
  --fork DIR  compile with a third party's reconstructed game headers (scripts/probes/fork_headers_bc5.py: NOT Dynamix files, layouts are
              guesses) in place of tribes/program/inc; the first error of every failed file goes to work/cov/program_errs.txt
Counts only functions of at least --min compiled bytes with at least 16 fixed (non-wildcard) bytes; "exact" = 100% of the fixed bytes at
one retail address. A hit in a `matching` retail function is code already in the relink (shared inline or engine code); a hit in an
`unstarted` function is new evidence. Near = 90% to under 100%, functions of 64 B and more (a sibling with small differences).
Limits: a file that does not compile says nothing (first errors are listed); a changed class layout moves member offsets, so a true
sibling can score under 90%. --darkstar (2026-11-28, one round): 369 files, 302 compiled, 3,865 functions searched; gate = the swapped
files: 3,203 functions exact in `matching` code (m_random.cpp, swapped the same day, among them), none of a swapped file placed elsewhere;
unstarted hits: toolPlugin and simVolumetric (both known) and one-function inline helpers; no new file. Its blind spot is the 67 files
that do not compile: there makefile_holes.py --min 100 found ts_color (sqrtf) and m_qsort (__cdecl), both swapped the same day
(recon/notes/tribes_darkstar_sweep_2026-11-28.log). Result 2026-11-23: docs/PROGRESS_LOG.md thirty-fourth session, recon/notes/tribes_program_sweep_2026-11-23.log."""
import csv, os, re, sys, glob, collections, bisect
from concurrent.futures import ThreadPoolExecutor
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
os.chdir(ROOT); sys.path.insert(0, ROOT + '/scripts')
import calibrate as c, find_in_retail as fr
def arg(k, d):
    return int(sys.argv[sys.argv.index(k) + 1]) if k in sys.argv else d
J, MIN = arg('-j', 4), arg('--min', 24)
c.WORK = ROOT + '/work/cov'
FORK = sys.argv[sys.argv.index('--fork') + 1] if '--fork' in sys.argv else None
if FORK:      # a third party's reconstructed game headers (fork_headers_bc5.py): in place of tribes/program/inc (Player.h stub), after every
    _gi = c.glob_inc      # Dynamix and recon header folder, so no engine header changes; plus the glide SDK folder of the Tribes tree
    def _fork_inc():
        base = [q for q in _gi() if os.path.abspath(q) != os.path.abspath(c.TRIBES + '/program/inc')]
        return base + [os.path.abspath(FORK), c.TRIBES + '/darkstar/Dgfx/glide']
    c.glob_inc = _fork_inc
DARK = '--darkstar' in sys.argv     # 2026-11-28: the engine layer too (compile_coverage.py only compiled it; m_random.cpp sat unstarted
                                  # under a class label until a lead found it by hand)
if DARK:
    tus, seen = [], set()
    for dp, dn, fn in sorted(os.walk(c.TRIBES + '/darkstar')):
        rel = os.path.relpath(dp, c.TRIBES + '/darkstar').split(os.sep)
        if rel[0] in ('Tools', '3DMax') or 'obs' in rel or 'Unused' in rel or 'unused' in rel: dn[:] = []; continue
        for f in sorted(fn):
            if f.lower().endswith('.cpp') and f.lower() not in seen:
                seen.add(f.lower()); tus.append(os.path.relpath(os.path.join(dp, f), c.TRIBES + '/darkstar'))
    SETN = 'darkstar'
else:
    srcs = sorted(glob.glob(c.TRIBES + '/program/code/*.cpp') + glob.glob(c.TRIBES + '/program/code/*.CPP'))
    tus = ['program/code/' + os.path.basename(s) for s in srcs]
    SETN = 'program'
with ThreadPoolExecutor(J) as ex: objs = list(ex.map(lambda tu: c.compile_tu(SETN, c.SETS['base'], tu), tus))
errs = collections.Counter(); ok = []; errfile = []
for tu, obj in zip(tus, objs):
    if obj: ok.append((tu, obj)); continue
    lp = '%s/%s/%s.log' % (c.WORK, SETN, os.path.basename(tu)[:-4])
    log = open(lp, errors='replace').read() if os.path.exists(lp) else ''
    e = [l for l in log.splitlines() if l.startswith(('Error', 'Fatal'))]
    first = re.sub(r'^(Error|Fatal) (?:\S*[\\/])?(\S+ \d+: )', r'\2', e[0]) if e else 'no object, no error line'    # header line, then the message
    errs[first[:100]] += 1; errfile.append('%s\t%s' % (os.path.basename(tu), first[:160]))
open(c.WORK + '/%s_errs.txt' % SETN, 'w').write('\n'.join(errfile) + '\n')
print('tribes/%s: %d files, compiled %d, failed %d' % ('darkstar (one per base name)' if DARK else 'program/code', len(tus), len(ok), len(tus) - len(ok)))
for k, n in errs.most_common(40 if FORK else 12): print('   %3d  %s' % (n, k))
ms = sorted((int(r['addr'], 16), int(r['size']), r['status'], r['tu']) for r in csv.DictReader(open('tables/match_status.csv', newline='', encoding='utf-8', errors='replace')))
starts = [m[0] for m in ms]
def where(a):
    i = bisect.bisect_right(starts, a) - 1
    if i >= 0 and ms[i][0] <= a < ms[i][0] + max(ms[i][1], 1): return ms[i]
    return (a, 0, 'outside', '?')
secs = fr.code_sections(c.load_exe())
sw = {os.path.basename(l.split()[0]).lower() for l in open('tools/swaps.txt') if l.strip() and not l.startswith('#')}
tot = collections.Counter(); totb = collections.Counter(); per = {}
for tu, obj in ok:
    try: fns = fr.functions(obj)
    except Exception as e: print('   cannot read %s: %s' % (obj, e)); continue
    rows = []
    for nm, raw, wild in fns:
        if len(raw) < MIN or len(raw) - len([i for i in wild if i < len(raw)]) < 16: continue
        tot['functions'] += 1; totb['functions'] += len(raw)
        hits = fr.search(raw, wild, secs, 1)
        if not hits: tot['no hit'] += 1; totb['no hit'] += len(raw); continue
        a, s = hits[0]; w = where(a)
        kind = ('exact' if s >= 99.999 else 'near' if s >= 90 and len(raw) >= 64 else None)
        if not kind: tot['no hit'] += 1; totb['no hit'] += len(raw); continue
        ex_at_start = (a == w[0])
        key = '%s in %s' % (kind, w[2]); tot[key] += 1; totb[key] += len(raw)
        rows.append((kind, w[2], nm, len(raw), a, w[3], ex_at_start))
    per[tu] = rows
print('functions searched (>= %d B, >= 16 fixed bytes): %d, %d B' % (MIN, tot['functions'], totb['functions']))
for k in sorted(tot):
    if k != 'functions': print('   %-22s %5d functions %8d B' % (k, tot[k], totb[k]))
print('per Tribes file with hits in UNSTARTED retail code (exact fns/B, near fns/B, retail span, labels; `swapped` = a file of that name is in the relink):')
out = []
for tu, rows in per.items():
    u = [r for r in rows if r[1] == 'unstarted']
    if not u: continue
    ex = [r for r in u if r[0] == 'exact']; ne = [r for r in u if r[0] == 'near']
    labs = collections.Counter(r[5] for r in u)
    out.append((sum(r[3] for r in ex), len(ex), sum(r[3] for r in ne), len(ne), tu, min(r[4] for r in u), max(r[4] for r in u),
                '; '.join('%s x%d' % (l.replace('class:', 'c:')[:40], n) for l, n in labs.most_common(3)), os.path.basename(tu).lower() in sw))
out.sort(reverse=True)
for o in out: print('  %6d B %3d exact  %6d B %3d near  %-40s %#x-%#x  %s%s' % (o[0], o[1], o[2], o[3], o[4][-40:], o[5], o[6], o[7], '  [swapped]' if o[8] else ''))
print('files with unstarted hits: %d; exact %d B in %d functions, near %d B in %d functions' % (len(out), sum(o[0] for o in out), sum(o[1] for o in out), sum(o[2] for o in out), sum(o[3] for o in out)))
