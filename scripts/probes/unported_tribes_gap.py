#!/usr/bin/env python3
"""Probe (52nd session, 2026-11-25): Tribes files that compile (work/cov/all, compile_coverage.py --all) but have NO recon copy:
where do their functions sit in retail 1.000, and are those bytes unstarted / in a '?gap' row of tables/split_map.csv?

Why: bitstream.cpp (51st) was such a file: compiled, no recon copy, its code in ?gap rows; 30/30 at the first try.
Method: scripts/find_in_retail.py OBJ --top 1 per object; a hit counts at >= MINSCORE% and >= 24 B; the hit address is looked up
in split_map.csv (row tu) and match_status.csv (status). Output: one line per object, best first (unstarted bytes of good hits).

usage (repo root): .venv/bin/python -I scripts/probes/unported_tribes_gap.py [--min 95] [--all]
Score (52nd, 174 objects: 62 darkstar + 112 program): ONE real file found, SimGuiMatrixCtrl (4 of 7 hits here, 7 of 7 EXACT under
port_file.py: the work/cov objects are built with the uncalibrated 'base' set and under-report). At --min 80 nothing else above
150 B except shared helpers inside FearPlugin.cpp (item 1a). A ranking hint; the gate is the port itself."""
import os, sys, re, csv, bisect, subprocess
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
MINSCORE = float(sys.argv[sys.argv.index('--min') + 1]) if '--min' in sys.argv else 95.0
rec = set()
for dp, dn, fn in os.walk(ROOT + '/recon'):
    for f in fn:
        if f.lower().endswith(('.cpp', '.asm', '.c')): rec.add(os.path.splitext(f)[0].lower())
objs = sorted((d, f[:-4]) for d in ('all', 'program') for f in os.listdir(ROOT + '/work/cov/' + d)
               if f.endswith('.obj') and f[:-4].lower() not in rec)
sm = []
for r in csv.DictReader(open(ROOT + '/tables/split_map.csv')):
    if r['section'] == '.text': sm.append((int(r['start'], 16), int(r['end'], 16), r['tu']))
sm.sort(); smk = [s[0] for s in sm]
ms = {}
for r in csv.DictReader(open(ROOT + '/tables/match_status.csv')): ms[int(r['addr'], 16)] = (r['status'], int(r['size'] or 0))
def row(a):
    i = bisect.bisect_right(smk, a) - 1
    return sm[i][2] if i >= 0 and sm[i][0] <= a < sm[i][1] else '-'
out = []
for d, o in objs:
    p = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/find_in_retail.py', ROOT + '/work/cov/%s/%s.obj' % (d, o),
                        '--top', '1'], capture_output=True, text=True).stdout
    nf = good = unst = 0; rows = {}; addrs = []
    for l in p.splitlines():
        m = re.match(r'(\S+)\s+(\d+) B\s+([0-9a-f]+) ([\d.]+)%', l)
        if l.strip(): nf += 1
        if not m: continue
        sz, a, sc = int(m.group(2)), int(m.group(3), 16), float(m.group(4))
        if sc < MINSCORE or sz < 24: continue
        good += 1; addrs.append(a); t = row(a); rows[t] = rows.get(t, 0) + sz
        st = ms.get(a, ('?', 0))[0]
        if st == 'unstarted': unst += sz
    if good or '--all' in sys.argv:
        out.append((unst, d + '/' + o, nf, good, min(addrs) if addrs else 0, max(addrs) if addrs else 0, rows))
out.sort(reverse=True)
print('%-22s %5s %5s %8s  %-8s %-8s  rows (bytes of good hits)' % ('object', 'funcs', 'hits', 'unst B', 'lo', 'hi'))
for unst, o, nf, good, lo, hi, rows in out:
    print('%-22s %5d %5d %8d  %06x %06x  %s' % (o, nf, good, unst, lo, hi,
          ', '.join('%s:%d' % kv for kv in sorted(rows.items(), key=lambda kv: -kv[1])[:4])))
print('(%d objects without a recon copy; %d with hits >= %.0f%% and >= 24 B)' % (len(objs), len(out), MINSCORE))
