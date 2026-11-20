#!/usr/bin/env python3
"""The headline figures for docs/STATUS.md and a handoff, computed (never copied by hand). usage: python3 -I scripts/status_figures.py
Prints: swap list sizes, the last integration relink's verdict and age, bytes from source (swap_coverage.py), the status-table
headline (tools/ssdiff status), per-function totals (tables/tu_report.csv), compile coverage, and the state of both git repos."""
import os, re, csv, subprocess, sys, time, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(ROOT)
M4R = os.environ.get('SS_WORK', 'work/m4').rstrip('/'); M4 = os.path.join(ROOT, M4R)   # per-agent work folder (HARNESS: parallel agents)
def run(*a, cwd=None):
    r = subprocess.run(a, capture_output=True, text=True, cwd=cwd); return (r.stdout or r.stderr).strip()
def active(p):
    return sum(1 for l in open(p) if l.strip() and not l.startswith('#')) if os.path.exists(p) else 0
def parked(p):
    return sum(1 for l in open(p) if l.startswith('# parked')) if os.path.exists(p) else 0
print('swaps.txt: %d active, %d parked | swaps_batch_wip.txt: %d active, %d parked | swaps.txt %s the last commit'
      % (active('tools/swaps.txt'), parked('tools/swaps.txt'), active('tools/swaps_batch_wip.txt'), parked('tools/swaps_batch_wip.txt'),
         'differs from' if run('git', 'status', '--porcelain', 'tools/swaps.txt') else 'equals'))
log = M4R + '/all.log'
if os.path.exists(log):
    t = open(log, errors='replace').read(); v = re.findall(r'^VERDICT: .*$', t, re.M)
    n = len(re.findall(r'^SWAP \S+: text', t, re.M))
    print('last relink (%s, %d swapped files): %s' % (time.strftime('%Y-%m-%d %H:%M', time.localtime(os.path.getmtime(log))), n,
          'PASS, identical outside .reloc' if any(', 0 of them outside .reloc' in x for x in v) else 'FAIL: ' + (v[-1][:150] if v else 'no VERDICT')))
    print('from source: ' + run(sys.executable, '-I', 'scripts/swap_coverage.py'))
for l in run('tools/ssdiff', 'status').splitlines()[:2]: print('status table: ' + l.strip())
p = 'tables/tu_report.csv'
if os.path.exists(p):
    c = collections.Counter(); b = collections.Counter()
    for r in csv.DictReader(open(p)): k = r['verdict'].split()[0]; c[k] += 1; b[k] += int(r['size'] or 0)
    print('tu_report (table of %s): ' % time.strftime('%Y-%m-%d', time.localtime(os.path.getmtime(p))) + ', '.join('%s %d (%d B)' % (k, c[k], b[k]) for k in ('EXACT', 'CALLS', 'DIFF', 'UNPLACED') if c[k]))
p = 'tables/second_tier.csv'                                # written by scripts/second_tier.py; never part of the headline
if os.path.exists(p):
    c = collections.Counter(); b = collections.Counter()
    for r in csv.DictReader(open(p)): c[r['source']] += 1; b[r['source']] += int(r['size'])
    print('second tier, function-exact but NOT in the relink (second_tier.py, %s): recon files %d functions, %d B; twins (same shape) %d functions, %d B'
          % (time.strftime('%Y-%m-%d', time.localtime(os.path.getmtime(p))), c['recon'], b['recon'], c['twin'], b['twin']))
p = 'tables/compile_coverage_all.csv'
if os.path.exists(p):
    c = collections.Counter(r['status'] for r in csv.DictReader(open(p))); print('compile coverage: %d of %d Tribes files compile' % (c['ok'], sum(c.values())))
for name, d in (('top level', '.'), ('recon', 'recon')):
    if os.path.isdir(d + '/.git'):
        print('git %-9s %s; %d uncommitted paths' % (name + ':', run('git', 'log', '-1', '--format=%h %s', cwd=d)[:90], len(run('git', 'status', '--porcelain', cwd=d).splitlines())))
