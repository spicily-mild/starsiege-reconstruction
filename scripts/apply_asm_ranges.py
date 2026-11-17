"""Put the exact assembly-module ranges into the split maps (strongest evidence: byte-identical to retail).

usage: python3 -I scripts/apply_asm_ranges.py        (after split_text.py, split_gaps.py, split_data.py, calibrate_asm.py)
reads  tables/asm_scan_retail.csv   (scripts/calibrate_asm.py: TASM-assembled Tribes .asm segments found in retail)
rewrites tables/split_map.csv (.text) and tables/split_map_data.csv (.data): for every segment that has exactly one hit and
>= 16 bytes, the range [addr, addr+size) becomes its own row `<path>.asm`, kind engine/game (darkstar/ or program/),
confidence `exact`; existing rows it overlaps are cut around it (remainders keep their old label and confidence).
Also writes work/asm_exact_text.csv (addr,size,file) for the status table. These rows are byte-verified file ranges."""
import sys, os, csv, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
rd = lambda f: list(csv.DictReader(open(f)))
asm = [r for r in rd(ROOT + '/tables/asm_scan_retail.csv') if r['hits'] == '1' and int(r['size']) >= 16]
FIELDS = ['tu', 'section', 'start', 'end', 'kind', 'confidence', 'note']

def carve(rows, ranges, section):
    """ranges: list of (start, end, tu, kind, note). Returns new rows (sorted); rows may be unsorted/non-contiguous (data map)."""
    out = [dict(r) for r in rows if True]
    for s, e, tu, kind, note in sorted(ranges):
        nxt = []
        for r in out:
            a, b = int(r['start'], 16), int(r['end'], 16)
            if b <= s or a >= e: nxt.append(r); continue
            if a < s: x = dict(r); x['end'] = hex(s); nxt.append(x)
            if b > e: x = dict(r); x['start'] = hex(e); nxt.append(x)
        nxt.append(dict(tu=tu, section=section, start=hex(s), end=hex(e), kind=kind, confidence='exact', note=note))
        out = nxt
    return sorted(out, key=lambda r: int(r['start'], 16))

def kind_of(f): return 'engine' if f.startswith('darkstar/') else 'game'
tr = [(int(r['addr'], 16), int(r['addr'], 16) + int(r['size']), r['file'], kind_of(r['file']), 'segment %s, %s B, byte-identical to retail (TASM 5.2)' % (r['segment'], r['size']))
      for r in asm if r['section'] == '.text' and r['segment'] != '_DATA']
dr = [(int(r['addr'], 16), int(r['addr'], 16) + int(r['size']), r['file'], kind_of(r['file']), 'segment %s, %s B, byte-identical to retail (TASM 5.2)' % (r['segment'], r['size']))
      for r in asm if r['section'] == '.data']
tm = carve(rd(ROOT + '/tables/split_map.csv'), tr, '.text')
dm = carve(rd(ROOT + '/tables/split_map_data.csv'), dr, '.data')
for fn, rows in (('/tables/split_map.csv', tm), ('/tables/split_map_data.csv', dm)):
    ck = [(int(r['start'], 16), int(r['end'], 16)) for r in rows]
    assert all(ck[i][1] <= ck[i + 1][0] for i in range(len(ck) - 1)), 'overlap in ' + fn
    with open(ROOT + fn, 'w', newline='') as fh:
        w = csv.DictWriter(fh, fieldnames=FIELDS, lineterminator='\n'); w.writeheader(); w.writerows(rows)
os.makedirs(ROOT + '/work', exist_ok=True)
with open(ROOT + '/work/asm_exact_text.csv', 'w', newline='') as fh:
    w = csv.writer(fh, lineterminator='\n'); w.writerow(['addr', 'size', 'file'])
    for s, e, tu, k, n in tr: w.writerow([hex(s), e - s, tu])
# status table: retail functions fully inside an exact code range are byte matches of the original assembly source
sys.path.insert(0, ROOT + '/scripts'); import ssdiff as sd; import calibrate as c
exe = c.load_exe()
st = sd.init_status()
fn = sorted((int(a, 16), int(r['size']), a) for a, r in st.items())
import bisect
fstart = [x[0] for x in fn]; nm = 0
for s_, e_, tu, k, n in tr:
    i = bisect.bisect_left(fstart, s_)
    while i < len(fn) and fn[i][0] < e_:
        a, size, key = fn[i]
        real = len(c.strip_pad(c.retail_bytes(exe, a, size))) or size     # extent without trailing padding bytes
        if a + real <= e_:                           # function (without padding) lies inside the range
            st[key].update(status='matching', byte_match='100.0', calls_only=0, last_fail_class='', model='tasm32-asm:' + os.path.basename(tu), attempts=max(1, int(st[key]['attempts'] or 0)))
            nm += 1
        i += 1
sd.write_status(list(st.values()))
print('match_status.csv: %d retail functions marked matching (byte-identical assembly)' % nm)
sz = collections.Counter()
for r in tm: sz[r['confidence']] += int(r['end'], 16) - int(r['start'], 16)
tot = sum(sz.values())
print('carved %d code ranges (%d B) and %d data ranges (%d B) into the split maps' % (len(tr), sum(e - s for s, e, *_ in tr), len(dr), sum(e - s for s, e, *_ in dr)))
print('.text by confidence: ' + ', '.join('%s %.1f%%' % (k, 100 * v / tot) for k, v in sz.most_common()))
