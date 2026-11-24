"""Work queue for Starsiege-only code (plan §6a): class runs of tables/match_status.csv (tu 'class:...') ranked by how cheaply their
bytes can be matched. Per run: unstarted functions and bytes, the bytes in functions of at most --small B (default 1024), the largest
function, named functions, and a cost score = small bytes / (functions + 3 * large functions). Large (> --small) functions such as the
47 KB ESBasePlugin::consoleCallback are counted apart: one difference fails the whole function, so they are not pilot material.
Known blocks that are not a class's code (WORK_PACKAGES §4a "class_queue mislabels", fixed 2026-11-23): rows inside SKIP are left out of
every count and range (0x4c598c-0x4c5d2c: 8-byte stubs, one per GUI class, that made every GUI range start at 0x4c5xxx;
0x4c5d2c-0x4cac64: Borland RTTI type descriptors, data in _TEXT); runs mostly inside RELABEL are shown under that name.
Checked: the top rows before/after against blockmap and the RTTI sizes (2026-11-22/23).
usage: python3 -I scripts/class_queue.py [--small N] [--top N] [--all]   (--all: include runs that are partly started)"""
import csv, os, sys, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
arg = lambda k, d: int(sys.argv[sys.argv.index(k) + 1]) if k in sys.argv else d
SMALL, TOP = arg('--small', 1024), arg('--top', 30)
SKIP = [(0x4c598c, 0x4cac64)]
RELABEL = [(0x49c4c4, 0x4a1bfc, 'Herc float file (not ESPluginInstance; blocked)')]
runs = collections.defaultdict(list)
for r in csv.DictReader(open(ROOT + '/tables/match_status.csv', newline='', encoding='utf-8', errors='replace')):
    a = int(r['addr'], 16)
    if any(lo <= a < hi for lo, hi in SKIP): continue
    if r['tu'].startswith('class:'): runs[r['tu'][6:]].append(r)
for lo, hi, name in RELABEL:
    for cls in list(runs):
        inside = [r for r in runs[cls] if lo <= int(r['addr'], 16) < hi]
        if len(inside) * 2 > len(runs[cls]): runs[name + ' [' + cls + ']'] = runs.pop(cls)
# Class runs that are probably the tail of a Tribes file (scripts/gap_owner.py chain, gate 76% on the swapped files, 2026-11-24): the
# split map ends a file at its last NAMED function and class rows took the rest (Sfx::Manager = Tribes soundFX.cpp, 6 KB). Listed apart:
# they are back-ports (skill backport), not Starsiege-only runs. Check the Tribes file before taking one.
sys.path.insert(0, ROOT + '/scripts'); import gap_owner
TRIBES_TAIL = gap_owner.chain_class_ranges()
def tribes_tail(rr):
    hit = collections.Counter(tu for r in rr for lo, hi, tu in TRIBES_TAIL if lo <= int(r['addr'], 16) < hi)
    tu, n = hit.most_common(1)[0] if hit else ('', 0)
    return tu if n * 2 > len(rr) else ''
out = []; tails = []
for cls, rr in runs.items():
    un = [r for r in rr if r['status'] == 'unstarted']
    if not un or (len(un) < len(rr) and '--all' not in sys.argv): continue
    sz = [int(r['size']) for r in un]
    small = sum(s for s in sz if s <= SMALL); nlarge = sum(1 for s in sz if s > SMALL)
    a = [int(r['addr'], 16) for r in rr]
    tt = tribes_tail(rr)
    if tt: tails.append((cls, len(un), sum(sz), tt, min(a), max(a))); continue
    out.append((small / (len(un) + 3 * nlarge), cls, len(un), sum(sz), small, nlarge, max(sz), sum(1 for r in un if r['name']), min(a), max(a)))
out.sort(key=lambda x: -x[4])
print('%-52s %5s %8s %8s %5s %7s %5s %s' % ('class run', 'funcs', 'bytes', 'small B', 'large', 'largest', 'named', 'range'))
for sc, cls, n, b, sm, nl, mx, nm, lo, hi in out[:TOP]:
    print('%-52s %5d %8d %8d %5d %7d %5d %#x-%#x' % (cls[:52], n, b, sm, nl, mx, nm, lo, hi))
print('%d class runs untouched; %d B, of it %d B in functions <= %d B' % (len(out), sum(x[3] for x in out), sum(x[4] for x in out), SMALL))
if tails:
    print('-- probably a Tribes file\'s tail (gap_owner.py chain; back-port with that file, not a Starsiege-only run): %d runs, %d B'
          % (len(tails), sum(t[2] for t in tails)))
    for cls, n, b, tu, lo, hi in sorted(tails, key=lambda t: -t[2])[:TOP]:
        print('   %-48s %4d %7d B  %#x-%#x  %s' % (cls[:48], n, b, lo, hi, tu))

