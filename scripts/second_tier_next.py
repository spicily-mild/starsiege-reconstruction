#!/usr/bin/env python3
"""Second tier: functions that are function-exact but NOT in the integration relink (owner, 2026-11-20: report it beside the headline).
It is never added to the headline: only code inside a swapped file counts as matching (tools/check_state --full).

usage (repo root): .venv/bin/python -I scripts/second_tier.py [--list] [--out PATH]     (about a minute: it compiles each unswapped recon file)
Counted, each retail address once and only outside the swapped ranges of tables/split_verified.csv:
  recon   EXACT/CALLS functions of every recon file that is not an active line of tools/swaps.txt (parked files, the PlayerManager
          work files, ...), from `scripts/port_file.py NAME --all`;
  twins   twin functions whose last row in recon/twins/results.csv is SAME-SHAPE (function-level shape only: call and data targets
          are unchecked until integration; sizes from the job files recon/twins/jobs/*.md).
Writes tables/second_tier.csv (or --out PATH; addr, size, source, file, symbol) and prints one summary line; scripts/status_figures.py prints that
line from the table's totals (so the figures block shows the last run, with its date). Made 2026-11-20 (eighteenth session).
2026-12-06: the file list is next_targets.py --all. Without it the list was its default top 30 by score, so a recon file ranked 31st or lower
  (esCSDelegate.cpp, the whole draft, 0x45cecc sendConnectInfo 1,787 B exact) was never run through port_file; ranks past 30 were dropped
  silently. --out PATH writes the table elsewhere (tests). Still left out: Tribes files with no recon copy (nothing to compile) and files with
  no object-placed function. Gate and figures: scripts/probes/second_tier_fin_gate.py (reproduce: .venv/bin/python -I scripts/probes/second_tier_fin_gate.py)."""
import csv, glob, os, re, subprocess, sys, time
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(ROOT)
PY = ROOT + '/.venv/bin/python'
sw = sorted((int(r['text_start'], 16), int(r['text_end'], 16)) for r in csv.DictReader(open('tables/split_verified.csv')))
def swapped(a): return any(lo <= a < hi for lo, hi in sw)
nt = subprocess.run(['python3', '-I', 'scripts/next_targets.py', '--all'], capture_output=True, text=True,
                    env={k: v for k, v in os.environ.items() if k != 'SS_WORK'}).stdout   # ranks by the objects of work/m4 (read only), whatever SS_WORK names for port_file
names = [l.split()[0] for l in nt.splitlines()[2:] if len(l.split()) > 1 and l.split()[1] in ('recon', 'stale')]   # stale = edited since the last table: compiled fresh here anyway (fix 2026-11-20)
out = {}
for n in names:
    t = subprocess.run([PY, '-I', '../scripts/port_file.py', n, '--all'], cwd=ROOT + '/work', capture_output=True, text=True, errors='replace').stdout
    for m in re.finditer(r'(?m)^(\S+)\s+([0-9a-f]{6})\s+\S+\s+(\d+)\s+(\d+)\s+(EXACT|CALLS)\b', t):
        a = int(m.group(2), 16)
        if not swapped(a) and a not in out: out[a] = (int(m.group(4)), 'recon', n, m.group(1))
size = {}
for f in glob.glob('recon/twins/jobs/*.md'):
    for m in re.finditer(r'(?m)^## target (0x[0-9a-fA-F]+) \((\d+) B\)', open(f, errors='replace').read()): size[int(m.group(1), 16)] = int(m.group(2))
last = {}
for r in csv.DictReader(open('recon/twins/results.csv')): last[int(r['addr'], 16)] = r
for a, r in last.items():
    if r['verdict'] == 'SAME-SHAPE' and not swapped(a) and a not in out and a in size: out[a] = (size[a], 'twin', r['job'], r['guessed_name'])
OUT = sys.argv[sys.argv.index('--out') + 1] if '--out' in sys.argv else 'tables/second_tier.csv'
with open(OUT, 'w', newline='') as f:
    w = csv.writer(f); w.writerow(['addr', 'size', 'source', 'file', 'symbol'])
    for a in sorted(out): w.writerow([hex(a)] + list(out[a]))
tot = lambda k: (sum(1 for v in out.values() if v[1] == k), sum(v[0] for v in out.values() if v[1] == k))
print('second tier (function-exact, not in the relink; %s): recon files %d functions, %d B; twins (same shape) %d functions, %d B' % ((time.strftime('%Y-%m-%d'),) + tot('recon') + tot('twin')))
if '--list' in sys.argv:
    for a in sorted(out): print('%#x %5d %-5s %-22s %s' % ((a,) + out[a]))
