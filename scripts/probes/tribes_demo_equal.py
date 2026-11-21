"""Probe (2026-11-20, cheap item "Tribes demo exe"): how many functions of the swapped Tribes files (recon files whose name is a
Tribes .cpp) are byte-equal (find_in_retail score 100%) in the Tribes demo exe (data/inbox_picks/tribes_demo/Tribes.exe, Jul/Aug
1999)? Objects from work/m4 (the relink build). Prints totals and the 10 files with the most and the fewest equal functions.
usage: .venv/bin/python -I scripts/probes/tribes_demo_equal.py"""
import os, re, subprocess, collections
T = {f.lower() for dp, dn, fn in os.walk('tribes') for f in fn if f.lower().endswith('.cpp')}
files = []
for l in open('tools/swaps.txt'):
    if l.startswith('#') or not l.strip(): continue
    p = l.split()[0]; b = os.path.basename(p)
    if b.lower() in T and os.path.exists('work/m4/' + b[:-4] + '.obj'): files.append(b[:-4])
tot = collections.Counter(); per = []
for f in files:
    r = subprocess.run(['.venv/bin/python', '-I', 'scripts/find_in_retail.py', 'work/m4/%s.obj' % f, '--exe', 'data/inbox_picks/tribes_demo/Tribes.exe', '--top', '1'], capture_output=True, text=True).stdout
    rows = re.findall(r'(?m)^(\S+)\s+(\d+) B\s+(?:\w+ ([\d.]+)%|no hit)', r)
    eq = sum(1 for x in rows if x[2] == '100.0'); bq = sum(int(x[1]) for x in rows if x[2] == '100.0')
    tot['files'] += 1; tot['functions'] += len(rows); tot['equal'] += eq; tot['bytes'] += sum(int(x[1]) for x in rows); tot['equal_bytes'] += bq
    per.append((eq / max(1, len(rows)), f, eq, len(rows)))
print('%(files)d swapped Tribes files, %(functions)d functions (%(bytes)d B): %(equal)d byte-equal in the Tribes demo (%(equal_bytes)d B)' % tot)
per.sort()
print('fewest:', ', '.join('%s %d/%d' % (f, e, n) for r, f, e, n in per[:10]))
print('most:  ', ', '.join('%s %d/%d' % (f, e, n) for r, f, e, n in per[-10:]))
