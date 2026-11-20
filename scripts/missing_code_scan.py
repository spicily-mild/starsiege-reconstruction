"""S2 missing-code scan (WORK_PACKAGES S2): for every not-EXACT/CALLS function of the unswapped recon files, compare
instruction counts under `funcdiff.py -s` and print the first `+` line (an instruction retail has and the draft lacks:
often a 1999 test or call the draft is missing, simCoordDB lesson, seventeenth session).

usage: .venv/bin/python -I scripts/missing_code_scan.py [FILE ...]     (default: the `recon` rows of next_targets.py)
Output: one table: file, function, addr, our/retail insns, delta, hunks, first `+` (retail side), first difference.
Rows with retail > ours come first. Run from the repo root; objects come from work/m4 (port_file default SS_WORK).
Gate/score: a scan, not a classifier: every hit is read by hand before it is worked."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PY = ROOT + '/.venv/bin/python'
def run(args, cwd=ROOT):
    return subprocess.run(args, cwd=cwd, capture_output=True, text=True).stdout
files = sys.argv[1:]
if not files:
    for l in run(['python3', '-I', 'scripts/next_targets.py']).splitlines():
        p = l.split()
        if len(p) > 2 and p[1] == 'recon': files.append(p[0])
rows = []
for f in files:
    out = run([PY, '-I', ROOT + '/scripts/port_file.py', f, '--all'], cwd=ROOT + '/work')
    obj = ROOT + '/work/m4/%s.obj' % f
    for l in out.splitlines():
        m = re.match(r'(@\S+|\S+\$q\S*)\s+([0-9a-f]{6})\s+(\S+)\s+(\d+)\s+(\d+)\s+(\S+)', l)
        if not m or m.group(6) in ('EXACT', 'CALLS'): continue
        sym, addr = m.group(1), m.group(2)
        d = run([PY, '-I', ROOT + '/scripts/funcdiff.py', obj, sym, '0x' + addr, '-s'])
        h = re.search(r'\((\d+) insns\) \| retail \w+, \d+ B \((\d+) insns\)', d)
        if not h: rows.append((f, sym, addr, '?', '?', 0, 0, '', d.strip().splitlines()[-1][:60] if d.strip() else 'no output')); continue
        a, b = int(h.group(1)), int(h.group(2))
        lines = d.splitlines()
        plus = next((x.split('|', 1)[1].strip() for x in lines if x.startswith('+ ')), '')
        first = next((x[2:].strip() for x in lines if x[:1] in '!+-' and not x.startswith('@')), 'identical under -s')
        rows.append((f, sym, addr, a, b, b - a, d.count('\n@@'), plus, first))
rows.sort(key=lambda r: -(r[5] if isinstance(r[5], int) else 0))
print('%-18s %-46s %-6s %5s %5s %5s %3s  %-40s | first difference' % ('file', 'function', 'addr', 'ours', 'ret', 'delta', 'hk', 'first + (retail)'))
for r in rows:
    print('%-18s %-46s %-6s %5s %5s %5s %3s  %-40s | %s' % (r[0][:18], r[1][:46], r[2], r[3], r[4], r[5], r[6], r[7][:40], r[8][:70]))
print('%d functions scanned in %d files; %d with retail longer under -s' % (len(rows), len(files), sum(1 for r in rows if isinstance(r[5], int) and r[5] > 0)))
