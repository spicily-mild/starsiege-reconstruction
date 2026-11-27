#!/usr/bin/env python3
"""Probable owner of the unlabelled code in tables/split_map.csv gaps: a Tribes file whose range was cut short.

Why (2026-11-24): split_text.py draws a file's range from its first to its last NAMED function. A file that never compiled gets names
only from strings or an ordered fit, so its range can end early and the rest of its code lies in the next '?gap' row. grdRender.cpp
was counted as 1,044 B (4 functions) while it is 0x5e4070-0x5e9380, 49 functions, 21,264 B; gOGLTx 3,540 B against about 12 KB.
Every ranking that took a file's size from its split_map range (next_targets.py lists only compiled files) missed this.

Rule (the CHAIN): after a not-swapped anchored file, the rows up to the next other file -- '?gap' rows and 'class:' rows whose
classes the Tribes file names -- are credited to it with their unstarted bytes (tables/match_status.csv). Class runs take file tails
too: of the swapped files the class row right after a cut-short range belonged to that file 14 times (simsky -> class:SimSky, ...).
Limits: a file with any part swapped is left out (its leftovers are not credited); only the code after a range, not before it.
This is a hint for ranking, never a file bound: decide bounds from retail (blockmap.py, the starsiege-only skill's file-bounds steps).

usage (repo root): python3 -I scripts/gap_owner.py [--min BYTES] [--gate]
  default: files not swapped with their anchored bytes and the gap bytes credited to them (probable), largest first (--min 1000)
  --gate:  score the rule on the swapped files: for each anchored file range that ends before the verified end of the same file
           (tables/split_verified.csv, parts merged by name), is the code past the anchored end in the gap that follows?
GATE (2026-11-24, --gate, truth = tables/split_verified.csv of the swapped files, parts merged): 103 anchored ranges of swapped files
end before their file's verified end; the true end lies inside the chain for 78 (76%), and the chain runs past the true end by a
median of 52 B (max 24,884 B: one outlier). Round 1 (a class row counted only when the file defines A::x) covered 70 (68%); round 2
(the file names the class) 78 (76%). Two rounds spent (tool rule): a hint with a lower bound of 76% on the swapped files.

Placed by hand (2026-11-27): tables/tribes_ranges.csv (lo, hi, tribes_file, evidence) holds retail ranges that ARE a Tribes file's code
although split_map.csv anchors no function of the file there (a file that does not compile gets no anchor; its code then sits under the
class row before it). First row: itrcollision.cpp 0x5fe430-0x600954, queued as the class run "Persistent::TaggedClass<ITRLighting>" until
the makefile's object order showed the file (scripts/probes/makefile_holes.py finds such holes). placed() returns the rows whose file
is not swapped; credit() lists them like anchored files, chain_class_ranges() puts them BEFORE the chain hint (a decision beats a hint).
credit() also gives `open` = the unstarted bytes inside the anchored ranges: 8 of the 11 "not swapped" files of 2026-11-27 had none (their
code is in the relink through a file of another name: FearGuiIRCView.cpp, f_base.cpp, zedSParse.cpp, gRSfc.cpp, m_matf.asm, ...)."""
import csv, os, re, sys, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

def base(p):
    n = os.path.basename(p).lower()
    n = re.sub(r'\.(cpp|asm|c)$', '', n)
    return n

def swapped_names():
    s = set()
    for l in open(ROOT + '/tools/swaps.txt'):
        if l.lstrip().startswith('#'): continue
        m = re.search(r'recon/\S+/(\w+)\.(cpp|asm)', l)
        if m: s.add(m.group(1).lower())
    return s

def norm(n):  # partial files: name_p2, name_p2a, name_m3 -> name
    return re.sub(r'_(p|m)\d+[a-z0-9]*$', '', n)

def load():
    rows = [r for r in csv.DictReader(open(ROOT + '/tables/split_map.csv')) if r['section'] == '.text']
    for r in rows: r['a'], r['b'] = int(r['start'], 16), int(r['end'], 16)
    rows.sort(key=lambda r: r['a'])
    st = [(int(r['addr'], 16), r['status'], int(r['size'] or 0)) for r in csv.DictReader(open(ROOT + '/tables/match_status.csv'))]
    return rows, st

MENTION = r'\b%s\b'   # round 2: the file names the class (round 1, a definition A::, covered 68%)
_SRC = None
def tribes_source(tu):
    """Text of the Tribes file a split_map tu names (case-insensitive path under tribes/), or ''."""
    global _SRC
    if _SRC is None:
        _SRC = {}
        for d, _, fs in os.walk(ROOT + '/tribes'):
            for f in fs:
                if f.lower().endswith(('.cpp', '.c', '.h')): _SRC.setdefault(base(f), []).append(os.path.join(d, f))
    txt = ''
    for f in _SRC.get(base(tu), []):
        try: txt += open(f, encoding='latin-1').read()
        except OSError: pass
    h = base(tu)          # the file's own header too (grdRender.cpp -> grdRender.h): classes are declared there
    return txt

def class_in_file(row, tu):
    """True when every class a 'class:A+B' row names has a member defined in the Tribes file (A::x)."""
    if not row['tu'].startswith('class:'): return False
    txt = tribes_source(tu)
    if not txt: return False
    for c in row['tu'][6:].split('+'):
        last = c.split('::')[-1]
        if not re.search(MENTION % re.escape(last), txt): return False
    return True

def unstarted(st, a, b): return sum(s for x, t, s in st if a <= x < b and t == 'unstarted')

def placed():
    """[(lo, hi, tribes_file, evidence)] of tables/tribes_ranges.csv whose file no swaps line names (see the docstring)."""
    p = ROOT + '/tables/tribes_ranges.csv'
    if not os.path.exists(p): return []
    sw = {norm(n) for n in swapped_names()}
    return [(int(r['lo'], 16), int(r['hi'], 16), r['tribes_file'], r['evidence']) for r in csv.DictReader(open(p, newline='', encoding='utf-8'))
            if norm(base(r['tribes_file'])) not in sw]

def credit():
    """Not-swapped anchored files -> anchored bytes, plus the unstarted bytes of their chain (gaps and class rows the file names)."""
    rows, st = load()
    sw = {norm(n) for n in swapped_names()}
    files = collections.OrderedDict()
    for i, r in enumerate(rows):
        if r['tu'] == '?gap' or r['tu'].startswith('class:') or r['kind'] not in ('engine', 'game'): continue
        n = base(r['tu'])
        if n in sw: continue
        f = files.setdefault(n, dict(anch=0, gap=0, gaps=[], tu=r['tu'], open=0, ranges=[], placed=False))
        f['anch'] += r['b'] - r['a']; f['open'] += unstarted(st, r['a'], r['b']); f['ranges'].append((r['a'], r['b']))
        for j in chain(rows, i):
            c = rows[j]
            if c['tu'] == r['tu']: continue
            u = unstarted(st, c['a'], c['b'])
            if u: f['gap'] += u; f['gaps'].append('%s 0x%x-0x%x %d B' % ('gap' if c['tu'] == '?gap' else c['tu'][:30], c['a'], c['b'], u))
    for lo, hi, tu, _ in placed():                      # tables/tribes_ranges.csv: a file no split_map row anchors
        f = files.setdefault(base(tu), dict(anch=0, gap=0, gaps=[], tu=tu, open=0, ranges=[], placed=False))
        f['anch'] += hi - lo; f['open'] += unstarted(st, lo, hi); f['ranges'].append((lo, hi)); f['placed'] = True
    return files

def chain_class_ranges():
    """[(start, end, tribes_tu)] of the 'class:' rows in the chain of ANY anchored file (swapped or not): class runs that are
    probably a Tribes file's tail (class_queue.py lists them apart). Same gate as the chain (76%)."""
    rows, _ = load(); out = [(lo, hi, tu) for lo, hi, tu, _ in placed()]
    for i, r in enumerate(rows):
        if r['tu'] == '?gap' or r['tu'].startswith('class:') or r['kind'] not in ('engine', 'game'): continue
        for j in chain(rows, i):
            if rows[j]['tu'].startswith('class:'): out.append((rows[j]['a'], rows[j]['b'], r['tu']))
    return out

def gate():
    rows, st = load()
    ver = collections.defaultdict(lambda: [1 << 32, 0])
    for r in csv.DictReader(open(ROOT + '/tables/split_verified.csv')):
        if not r['text_start']: continue
        n = norm(base(r['file'])); v = ver[n]
        v[0] = min(v[0], int(r['text_start'], 16)); v[1] = max(v[1], int(r['text_end'], 16))
    short = ok = okc = part = 0; bad = []
    for i, r in enumerate(rows):
        if r['tu'] == '?gap' or r['kind'] not in ('engine', 'game'): continue
        n = base(r['tu'])
        if n not in ver: continue
        vend = ver[n][1]
        if vend <= r['b'] + 4: continue          # range not cut short at its end
        short += 1
        nxt = rows[i + 1] if i + 1 < len(rows) else None
        if nxt is not None and nxt['tu'] == '?gap' and nxt['a'] <= r['b'] + 4 and vend <= nxt['b'] + 4: ok += 1
        elif nxt is not None and class_in_file(nxt, r['tu']) and vend <= nxt['b'] + 4: okc += 1
        elif nxt is not None and (nxt['tu'] == '?gap' or class_in_file(nxt, r['tu'])): part += 1; bad.append('PART ' + '%s anchored end 0x%x, verified end 0x%x, next row %s ends 0x%x' % (n, r['b'], vend, nxt['tu'], nxt['b']))
        else: bad.append('%s anchored end 0x%x, verified end 0x%x, next row %s' % (n, r['b'], vend, nxt['tu'] if nxt else '-'))
    print_chain_gate(rows, ver)
    print('anchored ranges of swapped files cut short at the end: %d; missing code wholly in the next row: gap %d, class row of the same file %d '
          '(together %.0f%%); next row is a gap/class of the file but the code runs past it: %d; other next row: %d'
          % (short, ok, okc, 100.0 * (ok + okc) / max(short, 1), part, short - ok - okc - part))
    for b in bad[:15]: print('  miss:', b)

def chain(rows, i):
    """Rows after anchored row i that may hold the rest of its file: gaps and class rows whose classes the Tribes file defines,
    up to the first other row (an anchored file, a lib, or a class of another file). -> list of row indexes."""
    tu = rows[i]['tu']; out = []
    for j in range(i + 1, len(rows)):
        r = rows[j]
        if r['tu'] == tu: out.append(j); continue          # the same file anchored again further on
        if r['tu'] == '?gap' or class_in_file(r, tu): out.append(j); continue
        break
    return out

def print_chain_gate(rows, ver):
    short = cov = 0; over = []; miss = []
    for i, r in enumerate(rows):
        if r['tu'] == '?gap' or r['kind'] not in ('engine', 'game'): continue
        n = base(r['tu'])
        if n not in ver or ver[n][1] <= r['b'] + 4: continue
        if i + 1 < len(rows) and rows[i + 1]['tu'] == r['tu']: continue   # a later anchored row of the same file is the real end
        short += 1; ch = chain(rows, i); end = rows[ch[-1]]['b'] if ch else r['b']
        if ver[base(r['tu'])][1] <= end + 4: cov += 1; over.append(end - ver[n][1])
        else: miss.append('%s verified end 0x%x past chain end 0x%x' % (n, ver[n][1], end))
    over.sort()
    print('CHAIN rule: cut-short ranges %d; true end inside the chain %d (%.0f%%); chain past the true end: median %d B, max %d B'
          % (short, cov, 100.0 * cov / max(short, 1), over[len(over) // 2] if over else 0, over[-1] if over else 0))
    for m in miss[:8]: print('  chain miss:', m)

if __name__ == '__main__':
    if '--gate' in sys.argv: gate(); sys.exit()
    mn = int(sys.argv[sys.argv.index('--min') + 1]) if '--min' in sys.argv else 1000
    out = sorted(credit().items(), key=lambda kv: -(kv[1]['anch'] + kv[1]['gap']))
    print('%-28s %8s %9s %9s %9s  %s' % ('file (not swapped)', 'anchored', 'unstarted', 'gap(prob)', 'total', 'ranges; gaps credited'))
    cut = [(k, v) for k, v in out if v['gap'] + v['anch'] < mn]
    for k, v in out:
        if v['gap'] + v['anch'] < mn: continue
        print('%-28s %8d %9d %9d %9d  %s%s; %s' % (k[:28], v['anch'], v['open'], v['gap'], v['anch'] + v['gap'], 'PLACED BY HAND ' if v['placed'] else '',
              ' '.join('0x%x-0x%x' % x for x in v['ranges']), '; '.join(v['gaps'])[:120]))
    if cut: print('left out (under --min %d B): %d files, %d B anchored, %d B of it unstarted: %s' % (mn, len(cut), sum(v['anch'] for _, v in cut),
                  sum(v['open'] for _, v in cut), ', '.join('%s %d' % (k, v['anch']) for k, v in cut)))
