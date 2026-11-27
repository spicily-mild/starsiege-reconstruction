"""Work queue for Starsiege-only code (plan §6a): class runs of tables/match_status.csv (tu 'class:...') ranked by how cheaply their
bytes can be matched. Per run: unstarted functions and bytes, the bytes in functions of at most --small B (default 1024), the largest
function, named functions, and a cost score = small bytes / (functions + 3 * large functions). Large (> --small) functions such as the
47 KB ESBasePlugin::consoleCallback are counted apart: one difference fails the whole function, so they are not pilot material.
Known blocks that are not a class's code (WORK_PACKAGES §4a "class_queue mislabels", fixed 2026-11-23): rows inside SKIP are left out of
every count and range (0x4c598c-0x4c5d2c: 8-byte stubs, one per GUI class, that made every GUI range start at 0x4c5xxx;
0x4c5d2c-0x4cac64: Borland RTTI type descriptors, data in _TEXT); runs mostly inside RELABEL are shown under that name (the Herc float file; since 2026-11-26 the AI pilot maneuver file
that was listed as "Redbook", and the main-program file's communal tail that was listed as "NetStats").
NOT_RUNS (2026-11-26): three blocks that are no class and no file of their own (after recordingController.cpp, the main-program
file's inline destructors, the PlayerManager.cpp tail) leave the queue and print in one line each; checked by hand against the files' recon
headers: 576 runs before, 516 after (60 runs lived only in those blocks).
Checked: the top rows before/after against blockmap and the RTTI sizes (2026-11-22/23).
Row-level rule (2026-11-26, comment above `WORKED`): each unstarted row is queue, worked, tail or not_run by its own address;
`categories()` is the one definition, called by work_coverage.py. Checked: both scripts' queue totals equal; the DatRegistry rest
0x5528b8-0x553650 (STATUS: queued) is in the queue again; SimNetObject 0x407a2c is no longer a simNetObject.cpp tail.
usage: python3 -I scripts/class_queue.py [--small N] [--top N] [--all]   (--all: also rank the rows inside a recorded class run's range)"""
import csv, os, re, sys, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SKIP = [(0x4c598c, 0x4cac64)]
RELABEL = [(0x49c4c4, 0x4a1bfc, 'Herc float file (not ESPluginInstance; blocked)'),
           # 2026-11-26: the run was labelled by its ONE classified function, 0x425a84 = Redbook's inline destructor (slot 7 of vtable 0x6f4bec
           # and the destructor field of its type descriptor at 0x423fd0), emitted at the head of this file. The other 64 functions (32 KB) are
           # the AI pilot's maneuver code: maneuverName 0x42d078 (StraightIn, Snipe, Ram, Strafe, Flank, Circle; 1.004 0x42f8b0 in
           # code_analysis_names.csv), throttle names 0x42d698 (Low, Medium, High, Custom, Absolute), getPrimaryRange/tmatHeading callers; no
           # RTTI class of its own; the LocalNavigation*Event descriptors 0x42d904/0x42d988 close it. The real Redbook class (Tribes
           # redbook.cpp) is 0x5a4904-0x5a5084 and all 17 of its functions match. Brief: make_brief.py Redbook 0x425a84 0x42d96c
           # (the rows keep tu class:Redbook in match_status.csv; file bounds are the brief's job, the name is a guess).
           (0x425a84, 0x42d96c, 'AI pilot maneuver file (was labelled Redbook)', True),
           # 2026-11-26: not a class run. 0x4023ec/0x40245c are the main-program file's static ctor/dtor; from 0x40246c on, the Vector and
           # plugin-destructor instances and type descriptors that the FIRST object in link order (that file) lays out (trap 18). They come
           # in with the whole file; tables/class_runs.csv lists the range with the main-program row, so the default view leaves it out.
           (0x40246c, 0x4031b4, 'Main-program communal tail (was labelled NetStats)', True)]
# A fourth element True = split: only the rows inside the range take the new name; the rows outside keep the class's own (Redbook's 17
# matched functions at 0x5a4904; NetStats' destructor and the file's static ctor/dtor), so the range column shows the block itself.
# Starsiege-only files with no RTTI class (tables/file_runs.csv, 2026-11-24): their rows are '?gap', which no class run reaches
# (0x551a44-0x553650, 7.2 KB, was the second-largest BLIND range of work_coverage.py). Each range is one run under its name.
FILE_RUNS = [(int(r['lo'], 16), int(r['hi'], 16), r['name']) for r in csv.DictReader(open(ROOT + '/tables/file_runs.csv', newline='', encoding='utf-8'))]
runs = collections.defaultdict(list)
for r in csv.DictReader(open(ROOT + '/tables/match_status.csv', newline='', encoding='utf-8', errors='replace')):
    a = int(r['addr'], 16)
    if any(lo <= a < hi for lo, hi in SKIP): continue
    if r['tu'].startswith('class:'): runs[r['tu'][6:]].append(r)
    elif r['tu'].startswith('?') and any(lo <= a < hi for lo, hi, _ in FILE_RUNS): runs[next(n for lo, hi, n in FILE_RUNS if lo <= a < hi)].append(r)
for lo, hi, name, *split in RELABEL:
    for cls in list(runs):
        inside = [r for r in runs[cls] if lo <= int(r['addr'], 16) < hi]
        if len(inside) * 2 > len(runs[cls]):
            if split:
                rest = [r for r in runs.pop(cls) if not (lo <= int(r['addr'], 16) < hi)]
                runs[name] = inside
                if rest: runs[cls] = rest
            else: runs[name + ' [' + cls + ']'] = runs.pop(cls)
# Blocks that are no class's code and no file of their own (2026-11-26, 75th session: three of the top 15 runs were these, and each cost
# a brief to find out; the blocks are in tables/not_class_runs.csv, read by work_coverage.py too). Their rows leave every run and are counted apart in one line per block; work them with the named file.
NOT_RUNS = [(int(r['lo'], 16), int(r['hi'], 16), r['name'], r['why']) for r in csv.DictReader(open(ROOT + '/tables/not_class_runs.csv', newline='', encoding='utf-8'))]
notruns = collections.OrderedDict((n, []) for _, _, n, _ in NOT_RUNS)
for lo, hi, name, _ in NOT_RUNS:
    for cls in list(runs):
        keep = [r for r in runs[cls] if not (lo <= int(r['addr'], 16) < hi)]
        notruns[name] += [r for r in runs[cls] if lo <= int(r['addr'], 16) < hi]
        if keep: runs[cls] = keep
        else: del runs[cls]
# Class runs that are probably the tail of a Tribes file (scripts/gap_owner.py chain, gate 76% on the swapped files, 2026-11-24): the
# split map ends a file at its last NAMED function and class rows took the rest (Sfx::Manager = Tribes soundFX.cpp, 6 KB). Listed apart:
# they are back-ports (skill backport), not Starsiege-only runs. Check the Tribes file before taking one.
# 2026-11-27: gap_owner.chain_class_ranges() also returns the ranges of tables/tribes_ranges.csv (a Tribes file placed by hand where
# split_map anchors nothing): the 22 open rows of "Persistent::TaggedClass<ITRLighting>" 0x5fe430-0x600954 were second in the queue and
# are the Tribes file itrcollision.cpp (makefile object order between itrrender and itrmetrics).
sys.path.insert(0, ROOT + '/scripts'); import gap_owner
TRIBES_TAIL = gap_owner.chain_class_ranges()
def tail_tu(a):
    return next((tu for lo, hi, tu in TRIBES_TAIL if lo <= a < hi), '')
# What a row is (changed 2026-11-26 to ONE row-level rule that scripts/work_coverage.py calls too; until then each script had its own and
# the two "queue" totals differed by 8,076 B). History: until 2026-11-24 a run vanished from the queue as soon as ONE of its functions
# matched (139 runs, 62% of all unstarted code); then a run was "worked" when most of its rows lay inside a retail_range of
# tables/class_runs.csv, and a "Tribes tail" when most lay in a gap_owner chain. A majority moves rows that are somewhere else along
# with the run: the DatRegistry rest 0x5528b8-0x553650 (3,480 B, never worked) was listed as worked, and SimNetObject's inline destructor
# 0x407a2c (inside the SimCameraOrbit file) as the tail of simNetObject.cpp at 0x58bxxx. Now each unstarted row is judged by its own
# address, in this order: tables/not_class_runs.csv -> not_run; inside a recorded run's retail_range -> worked (a fact, so it goes before
# the 76% chain hint); inside a gap_owner chain -> tail; else queue. A run can therefore appear in the queue with the rows no recorded
# run covers and under "worked" with the rest.
WORKED = []
for r in csv.DictReader(open(ROOT + '/tables/class_runs.csv', newline='', encoding='utf-8', errors='replace')):
    if r['runs'].strip().lower() in ('', 'none', '-'): continue
    WORKED += [(int(m.group(1), 16), int(m.group(2), 16)) for m in re.finditer(r'0x([0-9a-f]+)-0x([0-9a-f]+)', r['retail_range'].lower())]
def row_cat(r):
    a = int(r['addr'], 16)
    if any(lo <= a < hi for lo, hi in WORKED): return 'worked'
    return 'tail' if tail_tu(a) else 'queue'
def categories():
    """{addr: (category, run label, size)} of every unstarted row this queue knows (class rows outside SKIP, tables/file_runs.csv rows):
    category queue / worked / tail / not_run. scripts/work_coverage.py takes its class-run lines from here, so the totals agree."""
    out = {}
    for cls, rr in runs.items():
        for r in rr:
            if r['status'] == 'unstarted': out[r['addr']] = (row_cat(r), cls, int(r['size'] or 0))
    for name, rr in notruns.items():
        for r in rr:
            if r['status'] == 'unstarted': out[r['addr']] = ('not_run', name, int(r['size'] or 0))
    return out

def cluster(rows):
    """The rows of a run that lie together: the group with the most bytes when the rows are cut at every gap of 4 KB or more
    (make_brief.py's rule; a run's rows can be scattered: a stray constructor, a destructor in another file). -> (lo, hi, rows)"""
    rr = sorted(rows, key=lambda r: int(r['addr'], 16)); cl = [[rr[0]]]
    for r in rr[1:]:
        if int(r['addr'], 16) - int(cl[-1][-1]['addr'], 16) - int(cl[-1][-1]['size']) < 0x1000: cl[-1].append(r)
        else: cl.append([r])
    best = max(cl, key=lambda c: sum(int(r['size']) for r in c))
    return int(best[0]['addr'], 16), int(best[-1]['addr'], 16) + int(best[-1]['size']), best

def ranking(SMALL=1024, ALL=False):
    """-> (out, tails, wk): the queue rows in ranked order (score, label, open functions, bytes, small bytes, large functions, largest,
    named, lo, hi, matched elsewhere, rows in a recorded run), the Tribes-file rows, the worked rows. The printed queue and
    scripts/wave_items.py (2026-11-27) both use it."""
    out = []; tails = []; wk = []
    for cls, rr in runs.items():
        un = [r for r in rr if r['status'] == 'unstarted']
        if not un: continue
        cat = {r['addr']: row_cat(r) for r in un}
        w = [r for r in un if cat[r['addr']] == 'worked' and not ALL]
        t = [r for r in un if cat[r['addr']] == 'tail']
        q = [r for r in un if r not in w and r not in t]
        if w: wk.append((sum(int(r['size']) for r in w), cls, len(w), len(rr) - len(un), len(rr)))
        for tu in sorted({tail_tu(int(r['addr'], 16)) for r in t}):
            tt = [r for r in t if tail_tu(int(r['addr'], 16)) == tu]; a = [int(r['addr'], 16) for r in tt]
            tails.append((cls, len(tt), sum(int(r['size']) for r in tt), tu, min(a), max(a)))
        if not q: continue
        sz = [int(r['size']) for r in q]; a = [int(r['addr'], 16) for r in q]
        small = sum(x for x in sz if x <= SMALL); nlarge = sum(1 for x in sz if x > SMALL)
        out.append((small / (len(q) + 3 * nlarge), cls, len(q), sum(sz), small, nlarge, max(sz), sum(1 for r in q if r['name']), min(a), max(a),
                    len(rr) - len(un), len(w)))
    out.sort(key=lambda x: -x[4])
    return out, tails, wk

def open_rows(cls):
    """The unstarted rows of the run CLS that are in the queue (no recorded run covers them, no Tribes file is placed there)."""
    return [r for r in runs.get(cls, []) if r['status'] == 'unstarted' and row_cat(r) == 'queue']

if __name__ == '__main__':
    arg = lambda k, d: int(sys.argv[sys.argv.index(k) + 1]) if k in sys.argv else d
    SMALL, TOP, ALL = arg('--small', 1024), arg('--top', 30), '--all' in sys.argv
    out, tails, wk = ranking(SMALL, ALL)
    print('%-52s %5s %8s %8s %5s %7s %5s %s' % ('class run', 'funcs', 'bytes', 'small B', 'large', 'largest', 'named', 'range of the open rows'))
    for sc, cls, n, b, sm, nl, mx, nm, lo, hi, done, nw in out[:TOP]:
        print('%-52s %5d %8d %8d %5d %7d %5d %#x-%#x%s%s' % (cls[:52], n, b, sm, nl, mx, nm, lo, hi, '  (+%d matched elsewhere)' % done if done else '',
                                                           '  (+%d rows in a recorded run, below)' % nw if nw else ''))
    print('%d class runs with rows no recorded run covers (%d of them with stray matches); %d B, of it %d B in functions <= %d B'
          % (len(out), sum(1 for x in out if x[10]), sum(x[3] for x in out), sum(x[4] for x in out), SMALL))
    if wk:
        wk.sort(reverse=True)
        print('-- rows inside a recorded class run\'s range, code left (tables/class_runs.csv; open functions in tables/blockers.csv): %d runs, %d B'
              % (len(wk), sum(x[0] for x in wk)))
        for b, cls, n, done, allf in wk[:min(TOP, 6)]: print('   %-48s %4d left %7d B  (%d of %d functions matched)' % (cls[:48], n, b, done, allf))
    if tails:
        print('-- a Tribes file\'s code (placed by hand in tables/tribes_ranges.csv, or probably a file\'s tail by the gap_owner.py chain; back-port with that file, not a Starsiege-only run): %d runs, %d B'
              % (len(tails), sum(x[2] for x in tails)))
        for cls, n, b, tu, lo, hi in sorted(tails, key=lambda x: -x[2])[:TOP]:
            print('   %-48s %4d %7d B  %#x-%#x  %s' % (cls[:48], n, b, lo, hi, tu))
    print('-- not class runs (tables/not_class_runs.csv; left out of every count above): %d blocks' % len(NOT_RUNS))
    for lo, hi, name, why in NOT_RUNS:
        un = [r for r in notruns[name] if r['status'] == 'unstarted']
        print('   %#x-%#x %4d unstarted %6d B  %s: %s' % (lo, hi, len(un), sum(int(r['size']) for r in un), name, why))
