"""Split map for the retail exe's .text (plan section 2, stage A): which object file each byte range came from.

usage: python3 -I scripts/split_text.py <out1000 dir> <rtl_scan.csv>          (run from the repo root)
reads  <out1000>/functions.csv, verified_matches.csv, sub_name_proposals.csv   (naming passes on the retail exe)
       <rtl_scan.csv>  (scripts/scan_lib.py: BC5 library modules found in the retail exe)
writes tables/split_map.csv   tu, section, start, end, kind, confidence, note
       tables/link_order.txt  one line per range in address order
kind: lib | engine (darkstar/...) | game (program/...) | unknown.  Evidence per range:
  lib      c0w32.obj startup, CW32MT.LIB modules (bytes found in the exe), IMPORT32.LIB thunks (jmp [mem] run).
  engine/game  'anchored': from the first to the last function of a source file that was identified by name
           match / string anchor / ordered fit.  The Borland linker keeps one object's code contiguous and in link order,
           so anchors are filtered to the longest subsequence that keeps the files in one order (label noise such as the
           same file name in two directories is dropped and reported).
  unknown  gaps between two anchored files (functions of files with no anchor, or a boundary not yet located).
These are reconstructions: file names are Tribes paths used as labels."""
import sys, os, csv, re, bisect, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
o, scan = sys.argv[1], sys.argv[2]
rd = lambda f: list(csv.DictReader(open(f, encoding='latin-1')))
funcs = [(int(r['start'], 16), int(r['size'])) for r in rd(o + '/functions.csv')]
fstart = [a for a, _ in funcs]; fsize = dict(funcs)
TEXT0 = funcs[0][0]; TEXT1 = funcs[-1][0] + funcs[-1][1]

# ---- library ranges
hits = [r for r in rd(scan) if r['hits'] == '1' and r['addr']]
c0 = [r for r in hits if r['lib'].upper() == 'C0W32.OBJ']
rtl = [int(r['addr'], 16) for r in hits if r['lib'].upper() == 'CW32MT.LIB']
rtl_end = max(int(r['addr'], 16) + int(r['size']) for r in hits if r['lib'].upper() == 'CW32MT.LIB')
c0_lo = int(c0[0]['addr'], 16); c0_hi = c0_lo + int(c0[0]['size'])
rtl_lo = min(rtl)
# import thunks: run of 6-byte `jmp [mem]` functions right after the RTL (size<=8 functions, found by caller bytes in the exe)
exe = open(ROOT + '/data/builds/Starsiege_1000_retail.exe', 'rb').read()
import struct
pe = struct.unpack_from('<I', exe, 0x3c)[0]; n = struct.unpack_from('<H', exe, pe + 6)[0]; opt = struct.unpack_from('<H', exe, pe + 20)[0]
ib = struct.unpack_from('<I', exe, pe + 52)[0]
secs = [(ib + struct.unpack_from('<I', exe, pe + 24 + opt + 40 * i + 12)[0], struct.unpack_from('<I', exe, pe + 24 + opt + 40 * i + 20)[0]) for i in range(n)]
rawtext = secs[0][1]
def b(a, k): return exe[rawtext + a - TEXT0: rawtext + a - TEXT0 + k]
thunks = [a for a, s in funcs if a >= rtl_end - 2 and s <= 8 and b(a, 2) == b'\xff\x25']
imp_lo = min(thunks); imp_hi = max(thunks) + 6
# RTL block = [rtl_lo, imp_lo); anything after imp_hi is tail
# ---- anchors (retail-native evidence)
lab = {}
for r in rd(o + '/verified_matches.csv'):
    if r['status'] == 'name_match' and r['source_loc'] and int(r['confidence'] or 0) >= 50:
        lab[int(r['addr'], 16)] = (re.sub(r':\d+$', '', r['source_loc']), 'verified')
for r in rd(o + '/sub_name_proposals.csv'):
    f = r['source_file']
    if f and '|' not in f and r['method'] in ('string-anchor', 'ordered-fit', 'file-only'):
        lab.setdefault(int(r['addr'], 16), (f, r['method']))
# headers are not translation units (inline code lands in whichever .cpp includes them)
lab = {a: v for a, v in lab.items() if c0_hi <= a < rtl_lo and not v[0].lower().endswith(('.h', '.inl', '.hpp'))}
def fid(f): return f.lower()  # case-insensitive path id (the same file appears with different case)
med = collections.defaultdict(list)
for a, (f, _) in lab.items(): med[fid(f)].append(a)
rank = {f: sorted(v)[len(v) // 2] for f, v in med.items()}   # file order = median anchor address
seq = sorted(lab); ranks = [rank[fid(lab[a][0])] for a in seq]
# longest non-decreasing subsequence on ranks (keeps files in one order)
tails, idx, prev = [], [], [-1] * len(seq)
for i, r_ in enumerate(ranks):
    j = bisect.bisect_right(tails, r_)
    if j == len(tails): tails.append(r_); idx.append(i)
    else: tails[j] = r_; idx[j] = i
    prev[i] = idx[j - 1] if j else -1
keep = set(); i = idx[-1]
while i != -1: keep.add(i); i = prev[i]
anch = [(seq[i], lab[seq[i]][0]) for i in sorted(keep)]
noise = [(hex(seq[i]), lab[seq[i]][0]) for i in range(len(seq)) if i not in keep]
# ---- runs
runs = []   # [file, first_func_addr, last_func_addr, n]
for a, f in anch:
    if runs and fid(runs[-1][0]) == fid(f): runs[-1][2] = a; runs[-1][3] += 1
    else: runs.append([f, a, a, 1])
rows = []   # tu, start, end, kind, conf, note
def add(tu, s, e, kind, conf, note=''):
    if e > s: rows.append([tu, '.text', hex(s), hex(e), kind, conf, note])
add('c0w32.obj', TEXT0, c0_hi, 'lib', 'high', 'startup code found in CW32 c0w32.obj (BC5 LIB)')
prev_end = c0_hi; prev_name = 'c0w32.obj'
for f, a0, a1, cnt in runs:
    end1 = a1 + fsize[a1]
    kind = 'engine' if f.startswith('darkstar/') else 'game' if f.startswith('program/') else 'unknown'
    if a0 > prev_end: add('?gap(%s .. %s)' % (os.path.basename(prev_name), os.path.basename(f)), prev_end, a0, 'unknown', 'none', 'unlabelled functions between two anchored files')
    add(f, a0, end1, kind, 'anchored', '%d anchor functions' % cnt)
    prev_end, prev_name = end1, f
if rtl_lo > prev_end: add('?gap(%s .. CW32MT.LIB)' % os.path.basename(prev_name), prev_end, rtl_lo, 'unknown', 'none', 'unlabelled functions before the RTL')
add('CW32MT.LIB', rtl_lo, imp_lo, 'lib', 'high', '%d modules found by byte match (scripts/scan_lib.py); the rest of the block is unmatched RTL' % len(rtl))
add('IMPORT32.LIB', imp_lo, imp_hi, 'lib', 'high', '%d jmp [mem] import thunks' % len(thunks))
add('?tail', imp_hi, TEXT1, 'unknown', 'none', 'after the last import thunk')
# ---- checks: full coverage, no overlap
chk = sorted((int(r[2], 16), int(r[3], 16)) for r in rows)
assert chk[0][0] == TEXT0 and chk[-1][1] == TEXT1, 'coverage'
assert all(chk[i][1] == chk[i + 1][0] for i in range(len(chk) - 1)), 'overlap or hole'
# ---- output
with open(ROOT + '/tables/split_map.csv', 'w', newline='') as fh:
    w = csv.writer(fh, lineterminator='\n'); w.writerow(['tu', 'section', 'start', 'end', 'kind', 'confidence', 'note']); w.writerows(rows)
with open(ROOT + '/tables/link_order.txt', 'w') as fh:
    for r in rows: fh.write('%s  %s-%s  %s\n' % (r[0], r[2], r[3], r[4]))
tot = TEXT1 - TEXT0; by = collections.Counter()
for r in rows: by[r[4]] += int(r[3], 16) - int(r[2], 16)
print('.text %#x-%#x (%d bytes): ' % (TEXT0, TEXT1, tot) + ', '.join('%s %d B (%.1f%%)' % (k, v, 100 * v / tot) for k, v in by.most_common()))
print('%d anchors kept, %d dropped as out-of-order; %d anchored files; %d ranges' % (len(anch), len(noise), len(runs), len(rows)))
print('dropped:', noise[:12])
