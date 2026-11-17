"""Disassembly diff of one calibration function: candidate (work/cal/<set>/*.obj) vs retail 1.000.
usage: python3 -I scripts/near_miss.py <1.004 addr hex> [set=base] [mangled-prefix override, e.g. @Dictionary@$bdtr$]
Masked (relocated) bytes are zeroed on both sides. Needs `python3 scripts/calibrate.py` to have run."""
import sys, os, csv, subprocess, difflib, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import calibrate as c

addr = int(sys.argv[1], 16); setname = sys.argv[2] if len(sys.argv) > 2 else 'base'
tg = [t for t in c.load_targets([], 0, 10**9) if t['addr'] == addr]
if len(sys.argv) > 3 and tg: tg[0]['pre'] = sys.argv[3]
if not tg: sys.exit('addr not in target list')
t = tg[0]; tu = t['file'].split('darkstar/', 1)[-1]
obj = '%s/%s/%s.obj' % (c.WORK, setname.replace('+', 'p'), os.path.basename(tu)[:-4])
pubs, segs, fix, names = c.parse_omf(obj)
text = [i for i, n in names.items() if n in ('_TEXT', '.text')][0]
lst = sorted((o, n) for n, (s, o) in pubs.items() if s == text)
ret = c.strip_pad(c.retail_bytes(c.load_exe(), addr, t['size']))
best = None
for off, nm in lst:
    if not nm.startswith(t['pre']): continue
    end = next((o for o, _ in lst if o > off), len(segs[text]))
    cb = bytearray(segs[text][off:end]); mask = {x - off for x in fix[text] if off <= x < end}
    while cb and cb[-1] in (0xCC, 0x90, 0) and len(cb) - 1 not in mask: cb.pop()
    pct, ex, _ = c.compare(cb, mask, ret)
    if best is None or pct > best[0]: best = (pct, nm, cb, mask)
pct, nm, cb, mask = best
print('%s  %s  %.1f%%  cand %d B / retail %d B' % (hex(addr), nm, pct, len(cb), len(ret)))
def dis(b, m):
    b = bytearray(b)
    for i in m:
        if i < len(b): b[i] = 0
    with tempfile.NamedTemporaryFile(suffix='.bin') as f:
        f.write(b); f.flush()
        o = subprocess.run(['objdump', '-D', '-b', 'binary', '-mi386', '-M', 'intel', f.name], capture_output=True, text=True).stdout
    return [' '.join(l.split('\t', 2)[2:]).strip() if l.count('\t') >= 2 else l for l in o.splitlines()[7:]]
rm = {i for i in mask if i < len(ret)}
a, b = dis(cb, mask), dis(ret, mask)
for l in difflib.unified_diff(a, b, 'candidate', 'retail', lineterm='', n=2): print(l)
