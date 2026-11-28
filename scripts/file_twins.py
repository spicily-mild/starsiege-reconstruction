"""Whole-file twin leads: runs of consecutive retail functions that are still unstarted whose BSim near-twins (work/bsim/similar.csv)
sit in ONE recon file that is already in the relink (active line of tools/swaps.txt), ideally in the same order. Per-function twin tools
(sibling_finder, twin_jobs, twin_runs) work at similarity 0.99 and never point at a FILE; this one does (case: ScanX, 2026-11-28, a copy
of datRegistry_p2 with one extra field, sat in a wrong class queue label).
usage: python3 -I scripts/file_twins.py [--min-sim 0.85] [--min-funcs 3] [--min-bytes 300] [--bridge 2] [--top 40]
                                         [--as-unstarted 0xSTART-0xEND] [--csv OUT]
  Output: one table, biggest first: unstarted retail range, bytes, functions, twin recon file (+ its retail text base), functions with
  a twin in that file, mean similarity, order agreement (share of consecutive twin pairs that rise in address). Then what it leaves out.
  Method: unstarted functions = tables/match_status.csv rows with status 'unstarted' (a row may hold several functions). Twin = the best
  BSim match of the function (similar.csv holds one best match per function, similarity >= --min-sim) whose address is a 'matching' row
  inside a swapped recon file (file found by text base from tools/swaps.txt, as in twin_jobs.py). A run = consecutive unstarted functions
  (address order, no other status between) whose twins are in the same file; up to --bridge functions without a usable twin may sit inside.
  --as-unstarted: the functions in that range count as unstarted and the swap file whose text base is the range start counts as absent
  (known-truth gate). Distinct twin functions are counted (several functions with one shared twin count once). Mnemonic-sequence similarity was NOT needed: similar.csv has pairs down to ~0.5.
Gate (2026-11-28, round 1, re-run by the lead): `--as-unstarted 0x52c498-0x52ce00` lists 0x52c498-0x52cb8c (1780 B, 6 functions, 5 of 6
with a twin, mean similarity 0.992, order 1.00) with datRegistry_p2 (551f98): the known file twin is found. 0.13 s.
Measured limit (same day): the sweep sees only what work/bsim/similar.csv holds. Of the 4408 unstarted rows (1,066,352 B), 2930
(844,464 B) have no similarity row at all, so for 79% of the unstarted bytes this is a hint, not a finder. The normal sweep found two
runs: 0x4f4a20-0x4f4cfc (732 B, 3 of 3, twin SimGuiAnimateBMA) and 0x43ae28-0x43b080 (600 B, 3 of 4, twin tank_p2f). A wider measure
(for example mnemonic sequences for the functions without a row) would be a new tool with its own gate.
Made by a sonnet agent on the lead's brief; work/bsim/similar.csv is in work/ (not backed up): scripts/sibling_finder.py says how it is made.
"""
import csv, sys, bisect, os, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(ROOT)
arg = lambda k, d: sys.argv[sys.argv.index(k) + 1] if k in sys.argv else d
MINSIM = float(arg('--min-sim', '0.85')); MINF = int(arg('--min-funcs', '3')); MINB = int(arg('--min-bytes', '300'))
BRIDGE = int(arg('--bridge', '2')); TOP = int(arg('--top', '40'))
asu = None
if '--as-unstarted' in sys.argv:
    lo, hi = arg('--as-unstarted', '').split('-'); asu = (int(lo, 16), int(hi, 16))
st = sorted(((int(r['addr'], 16), r) for r in csv.DictReader(open('tables/match_status.csv', newline='', encoding='utf-8', errors='replace'))), key=lambda x: x[0])
swaps = []   # (text base, recon file)
for l in open('tools/swaps.txt'):
    t = l.split()
    if l.startswith('#') or len(t) < 2 or not t[0].startswith('recon/'): continue
    try: b = int(t[1], 16)
    except ValueError: continue
    if asu and b == asu[0]: continue          # the gate file is treated as absent
    swaps.append((b, t[0]))
swaps.sort(); bases = [s[0] for s in swaps]
def file_of(addr):
    i = bisect.bisect_right(bases, addr) - 1
    return swaps[i] if i >= 0 else None
def is_unst(a, r): return r['status'] == 'unstarted' or (asu and asu[0] <= a < asu[1] and r['status'] != 'lib')
sim = {}
for r in csv.DictReader(open('work/bsim/similar.csv')): sim[int(r['addr'], 16)] = (int(r['match_addr'], 16), float(r['similarity']))
stmap = dict(st)
# twin per unstarted function
seq = []   # (addr, size, twinfile|None, twin addr|None, sim|None, reason)
left = collections.Counter(); leftB = collections.Counter()
for a, r in st:
    sz = int(r['size'] or 0)
    if not is_unst(a, r): seq.append(None); continue
    why = None; tf = ta = s = None
    if a not in sim: why = 'no similarity row'
    else:
        ta, s = sim[a]
        if s < MINSIM: why = 'best twin below --min-sim'
        else:
            f = file_of(ta); tr = stmap.get(ta)
            if not f: why = 'twin before first swapped file'
            elif not tr or tr['status'] not in ('matching', 'functional') or (asu and asu[0] <= ta < asu[1]): why = 'twin not in a relinked file'
            else: tf = f
    if why: left[why] += 1; leftB[why] += sz
    seq.append((a, sz, tf, ta, s))
runs = []
def flush(cur):
    # trim to first/last function with a twin
    while cur and cur[0][2] is None: cur = cur[1:]
    while cur and cur[-1][2] is None: cur = cur[:-1]
    tw = [c for c in cur if c[2] is not None]
    seen = set(); tw = [c for c in tw if not (c[3] in seen or seen.add(c[3]))]   # distinct twins only: many stubs share one twin
    if not cur or len(tw) < MINF or sum(c[1] for c in cur) < MINB: 
        if cur: left['run under --min-funcs/--min-bytes'] += len(cur); leftB['run under --min-funcs/--min-bytes'] += sum(c[1] for c in cur)
        return
    ups = sum(1 for x, y in zip(tw, tw[1:]) if y[3] > x[3]); pairs = max(1, len(tw) - 1)
    runs.append(dict(lo=cur[0][0], hi=cur[-1][0] + cur[-1][1], b=sum(c[1] for c in cur), n=len(cur), f=tw[0][2], k=len(tw),
                     m=sum(c[4] for c in tw) / len(tw), o=ups / pairs, tlo=min(c[3] for c in tw), thi=max(c[3] for c in tw)))
def split(chunk):
    # within a consecutive unstarted chunk, segments of one twin file; None entries bridged up to BRIDGE
    cur = []; cf = None; gap = 0
    for c in chunk:
        if c[2] is None:
            cur.append(c); gap += 1
            if gap > BRIDGE: flush(cur[:-gap]); cur = []; cf = None; gap = 0
            continue
        if cf is None or c[2] == cf: cf = c[2]; cur.append(c); gap = 0
        else:
            flush(cur[:len(cur) - gap]); cur = [c]; cf = c[2]; gap = 0
    flush(cur)
chunk = []
for c in seq:
    if c is None:
        if chunk: split(chunk)
        chunk = []
    else: chunk.append(c)
if chunk: split(chunk)
runs.sort(key=lambda r: -r['b'])
print('%-23s %6s %4s  %-38s %-9s %7s %6s %6s' % ('unstarted range', 'bytes', 'funcs', 'twin recon file (retail base)', 'twinned', 'meanSim', 'order', 'twin range'))
for r in runs[:TOP]:
    print('%#08x-%#08x %7d %4d  %-38s %3d/%-4d %7.3f %6.2f  %#x-%#x' % (r['lo'], r['hi'], r['b'], r['n'], '%s (%x)' % (os.path.basename(r['f'][1])[:-4] if r['f'][1].endswith('.cpp') else r['f'][1], r['f'][0]), r['k'], r['n'], r['m'], r['o'], r['tlo'], r['thi']))
print('%d runs found, %d shown (--top); %d B in runs' % (len(runs), min(TOP, len(runs)), sum(r['b'] for r in runs)))
nu = sum(1 for c in seq if c); print('left out (of %d unstarted rows, %d B):' % (nu, sum(c[1] for c in seq if c)))
for k, v in left.most_common(): print('  %-40s %5d functions %8d B' % (k, v, leftB[k]))
print('  note: a retail table row may hold several functions; sizes are the table rows\'. Twins come from BSim best match only (one per function).')
if '--csv' in sys.argv:
    w = csv.writer(open(arg('--csv', ''), 'w', newline='')); w.writerow('lo hi bytes funcs twin_file twin_base twinned mean_sim order'.split())
    for r in runs: w.writerow(['%#x' % r['lo'], '%#x' % r['hi'], r['b'], r['n'], r['f'][1], '%x' % r['f'][0], r['k'], '%.3f' % r['m'], '%.2f' % r['o']])
