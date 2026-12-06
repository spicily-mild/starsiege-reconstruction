"""Gate for scripts/symfind.py (2026-12-06). Truth: swapped files (the public at text address + offset IS the function at that address).
usage: python3 -I scripts/probes/symfind_gate.py [EVERY=20]
Takes every EVERY-th active line of tools/swaps.txt (object work/m4/<stem>.obj, source recon/..), and for every _TEXT public asks
find(obj, addr, name=<the tables' name for addr>, size=<table size>, src=source, placement=False) (way 1 hidden). Score per way:
right / wrong / none. Gate: wrong = 0 for ways 2-4 (src-comment, name*, bytes), wrong <= 1 percent overall, none <= 10 percent.
  python3 -I scripts/probes/symfind_gate.py --rows   (needs SS_WORK; compiles ~150 sources, minutes)  part 2: the rows the other tools skipped
Part 2 (--rows, informational: no pass/fail): rows of the funcdiff flips set (twins SAME-SHAPE of second_tier, draft_same_shape of
open_ranges*2026-12-05.csv, functional.csv), all twin rows of second_tier, and the sym_by=best rows of tables/draft_classes.csv are
compiled into $SS_WORK/rows and asked by symfind; prints the count per way, and for the draft rows the agreement with the symbol
draft_classes chose. Rows whose source is missing or does not compile are counted.
Prints one line per way, the none reasons, the wrong cases, the left-out line, and GATE PASSED / GATE FAILED (n)."""
import collections, os, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, ROOT + '/scripts')
import symfind as sf

def rows_main():
    import csv, glob, shutil, subprocess, json
    from concurrent.futures import ThreadPoolExecutor
    import calibrate as c
    W = ROOT + '/' + os.environ.get('SS_WORK', 'work/t191/symfind') + '/rows'; os.makedirs(W, exist_ok=True)
    left = collections.Counter(); T = []                    # (set, addr, size, name, src, known symbol)
    last = {r['addr']: r for r in csv.DictReader(open(ROOT + '/recon/twins/results.csv'))}
    rn = {r['addr']: r['best_name'] for r in csv.DictReader(open(ROOT + '/tables/function_names_retail.csv'))}
    for r in csv.DictReader(open(ROOT + '/tables/second_tier.csv')):
        if r['source'] == 'twin': T.append(('twin', r['addr'], r['size'], r['symbol'], 'recon/twins/%s.cpp' % r['file'], None))
    for f in glob.glob(ROOT + '/recon/notes/reports/open_ranges*2026-12-05.csv'):
        for r in csv.DictReader(open(f)):
            if r['state'] == 'draft_same_shape' and r['file'].endswith('.cpp'): T.append(('draft_same_shape', r['addr'], r['size'], r['name'], r['file'], None))
    for r in csv.DictReader(open(ROOT + '/tables/functional.csv')): T.append(('functional', r['addr'], '', rn.get(r['addr'], ''), r['file'], None))
    for r in csv.DictReader(open(ROOT + '/tables/draft_classes.csv')):
        if r['sym_by'] == 'best': T.append(('draft-best', r['addr'], r['size'], r['name'], r['file'], r['symbol']))
    srcs = sorted({t[4] for t in T}); objs = {}
    def comp(i_s):
        i, sf_ = i_s; src = ROOT + '/' + sf_
        if not os.path.exists(src): return sf_, None
        d = '%s/%d/code' % (W, i); os.makedirs(d, exist_ok=True); cp = d + '/' + os.path.basename(src)
        if not os.path.exists(cp): shutil.copy(src, cp)
        for _ in (1, 2):
            try: return sf_, c.compile_at(cp, '%s/%d/o' % (W, i), c.BASE)
            except subprocess.TimeoutExpired: pass
        return sf_, 'timeout'
    with ThreadPoolExecutor(3) as tp: objs = dict(tp.map(comp, list(enumerate(srcs))))
    cnt = collections.Counter(); dis = []
    for st, ad, sz, nm, sfile, known in T:
        o = objs.get(sfile)
        if not o or o == 'timeout': left['%s: %s' % (st, 'source missing or compile error' if not o else 'compile timeout')] += 1; continue
        s, how, cand = sf.find(o, ad, nm or None, int(sz) if sz else None, ROOT + '/' + sfile)
        cnt[(st, how.split(':')[0] if s else how)] += 1
        if known and s != known: dis.append((ad, nm[:40], known[:45], (s or '-')[:45], how))
    for k, v in sorted(cnt.items()): print('%-18s %-34s %d' % (k[0], k[1], v))
    for d in dis: print('DISAGREE', *d)
    print('rows %d of %d sources; left out: %s' % (len(T), len(srcs), ', '.join('%s %d' % kv for kv in left.items()) or 'nothing'))

if '--rows' in sys.argv:
    rows_main(); sys.exit(0)
every = int(sys.argv[1]) if len(sys.argv) > 1 else 20
lines = []
for ln in open(ROOT + '/tools/swaps.txt'):
    p = ln.split('#')[0].split()
    if len(p) >= 2 and p[0].endswith('.cpp'): lines.append(p)
sel = lines[::every]
left = collections.Counter(); score = collections.defaultdict(lambda: [0, 0, 0]); reasons = collections.Counter(); bad = []
tot = 0; names = sf._tables()
for p in sel:
    src = ROOT + '/' + p[0]; obj = '%s/work/m4/%s.obj' % (ROOT, os.path.basename(p[0])[:-4])
    if not os.path.exists(obj): left['no object in work/m4'] += 1; continue
    if not os.path.exists(src): left['source missing'] += 1; continue
    try: text = int(p[1], 16)
    except ValueError: left['bad text address'] += 1; continue
    pubs, seg, fix = sf._publics(obj)
    if not pubs: left['object without _TEXT publics'] += 1; continue
    for n, o, e in pubs:
        a = text + o; tot += 1
        nl = names.get(a, [])
        s, how, cand = sf.find(obj, a, nl[0] if nl else None, sf._C['sizes'].get(a), src, placement=False)
        w = how.split(':')[0]
        if s is None: score[w][2] += 1; reasons[how + (' (no name)' if not nl else '')] += 1; continue
        if s == n: score[w][0] += 1
        else: score[w][1] += 1; bad.append('%s %s %s truth %s got %s' % (p[0], hex(a), how, n[:40], s[:40]))
R = W = N = 0
for w in sorted(score):
    r, wr, no = score[w]; print('way %-12s right %5d wrong %3d none %4d' % (w, r, wr, no)); R += r; W += wr; N += no
for k, v in reasons.most_common(): print('none reason: %-40s %d' % (k, v))
for b in bad[:40]: print('WRONG', b)
fail = 0
for w in score:
    if w in ('src-comment', 'name', 'name-noargs', 'name-last', 'bytes') and score[w][1]: fail += 1
if tot and 100.0 * W / tot > 1: fail += 1
if tot and 100.0 * N / tot > 10: fail += 1
print('total %d publics of %d files (every %d of %d lines): right %d wrong %d (%.2f%%) none %d (%.1f%%)' % (tot, len(sel), every, len(lines), R, W, 100.0 * W / max(tot, 1), N, 100.0 * N / max(tot, 1)))
print('left out: ' + (', '.join('%s %d' % kv for kv in left.items()) or 'nothing') + '; none counted above, no row dropped silently')
print('GATE PASSED' if not fail else 'GATE FAILED (%d)' % fail)
