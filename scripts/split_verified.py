"""File boundaries proven by the integration relink: one row per swapped recon file with the code (and data) range it occupies in
retail 1.000. These override tables/split_map.csv (class runs and anchored blocks, coarser) wherever they disagree.
usage (repo root): python3 -I scripts/split_verified.py [RELINK_LOG=work/m4/all.log]   -> tables/split_verified.csv
Only a log whose VERDICT is identical outside .reloc is used. Text end is rounded up to the dword the linker pads to.
Columns: file (recon source), object, text_start, text_end, data_start, data_end, split_map_rows (split map rows the range touches)."""
import csv, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
log = sys.argv[1] if len(sys.argv) > 1 else ROOT + '/work/m4/all.log'
txt = open(log, errors='replace').read()
if ', 0 of them outside .reloc' not in txt: sys.exit('%s: no passing VERDICT, nothing written' % log)
src = {}
for l in open(ROOT + '/tools/swaps.txt'):
    p = l.split('#')[0].split()
    if p: src[os.path.basename(p[0]).rsplit('.', 1)[0].lower()] = p[0]
sm = [r for r in csv.DictReader(open(ROOT + '/tables/split_map.csv')) if r['section'] == '.text']
src['m_matf'] = 'recon/ml/m_matf.asm'   # added by check_state itself, not in tools/swaps.txt
rows = []
for m in re.finditer(r'SWAP (\S+): text \[0x([0-9a-f]+), 0x([0-9a-f]+)\) data (none|\[0x([0-9a-f]+), 0x([0-9a-f]+)\))', txt):
    obj = m.group(1); a, b = int(m.group(2), 16), (int(m.group(3), 16) + 3) & ~3
    touch = [r['tu'] for r in sm if int(r['start'], 16) < b and int(r['end'], 16) > a]
    rows.append([src.get(obj[:-4].lower(), ''), obj, '%#x' % a, '%#x' % b, '0x' + m.group(5) if m.group(5) else '', '0x' + m.group(6) if m.group(6) else '',
                 len(touch)])
rows.sort(key=lambda r: int(r[2], 16))
with open(ROOT + '/tables/split_verified.csv', 'w', newline='') as f:
    w = csv.writer(f, lineterminator='\n'); w.writerow(['file', 'object', 'text_start', 'text_end', 'data_start', 'data_end', 'split_map_rows']); w.writerows(rows)
print('tables/split_verified.csv: %d files, %d B of code' % (len(rows), sum(int(r[3], 16) - int(r[2], 16) for r in rows)))
