"""Find Tribes files that are ready to swap in unchanged: every function EXACT/CALLS in a tu_report summary, not yet in
tools/swaps.txt (parked '#' lines count as listed). Runs port_file.py --init on each (copies it to recon/, builds, checks that code
and data occur whole, places ambiguous _DATA) and prints one table.

usage: .venv/bin/python scripts/find_ready.py TU_REPORT_LOG [--apply]
  TU_REPORT_LOG  output of `tu_report.py OBJDIR` (e.g. work/tuall.log)
  --apply        append the swaps.txt lines of the WHOLE ones (then run tools/check_state --m4, and --full before a commit)
Files copied to recon/ that are not whole stay there (they are the start of a back-port); delete them if unwanted."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
args = [a for a in sys.argv[1:] if not a.startswith('--')]
if not args: sys.exit(__doc__)
listed = set()
for l in open(ROOT + '/tools/swaps.txt'):
    m = re.search(r'recon/\S+/([^/\s]+)\.cpp', l, re.I)
    if m: listed.add(m.group(1).lower())
ready = []
for l in open(args[0]):
    f = l.split()
    if len(f) >= 8 and f[1].isdigit() and f[2].isdigit() and f[3].isdigit():
        name, funcs, placed, exact, todo = f[0], int(f[1]), int(f[2]), int(f[3]), f[6]
        if funcs and exact == funcs and placed == funcs and todo == '0' and name.lower() not in listed: ready.append(name)
print('%d files fully exact and not in tools/swaps.txt' % len(ready))
lines = []
print('%-24s %-6s %s' % ('file', 'status', 'detail'))
for n in ready:
    out = subprocess.run([ROOT + '/.venv/bin/python', ROOT + '/scripts/port_file.py', n, '--init'], capture_output=True, text=True, cwd=ROOT).stdout
    add = re.search(r'add to tools/swaps.txt:\s+(.*\S)', out)
    if add: lines.append(add.group(1)); st, det = 'WHOLE', add.group(1)
    elif 'COMPILE FAILED' in out: st, det = 'ERROR', out.splitlines()[0][:100]
    else:
        fw = next((x for x in out.splitlines() if '_TEXT' in x), '').split(); st = 'PART'
        det = ' '.join(fw[1:5]) + ('  | ' + next((x for x in out.splitlines() if x.startswith('_DATA not placed')), '') if '_DATA not placed' in out else '')
        if 'to fix' in out and not re.search(r' 0 to fix', out): st = 'DIFF'
    print('%-24s %-6s %s' % (n[:24], st, det[:120]))
print('\n%d WHOLE' % len(lines))
if '--apply' in sys.argv and lines:
    with open(ROOT + '/tools/swaps.txt', 'a') as fh: fh.write(''.join(l + '\n' for l in lines))
    print('appended %d lines to tools/swaps.txt' % len(lines))
