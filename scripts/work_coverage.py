#!/usr/bin/env python3
"""Audit of the work lists: which list shows each unstarted retail function, and what NO list shows (the blind bytes).

Why (owner, 2026-11-24: "make sure we aren't missing such obvious thing again"): grdRender.cpp stood in the tables as 1,044 B while it
is 21 KB, because every list took its sizes from one derived table (split_map.csv) and none said what it could not see. This tool
does the bookkeeping the lists lacked: the buckets below must add up to ALL unstarted bytes of tables/match_status.csv, and whatever
falls in a BLIND bucket is printed by range with its neighbours. session_start.py prints the summary line every session.

Part 1, buckets (every unstarted function is in exactly one):
  class run, not worked yet     class_queue.py's ranking (stray matches no longer hide a run: until 2026-11-24 one matched function
                                took a run out of the default view, 831,740 B = 62% of all unstarted code, found by this audit)
  class run, worked, code left  class_queue.py's section under the ranking (a recorded run of tables/class_runs.csv; blockers.csv)
  class run, Tribes tail        class_queue.py's "probably a Tribes file's tail" section (gap_owner chain)
  class row in a SKIP block     not code (stubs, RTTI descriptors: class_queue SKIP)
  (the four class-run lines come from class_queue.categories(), one row-level rule since 2026-11-26: the totals of the two scripts are equal)
  class row in a NOT_RUNS block a known file's inline/communal tail (tables/not_class_runs.csv, class_queue NOT_RUNS)
  Tribes file, not swapped      its named range; next_targets.py (top table with an object, else its gap_owner section)
  gap credited                  a '?gap' in the chain of a not-swapped Tribes file (gap_owner.py; next_targets.py prints it)
  BLIND: leftover in a swapped file's named range   no list ranks it (a blockers.csv address is marked)
  BLIND: gap without an owner   '?gap'/'?tail' rows no chain reaches
Part 2, second source for sizes (--sizes): for every Tribes file that is not swapped, the functions NAMED in retail (rows with its tu)
  against the function definitions in the Tribes source (regex count) and in Dynamix's June 1999 MSVC object of the same name
  (tables/msvc1999_symbols.csv). 'CUT SHORT?' when the named functions are under half of the smaller estimate: the file's range in
  split_map.csv probably ends early (grdRender: 4 named, 43 in the source, 233 symbols in the June object).
usage (repo root): python3 -I scripts/work_coverage.py [--sizes] [--blind N] [--gate] [--line] [--reports [TABLE]]
  --reports: Part 3, run reports with a records block and no tables/class_runs.csv row (see reports_without_row; also in --line).
  --line: the one summary line for session_start.py; --gate: score Part 2's flag on the swapped files (see GATE).
GATE (2026-11-24): Part 1 is bookkeeping: the bucket sum equals the unstarted total (asserted on every run). Part 2 (--gate, on the
swapped files that have an estimate; truth = functions in the file's split_verified range): 45 truly cut short (named under half of
verified), 34 flagged (76%), 11 missed (files with many inline/template functions the source count does not see); false flags 2 of 93.
Round 2 (2026-11-30, 134th): a not-swapped file whose named functions all lie in swapped files' split_verified ranges is not flagged
(mislabelled `tu` in match_status.csv): --gate output byte-identical before/after; not-swapped flags 7 -> 1 (main.cpp, a real case).
A hint list to look at, not a size."""
import csv, io, os, re, sys, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts'); import gap_owner as G
SKIP = [(0x4c598c, 0x4cac64)]          # as class_queue.py
NOT_RUNS = [(int(r['lo'], 16), int(r['hi'], 16)) for r in csv.DictReader(open(ROOT + '/tables/not_class_runs.csv', newline='', encoding='utf-8'))]   # class_queue NOT_RUNS (2026-11-26)

def recon_names():
    s = set()
    for d, _, fs in os.walk(ROOT + '/recon'):
        if '/.git' in d: continue
        for f in fs:
            if f.lower().endswith(('.cpp', '.asm')): s.add(G.norm(G.base(f)))
    return s

def src_defs(tu):
    """Number of member/global function definitions in the Tribes .cpp (crude: a line at column 0 that names X::y( or a plain
    name( and does not end with ';', followed by '{' within three lines)."""
    txt = G.tribes_source(tu)
    if not txt: return None
    L = txt.split('\n'); n = 0
    for i, l in enumerate(L):
        if not l or l[0] in ' \t#/{}*' or l.rstrip().endswith(';'): continue
        if not re.search(r'[\w>~\]]\s*\(', l) or re.match(r'(if|for|while|switch|return|typedef|namespace|class|struct|enum|extern)\b', l): continue
        if any('{' in x for x in L[i:i + 4]) and not any(x.rstrip().endswith(';') and '{' not in x for x in L[i:i + 2]): n += 1
    return n

_MS = None
def msvc_defs(tu):
    global _MS
    if _MS is None:
        _MS = collections.Counter(); p = ROOT + '/tables/msvc1999_symbols.csv'
        if os.path.exists(p):
            for r in csv.DictReader(open(p, newline='', encoding='utf-8', errors='replace')):
                if r['kind'] in ('member function', 'virtual function', 'constructor', 'destructor', 'operator', 'global function', 'static member function'):
                    _MS[os.path.basename(r['obj']).lower().replace('.obj', '')] += 1
    return _MS.get(G.base(tu)) or None

def audit():
    rows, _ = G.load()
    sw = {G.norm(n) for n in G.swapped_names()}
    rec = recon_names()
    credited = []                               # gap ranges in the chain of a not-swapped anchored file
    tails = G.chain_class_ranges()
    for i, r in enumerate(rows):
        if r['tu'] == '?gap' or r['tu'].startswith('class:') or r['kind'] not in ('engine', 'game'): continue
        if G.base(r['tu']) in sw: continue
        for j in G.chain(rows, i):
            if rows[j]['tu'] == '?gap': credited.append((rows[j]['a'], rows[j]['b'], r['tu']))
    credited += [(lo, hi, tu) for lo, hi, tu, _ in G.placed()]        # tables/tribes_ranges.csv (2026-11-27): a '?gap' inside a hand-placed Tribes file
    blk = open(ROOT + '/tables/blockers.csv', encoding='utf-8', errors='replace').read().lower()
    ms = list(csv.DictReader(open(ROOT + '/tables/match_status.csv', newline='', encoding='utf-8', errors='replace')))
    import class_queue as CQ                    # the ONE definition of what a class-run row is (2026-11-26; the two scripts' totals differed by 8,076 B)
    cat = CQ.categories()
    KEY = {'queue': 'class run, not worked yet (queue)', 'worked': 'class run, worked before, code left', 'tail': 'class run, Tribes tail',
           'not_run': 'class row in a NOT_RUNS block (a file\'s tail)'}
    B = collections.OrderedDict((k, [0, 0]) for k in (
        'class run, not worked yet (queue)', 'class run, worked before, code left', 'class run, Tribes tail', 'class row in a SKIP block (not code)', 'class row in a NOT_RUNS block (a file\'s tail)',
        'Tribes file not swapped, recon copy', 'Tribes file not swapped, NO recon copy', 'gap credited to a not-swapped file',
        'BLIND: leftover in a swapped file\'s named range', 'BLIND: gap without an owner'))
    FR = [(int(x['lo'], 16), int(x['hi'], 16)) for x in csv.DictReader(open(ROOT + '/tables/file_runs.csv', newline='', encoding='utf-8'))]
    blind = []; tot = [0, 0]
    for r in ms:
        if r['status'] != 'unstarted': continue
        a = int(r['addr'], 16); s = int(r['size'] or 0); t = r['tu']; tot[0] += 1; tot[1] += s
        if t.startswith('class:'):
            if any(lo <= a < hi for lo, hi in SKIP): k = 'class row in a SKIP block (not code)'
            else: k = KEY[cat[r['addr']][0]]
        elif t.startswith('?') and any(lo <= a < hi for lo, hi in FR): k = KEY[cat[r['addr']][0]] if r['addr'] in cat else 'class run, not worked yet (queue)'   # tables/file_runs.csv
        elif t.startswith('?'):
            own = next((tu for lo, hi, tu in credited if lo <= a < hi), None)
            k = 'gap credited to a not-swapped file' if own else 'BLIND: gap without an owner'
            if not own: blind.append((a, s, 'gap', '%x' % a in blk))
        else:
            n = G.base(t)
            if n in sw: k = 'BLIND: leftover in a swapped file\'s named range'; blind.append((a, s, n, '%x' % a in blk))
            else: k = 'Tribes file not swapped, recon copy' if n in rec else 'Tribes file not swapped, NO recon copy'
        B[k][0] += 1; B[k][1] += s
    assert sum(v[1] for v in B.values()) == tot[1] and sum(v[0] for v in B.values()) == tot[0]
    return B, blind, tot, rows, sw

def blind_ranges(blind, rows, sw):
    """Blind functions grouped by the split_map row they lie in -> (bytes, n, in blockers, label)."""
    g = collections.OrderedDict()
    isf = lambda r: r['tu'] != '?gap' and not r['tu'].startswith('class:') and r['kind'] in ('engine', 'game')
    for a, s, what, inb in sorted(blind):
        i = next((i for i, r in enumerate(rows) if r['a'] <= a < r['b']), None)
        if i is None: key = ('?', 0, 0, 'outside split_map')
        elif what == 'gap':
            p = next((rows[j] for j in range(i - 1, -1, -1) if isf(rows[j]) or rows[j]['tu'].startswith('class:')), None)
            n = next((rows[j] for j in range(i + 1, len(rows)) if isf(rows[j]) or rows[j]['tu'].startswith('class:')), None)
            f = lambda r: '-' if r is None else (os.path.basename(r['tu']) if isf(r) else r['tu'])[:34]
            key = ('gap', rows[i]['a'], rows[i]['b'], 'after %s, before %s' % (f(p), f(n)))
        else: key = (what, rows[i]['a'], rows[i]['b'], 'inside the named range of swapped file %s' % what)
        v = g.setdefault(key, [0, 0, 0]); v[0] += s; v[1] += 1; v[2] += inb
    return sorted(((v[0], v[1], v[2], k) for k, v in g.items()), reverse=True)

def sizes(only_flag=False, swapped=False):
    rows, _ = G.load(); sw = {G.norm(n) for n in G.swapped_names()}
    named = collections.Counter(); at = collections.defaultdict(list)
    for r in csv.DictReader(open(ROOT + '/tables/match_status.csv', newline='', encoding='utf-8', errors='replace')):
        if not r['tu'].startswith(('class:', '?')) and r['tu']: named[r['tu']] += 1; at[r['tu']].append(int(r['addr'], 16))
    # 2026-11-30 (134th): a not-swapped file whose named functions ALL lie inside swapped files' verified ranges is not cut short: its
    # functions were labelled with this Tribes file by a same-named function and live elsewhere (6 of the 7 flags of 2026-11-30:
    # FearGuiIRCView -> guiIRCView, f_base -> base, zedSParse -> itrinstance, obs/gRSfc -> gOGLSfc, session.OLD -> DNet, esfTrail -> simMarker).
    vr = [(int(r['text_start'], 16), int(r['text_end'], 16)) for r in csv.DictReader(open(ROOT + '/tables/split_verified.csv')) if r['text_start']]
    inside = lambda a: any(lo <= a < hi for lo, hi in vr)
    out = []; seen = set()
    for r in rows:
        tu = r['tu']
        if tu in seen or tu.startswith(('class:', '?')) or r['kind'] not in ('engine', 'game'): continue
        seen.add(tu)
        if (G.base(tu) in sw) != swapped: continue
        sd, md = src_defs(tu), msvc_defs(tu); est = [x for x in (sd, md) if x]
        flag = bool(est) and named[tu] * 2 < min(est) and not (not swapped and at[tu] and all(inside(x) for x in at[tu]))
        if only_flag and not flag: continue
        out.append((tu, named[tu], sd, md, flag))
    return out

def gate():
    """Part 2 on the swapped files: truth = the functions of split_verified's range of the file. A file is truly cut short when its
    named functions are under half of the verified ones; does the flag (named*2 < min(source, June object)) find those, and how often
    does it fire on a file that is not cut short?"""
    ver = collections.defaultdict(lambda: [1 << 32, 0])
    for r in csv.DictReader(open(ROOT + '/tables/split_verified.csv')):
        if r['text_start']:
            v = ver[G.norm(G.base(r['file']))]; v[0] = min(v[0], int(r['text_start'], 16)); v[1] = max(v[1], int(r['text_end'], 16))
    addrs = sorted(int(r['addr'], 16) for r in csv.DictReader(open(ROOT + '/tables/match_status.csv', newline='', encoding='utf-8', errors='replace')))
    import bisect
    tp = fp = fn = tn = 0; miss = []
    for tu, nm, sd, md, flag in sizes(swapped=True):
        n = G.base(tu)
        if n not in ver or not (sd or md): continue
        truth = bisect.bisect_left(addrs, ver[n][1]) - bisect.bisect_left(addrs, ver[n][0])
        cut = nm * 2 < truth
        if cut and flag: tp += 1
        elif cut: fn += 1; miss.append('%s named %d, verified %d, source %s, June %s' % (n, nm, truth, sd, md))
        elif flag: fp += 1
        else: tn += 1
    print('Part 2 gate on swapped files with an estimate: truly cut short (named < half of verified) %d; flagged %d of them (%.0f%%), missed %d; '
          'false flags %d of %d not cut short' % (tp + fn, tp, 100.0 * tp / max(tp + fn, 1), fn, fp, fp + tn))
    for m in miss[:6]: print('  missed:', m)

def reports_without_row(table=None, later=None):
    """Part 3 (2026-11-26): class-run reports (recon/notes/reports/*.md with a ```records block, the form since 2026-11-25) whose file name
    is in no cell of tables/class_runs.csv. class_queue.py decides "worked" from that table's ranges alone, so a run without a row stays in the
    queue as not worked (found 2026-11-26: Flyer, HudBase, FearPlugin and 11 more headed the queue after their runs; record_run.py writes
    the row only from a `class_run:` record, and 15 of 16 reports had none). `table` = another copy of the table (the gate).
    GATE (2026-11-26, one round): on the committed table before the rows were written (git show 213ebcb:tables/class_runs.csv) it names the
    same 14 reports a shell loop found (datreg actev camEasy hudbase intdmg ircconn camfly chatsch fearplug flyer weaparr combo ticker
    textedit); on the table with the rows: none. 14 of 14, no false name.
    2026-12-01 (140th): reports with only a `not_run` record are left out (renderimage_2026-12-01.md was a false flag; it is in
    tables/not_class_runs.csv). Check: 1 flagged before, 0 after; the 14-report gate is unchanged (each of those has a class_run record).
    2026-12-03 (158th): a report whose class_run `file:` (path and " (...)" note dropped, case kept) already names a row's file is a later
    pass of that row (STATUS 157th: "later passes, no new row") and goes into `later` (printed by name), not the list. Check: 4 flagged
    before (vehaip2j, wb_projectile2, wf_hudmtr, wf_nav), 0 after, the same 4 named as later passes; on the 213ebcb table the old and new
    code both name the same 140 reports, 0 later passes (that table's 14 gate names no longer come up with either code)."""
    import glob
    t = open(table or ROOT + '/tables/class_runs.csv', errors='replace').read()
    out = []
    key = lambda f: os.path.basename(f.split(' (')[0].strip())
    rowfiles = {key(r['file']) for r in csv.DictReader(io.StringIO(t))}
    for p in sorted(glob.glob(ROOT + '/recon/notes/reports/*.md')):
        txt = open(p, errors='replace').read()
        # a report whose records hold no `class_run` (only `not_run`, which record_run.py writes to tables/not_class_runs.csv) needs no row
        if os.path.basename(p) not in t and re.search(r'^```records', txt, re.M) and re.search(r'^class_run\s*$', txt, re.M):
            m = re.search(r'^class_run\s*\n(?:  .*\n)*?  file:\s*(.+)$', txt, re.M)
            (later if later is not None and m and key(m.group(1)) in rowfiles else out).append(os.path.basename(p))
    return out

if __name__ == '__main__':
    if '--reports' in sys.argv:                                   # --reports [TABLE]: the list alone (seconds; no audit)
        i = sys.argv.index('--reports'); lt = []; nr = reports_without_row(sys.argv[i + 1] if len(sys.argv) > i + 1 else None, lt)
        print('run reports without a tables/class_runs.csv row: %d%s; later passes of a row (left out): %d%s' % (len(nr), (' (%s)' % ', '.join(nr)) if nr else '',
              len(lt), (' (%s)' % ', '.join(lt)) if lt else '')); sys.exit()
    if '--gate' in sys.argv: gate(); sys.exit()
    B, blind, tot, rows, sw = audit()
    bb = sum(v[1] for k, v in B.items() if k.startswith('BLIND')); br = blind_ranges(blind, rows, sw)
    fl = sizes(only_flag=True)
    if '--line' in sys.argv:
        print('unstarted %d B: BLIND (in no work list) %d B in %d ranges, largest %d B%s; class runs: queue %d B, worked with code left %d B; '
              'Tribes files flagged CUT SHORT? %d (%s); run reports without a class_runs.csv row: %s' % (tot[1], bb, len(br), br[0][0] if br else 0,
              (' (%s)' % br[0][3][3][:60]) if br else '', B['class run, not worked yet (queue)'][1], B['class run, worked before, code left'][1], len(fl),
              ', '.join(os.path.basename(f[0]) for f in fl[:6]), (lambda lt: (lambda nr: '%d%s; later passes of a row (left out): %d' % (len(nr), (' (%s)' % ', '.join(nr)) if nr else '', len(lt)))(reports_without_row(None, lt)))([])))
        sys.exit()
    print('== unstarted code by the work list that shows it (%d functions, %d B; the buckets add up to it)' % tuple(tot))
    for k, v in B.items(): print('  %-52s %5d %9d B  %5.1f%%' % (k, v[0], v[1], 100.0 * v[1] / max(tot[1], 1)))
    _bi = sys.argv.index('--blind') + 1 if '--blind' in sys.argv else 0   # 2026-11-30: a bare --blind (no number) crashed; it now means 12
    n = int(sys.argv[_bi]) if _bi and _bi < len(sys.argv) and sys.argv[_bi].isdigit() else 12
    print('== BLIND ranges, largest first (bytes, functions, of them named in blockers.csv, where)')
    for b, c, ib, k in br[:n]: print('  %6d B %3d fn %2d blk  0x%x-0x%x  %s' % (b, c, ib, k[1], k[2], k[3]))
    if len(br) > n: print('  ... %d more ranges, %d B' % (len(br) - n, sum(x[0] for x in br[n:])))
    print('== Tribes files not swapped whose named functions are under half of a second estimate (CUT SHORT?): %d' % len(fl))
    rowsz = sizes() if '--sizes' in sys.argv else fl
    print('  %-44s %5s %6s %5s' % ('file', 'named', 'source', 'June'))
    for tu, nm, sd, md, flag in sorted(rowsz, key=lambda x: -(x[2] or x[3] or 0)):
        print('  %-44s %5d %6s %5s %s' % (tu[-44:], nm, sd if sd is not None else '-', md or '-', 'CUT SHORT?' if flag else ''))
