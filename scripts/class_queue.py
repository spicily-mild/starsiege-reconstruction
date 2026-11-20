"""Work queue for Starsiege-only code (plan §6a): class runs of tables/match_status.csv (tu 'class:...') ranked by how cheaply their
bytes can be matched. Per run: unstarted functions and bytes, the bytes in functions of at most --small B (default 1024), the largest
function, named functions, and a cost score = small bytes / (functions + 3 * large functions). Large (> --small) functions such as the
47 KB ESBasePlugin::consoleCallback are counted apart: one difference fails the whole function, so they are not pilot material.
usage: python3 -I scripts/class_queue.py [--small N] [--top N] [--all]   (--all: include runs that are partly started)"""
import csv, os, sys, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
arg = lambda k, d: int(sys.argv[sys.argv.index(k) + 1]) if k in sys.argv else d
SMALL, TOP = arg('--small', 1024), arg('--top', 30)
runs = collections.defaultdict(list)
for r in csv.DictReader(open(ROOT + '/tables/match_status.csv', newline='', encoding='utf-8', errors='replace')):
    if r['tu'].startswith('class:'): runs[r['tu'][6:]].append(r)
out = []
for cls, rr in runs.items():
    un = [r for r in rr if r['status'] == 'unstarted']
    if not un or (len(un) < len(rr) and '--all' not in sys.argv): continue
    sz = [int(r['size']) for r in un]
    small = sum(s for s in sz if s <= SMALL); nlarge = sum(1 for s in sz if s > SMALL)
    a = [int(r['addr'], 16) for r in rr]
    out.append((small / (len(un) + 3 * nlarge), cls, len(un), sum(sz), small, nlarge, max(sz), sum(1 for r in un if r['name']), min(a), max(a)))
out.sort(key=lambda x: -x[4])
print('%-52s %5s %8s %8s %5s %7s %5s %s' % ('class run', 'funcs', 'bytes', 'small B', 'large', 'largest', 'named', 'range'))
for sc, cls, n, b, sm, nl, mx, nm, lo, hi in out[:TOP]:
    print('%-52s %5d %8d %8d %5d %7d %5d %#x-%#x' % (cls[:52], n, b, sm, nl, mx, nm, lo, hi))
print('%d class runs untouched; %d B, of it %d B in functions <= %d B' % (len(out), sum(x[3] for x in out), sum(x[4] for x in out), SMALL))
