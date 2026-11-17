"""Split map for the retail exe's .data (plan section 2.5), stage A: which object file owns which data bytes.

usage: python3 -I scripts/split_data.py <out1000 dir>        (run after split_text.py + split_gaps.py; repo root)
reads  tables/split_map.csv (code ranges), <out1000>/strrefs.csv, datarefs.csv, functions.csv
writes tables/split_map_data.csv   tu, section, start, end, kind, confidence, note

Basis (checked on objects compiled here: scripts/calibrate.py outputs): inside one module's _DATA the initialised
variables come first and the string-literal pool after them, and the linker places modules' _DATA in link order. So
  * a string referenced by exactly one code range belongs to that range's object (12 strings are shared across files:
    the linker merged them; they are ignored);
  * each object's data core = [first owned global or string, end of its last owned string);
  * the next object starts after that, so between two cores there is an uncertain zone (alignment, the next object's
    variables that no code refers to). Single-owner globals (datarefs) found inside a zone move the next object's start
    down to the first of them (its variables come before its strings).
Code ranges with kind lib/unknown are not used. Ranges whose first data address goes backwards are dropped (longest
non-decreasing subsequence), like the code anchors.  Confidence: `core` (owned strings/globals), `zone` (between cores,
unassigned), `unowned` (before the first / after the last core).  These are guesses about layout, not recovered source."""
import sys, os, csv, bisect, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
o = sys.argv[1]
rd = lambda f: list(csv.DictReader(open(f, encoding='latin-1')))
DATA0, DATA1 = 0x6b4000, 0x71d400     # initialised part of .data: VA 0x6b4000, raw size 0x69400 (the rest of the virtual size is BSS)
code = sorted((int(r['start'], 16), int(r['end'], 16), r) for r in rd(ROOT + '/tables/split_map.csv') if r['kind'] in ('engine', 'game'))
starts = [c[0] for c in code]
def rng(a):
    k = bisect.bisect_right(starts, a) - 1
    return k if 0 <= k < len(code) and a < code[k][1] else None
sown = collections.defaultdict(set); send = {}
for r in rd(o + '/strrefs.csv'):
    t = int(r['str_addr'], 16); k = rng(int(r['insn'], 16))
    if k is not None and DATA0 <= t < DATA1:
        sown[t].add(k); send[t] = max(send.get(t, 0), t + len(r['string'].encode('latin-1', 'replace')) + 1)
gown = collections.defaultdict(set)
for r in rd(o + '/datarefs.csv'):
    t = int(r['target'], 16); k = rng(int(r['insn'], 16))
    if k is not None and DATA0 <= t < DATA1 and t not in sown: gown[t].add(k)
shared = {t for t, s in sown.items() if len(s) > 1}
S = collections.defaultdict(list); G = collections.defaultdict(list)
for t, s in sown.items():
    if len(s) == 1: S[next(iter(s))].append(t)
for t, s in gown.items():
    if len(s) == 1: G[next(iter(s))].append(t)
ks = sorted(k for k in S if len(S[k]) >= 1)
first = {k: min(S[k]) for k in ks}
# keep ranges whose string order is consistent with code order (longest non-decreasing subsequence of first string)
tails, idx, prev = [], [], [-1] * len(ks)
for i, k in enumerate(ks):
    j = bisect.bisect_right(tails, first[k])
    if j == len(tails): tails.append(first[k]); idx.append(i)
    else: tails[j] = first[k]; idx[j] = i
    prev[i] = idx[j - 1] if j else -1
keep = []; i = idx[-1]
while i != -1: keep.append(ks[i]); i = prev[i]
keep.reverse(); dropped = [k for k in ks if k not in set(keep)]
core = {}; inter = []
edge = DATA0
for k in keep:
    lo = min(S[k]); hi = max(send[t] for t in S[k])
    if lo < edge: inter.append(k); continue      # its strings interleave with the previous object's pool: no clean core
    core[k] = [lo, hi]; edge = hi
keep = [k for k in keep if k in core]
rows = []
def add(tu, a, b, kind, conf, note=''):
    if b > a: rows.append([tu, '.data', hex(a), hex(b), kind, conf, note])
prev_end = DATA0
for n_, k in enumerate(keep):
    lo, hi = core[k]
    # pull the start down to this object's own single-owner globals lying in the zone [prev_end, lo)
    gl = sorted(g for g in G.get(k, []) if prev_end <= g < lo)
    lo2 = gl[0] if gl else lo
    tu = code[k][2]['tu']; kind = code[k][2]['kind']
    if lo2 > prev_end: add('?zone', prev_end, lo2, 'unknown', 'zone', 'between %s and %s' % (os.path.basename(rows[-1][0]) if rows and rows[-1][0] != '?zone' else 'start', os.path.basename(tu)))
    add(tu, lo2, hi, kind, 'core', '%d owned strings, %d owned globals before them' % (len(S[k]), len(gl)))
    prev_end = hi
add('?unowned', prev_end, DATA1, 'unknown', 'unowned', 'after the last owned string')
if rows and rows[0][2] != hex(DATA0): pass
chk = sorted((int(r[2], 16), int(r[3], 16)) for r in rows)
assert all(chk[i][1] <= chk[i + 1][0] for i in range(len(chk) - 1)), 'overlap'
with open(ROOT + '/tables/split_map_data.csv', 'w', newline='') as fh:
    w = csv.writer(fh, lineterminator='\n'); w.writerow(['tu', 'section', 'start', 'end', 'kind', 'confidence', 'note']); w.writerows(rows)
tot = DATA1 - DATA0; by = collections.Counter()
for r in rows: by[r[5]] += int(r[3], 16) - int(r[2], 16)
print('.data %#x-%#x (%d B): ' % (DATA0, DATA1, tot) + ', '.join('%s %d B (%.1f%%)' % (k, v, 100 * v / tot) for k, v in by.most_common()))
kc = lambda ks_: collections.Counter(code[k][2]['confidence'] for k in ks_)
print('by code-range confidence  own strings: %s | kept: %s | out of order: %s | interleaved: %s' % (dict(kc(ks)), dict(kc(keep)), dict(kc(dropped)), dict(kc(inter))))
print('%d code ranges own strings; %d cores kept; %d dropped as out of order, %d as interleaved with the previous pool; %d shared strings ignored' % (len(ks), len(keep), len(dropped), len(inter), len(shared)))
