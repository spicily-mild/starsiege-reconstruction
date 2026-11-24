#!/usr/bin/env python3
"""Rank the files that are not in the relink yet: most retail bytes for the fewest functions still to fix.

usage (repo root): .venv/bin/python -I scripts/next_targets.py [--top N] [--all] [--no-refresh]
  For a file with a recon copy and an object in work/m4 (made by port_file.py, check_state or try_variants) the figures are
  taken now from that object (`tu_report.py work/m4 --file NAME`, 4 at a time); an object older than its source is marked
  `stale` (run port_file.py NAME). Every other file comes from tables/tu_report.csv (the unchanged Tribes file, as last
  regenerated: `stale table` in the header if it is older than 7 days). --no-refresh: table only, no tu_report runs.
  Columns: exact = functions EXACT/CALLS and their retail bytes; fix = functions DIFF (bytes) + UNPLACED; score = retail
  bytes of the file / (1 + functions to fix); parked = the reason in tools/swaps.txt. Sorted by score; --top N (default 30).
  A file is done only when it is in tools/swaps.txt and `tools/check_state --full` passes."""
import concurrent.futures, csv, glob, os, re, subprocess, sys, time
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
M4R = os.environ.get('SS_WORK', 'work/m4').rstrip('/'); M4 = os.path.join(ROOT, M4R)   # per-agent work folder (HARNESS: parallel agents)
top = int(sys.argv[sys.argv.index('--top') + 1]) if '--top' in sys.argv else 30
if '--all' in sys.argv: top = 10 ** 6
refresh = '--no-refresh' not in sys.argv

swapped, parked = set(), {}
for l in open(ROOT + '/tools/swaps.txt'):
    m = re.search(r'recon/\S+/(\w+)\.(cpp|asm)', l)
    if not m: continue
    if l.lstrip().startswith('#'):
        r = re.search(r'parked \((.*)\): recon/', l); parked[m.group(1).lower()] = r.group(1) if r else '?'
    else: swapped.add(m.group(1).lower())

# Tribes files that are copies of another file; retail has the code once, under the other name (2026-11-19: gbase = Core base.cpp)
SAME_AS = {'gbase': 'base'}
swapped |= {k for k, v in SAME_AS.items() if v in swapped}

F = {}
def add(name, verdict, size, rsize, src):
    f = F.setdefault(name, dict(ex=0, exb=0, d=0, db=0, u=0, src=src))
    if verdict in ('EXACT', 'CALLS'): f['ex'] += 1; f['exb'] += rsize or size
    elif verdict == 'DIFF': f['d'] += 1; f['db'] += rsize or size
    else: f['u'] += 1
tab = ROOT + '/tables/tu_report.csv'
for r in csv.DictReader(open(tab)):
    add(r['file'], r['verdict'], int(r['size'] or 0), int(r['retail_size'] or 0), 'table')

recon = {os.path.basename(p)[:-4]: p for p in glob.glob(ROOT + '/recon/*/code/*.cpp')}
def live(name):
    obj = M4 + '/%s.obj' % name
    if not os.path.exists(obj): return name, None, 'no obj'
    out = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/tu_report.py', M4, '--file', name],
                         capture_output=True, text=True, cwd=ROOT).stdout.splitlines()
    rows = []
    for l in out[1:]:
        p = l.split()
        if len(p) >= 5 and p[0].startswith('@') or (len(p) >= 5 and p[1] == '-' or len(p) >= 6 and re.fullmatch(r'[0-9a-f]{6}', p[1] or '')):
            if p[1] == '-': rows.append(('UNPLACED', int(p[2]), 0))
            else: rows.append((p[5], int(p[3]), int(p[4])))
    return name, rows, 'stale' if os.path.getmtime(obj) < os.path.getmtime(recon[name]) else 'recon'
todo = [n for n in recon if n.lower() not in swapped]
if refresh and todo:
    with concurrent.futures.ThreadPoolExecutor(4) as ex:
        for name, rows, src in ex.map(live, todo):
            if not rows: continue
            F.pop(name, None)
            for k in [k for k in F if k.lower() == name.lower()]: F.pop(k)
            for v, s, rs in rows: add(name, v, s, rs, src)

rows = [(k, v) for k, v in F.items() if k.lower() not in swapped and v['exb'] + v['db'] > 0]
for k, v in rows: v['score'] = (v['exb'] + v['db']) / (1 + v['d'] + v['u'])
rows.sort(key=lambda kv: -kv[1]['score'])
age = (time.time() - os.path.getmtime(tab)) / 86400
print('%d files not in the relink (%d swapped in, %d parked)%s' % (len(rows), len(swapped), len(parked), '; STALE TABLE: tables/tu_report.csv is %d days old' % age if age > 7 else ''))
print('%-22s %-6s %5s %8s %4s %7s %4s %7s  %s' % ('file', 'from', 'exact', 'bytes', 'fix', 'bytes', 'unpl', 'score', 'parked'))
for k, v in rows[:top]:
    print('%-22s %-6s %5d %8d %4d %7d %4d %7d  %s' % (k[:22], v['src'], v['ex'], v['exb'], v['d'], v['db'], v['u'], v['score'], parked.get(k.lower(), '')[:70]))

# Files the table above cannot list (no object: they do not compile) or lists too small (their split_map range was cut short at the
# last named function): scripts/gap_owner.py credits the gaps and class rows after them (gate in its docstring: 76%, a hint).
try:
    sys.path.insert(0, ROOT + '/scripts'); import gap_owner
    g = sorted(((k, v) for k, v in gap_owner.credit().items() if v['gap'] + v['anch'] >= 1500), key=lambda kv: -(kv[1]['anch'] + kv[1]['gap']))
    print('-- by split_map + gap_owner.py (probable bytes, incl. code past the named range; not swapped):')
    for k, v in g[:12]:
        print('   %-24s anchored %6d + after it %6d = %6d B%s' % (k[:24], v['anch'], v['gap'], v['anch'] + v['gap'], '   <- cut short' if v['gap'] > v['anch'] else ''))
except Exception as e:
    print('-- gap_owner.py failed: %s' % e)

