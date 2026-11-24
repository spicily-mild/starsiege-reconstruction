#!/usr/bin/env python3
"""Probe (2026-11-23): tribes_relatives.py over the whole S1 class queue (each class: its largest code cluster, as make_brief).
Result that day: 610 entries, 367580 B; 121 with a Tribes definition or >=3 strings (70788 B); 23 name ONE defining Tribes file
(14008 B). Several of those files never compiled (compile_coverage_all.csv), so next_targets.py never listed them: 51 non-compiling
Tribes files are not swapped, 11 with a retail range (25344 B: netCSDelegate 7204, snowfall 4568, glidein 3872, gOGLTx 3540, ...).
usage (repo root): python3 -I scripts/probes/queue_tribes_relatives.py > LOG"""
import subprocess, sys, re, csv
sys.path.insert(0, 'scripts'); import tribes_relatives as tr
ms = list(csv.DictReader(open('tables/match_status.csv', newline='', encoding='utf-8', errors='replace')))
def cluster(cls):
    rr = sorted([r for r in ms if r['tu'].startswith('class:') and r['tu'][6:].split('+')[0] == cls], key=lambda r: int(r['addr'], 16))
    if not rr: return None
    cl = [[rr[0]]]
    for r in rr[1:]:
        if int(r['addr'], 16) - int(cl[-1][-1]['addr'], 16) - int(cl[-1][-1]['size']) < 0x1000: cl[-1].append(r)
        else: cl.append([r])
    c = max(cl, key=lambda c: sum(int(r['size']) for r in c))
    return int(c[0]['addr'], 16), int(c[-1]['addr'], 16) + int(c[-1]['size'])
q = subprocess.run(['python3', '-I', 'scripts/class_queue.py', '--top', '700'], capture_output=True, text=True).stdout.splitlines()
rows = []
for l in q:
    m = re.match(r'(\S.*?)\s{2,}(\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+(\d+)\s+(0x[0-9a-f]+)-(0x[0-9a-f]+)', l)
    if not m: continue
    label = m.group(1); cls = label.split(' (')[0].split(' [')[0]
    rg = cluster(cls.split('+')[0]) or (int(m.group(8), 16), int(m.group(9), 16))
    lines, rank = tr.relatives(cls.split('+')[0], rg[0], rg[1], 3)
    name = [x for x in lines if x.startswith('class ')]; name_hit = bool(name) and 'not in tribes' not in name[0]
    nfiles = name[0].count('tribes/') if name_hit else 0
    top = rank[0] if rank else None; ns = len(top[1]) if top else 0
    kind = 'name+str' if name_hit and ns >= 3 else 'name' if name_hit else 'str' if ns >= 3 else ''
    rows.append((len(rows) + 1, cls, int(m.group(3)), kind, nfiles, ns, top[0].replace('tribes/', '') if top else '', name[0][:120] if name else ''))
n = len(rows); s = [r for r in rows if r[3]]
from collections import Counter
print('queue %d entries, %d B; with a relative %d (%d B): %s' % (n, sum(r[2] for r in rows), len(s), sum(r[2] for r in s), dict(Counter(r[3] for r in s))))
print('name hit in ONE file (most likely a file to port):', sum(1 for r in s if r[4] == 1), sum(r[2] for r in s if r[4] == 1), 'B')
for r in s: print('%4d %-38s %6d B %-8s files=%d str=%d %s | %s' % (r[0], r[1][:38], r[2], r[3], r[4], r[5], r[6][:45], r[7][:110]))
