"""Missing function starts, measured against ground truth (WORK_PACKAGES §4a blocker): for every swapped object (work/m4/all.swaps) the
public functions of its _TEXT sit at _TEXT base + offset in retail. A start that lies strictly INSIDE a row of tables/match_status.csv means
the table row holds more than one function (it undercounts the headline and misleads next_targets.py).
usage: .venv/bin/python -I scripts/missing_starts.py [--csv OUT]   (run after check_state --full; prints a summary and the first rows)"""
import csv, os, re, subprocess, sys, bisect
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(ROOT)
rows = sorted((int(r['addr'], 16), int(r['size']), r['name'], r['status']) for r in csv.DictReader(open('tables/match_status.csv', newline='', encoding='utf-8', errors='replace')))
starts = [r[0] for r in rows]
found = []; nobj = nfn = 0
for ln in open('work/m4/all.swaps'):
    m = re.match(r'(\S+\.obj) _TEXT=([0-9a-fA-F]+)', ln)
    if not m or not os.path.exists(m.group(1)): continue
    base = int(m.group(2), 16); nobj += 1
    out = subprocess.run(['.venv/bin/python', '-I', 'scripts/objdis.py', m.group(1), '--head', '0'], capture_output=True, text=True, errors='replace').stdout
    for l in out.splitlines():
        t = l.split()
        if len(t) < 4 or t[2] != 'B' or not re.fullmatch(r'[0-9a-f]+', t[0]): continue
        a = base + int(t[0], 16); nfn += 1; i = bisect.bisect_right(starts, a) - 1
        if i >= 0 and starts[i] != a and a < rows[i][0] + rows[i][1]:
            found.append((a, int(t[1]), t[3], '%#x' % rows[i][0], rows[i][1], rows[i][2]))
print('%d objects, %d public functions; %d start strictly inside a table row (row holds more than one function)' % (nobj, nfn, len(found)))
for f in found[:15]: print('  %#x %4d B %-50s inside row %s (%d B) %s' % (f[0], f[1], f[2][:50], f[3], f[4], f[5][:30]))
if '--csv' in sys.argv:
    w = csv.writer(open(sys.argv[sys.argv.index('--csv') + 1], 'w', newline='')); w.writerow('addr size obj_symbol row_addr row_size row_name'.split()); w.writerows(found)
