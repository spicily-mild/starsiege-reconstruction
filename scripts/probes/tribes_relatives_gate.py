#!/usr/bin/env python3
"""Gate for scripts/tribes_relatives.py (2026-11-23): for every swapped recon file whose basename is also a Tribes file (a back-port,
so the true Tribes file is known), take its retail .text range from tables/split_map.csv, rank Tribes files by the range's strings
only (no class name given) and count how often the true file is first / in the top 3 / found at all. Files whose range has no
usable string are counted apart (the tool cannot speak for them).
Round 1 (2026-11-23): 99 with strings, first 89 (90%), top 3 94 (95%), found 99 (100%); 29 without strings.
usage (repo root): python3 -I scripts/probes/tribes_relatives_gate.py"""
import csv, os, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, ROOT + '/scripts')
import tribes_relatives as tr
tribes = {}
for d, _, fs in os.walk(ROOT + '/tribes'):
    for f in fs:
        if f.lower().endswith('.cpp'): tribes.setdefault(f.lower(), []).append(os.path.relpath(os.path.join(d, f), ROOT))
sm = {}
for r in csv.DictReader(open(ROOT + '/tables/split_map.csv')):
    if r['section'] == '.text': sm.setdefault(os.path.basename(r['tu']).lower(), []).append((int(r['start'], 16), int(r['end'], 16)))
n = top1 = top3 = found = nostr = 0; miss = []
for line in open(ROOT + '/tools/swaps.txt'):
    if not line.strip() or line.startswith('#'): continue
    src = line.split()[0]; b = os.path.basename(src).lower()
    if b not in tribes or b not in sm: continue
    lo = min(a for a, _ in sm[b]); hi = max(e for _, e in sm[b])
    _, rank = tr.relatives('-', lo, hi)
    if not rank: nostr += 1; continue
    n += 1; names = [os.path.basename(f).lower() for f, _ in rank]
    if names[0] == b: top1 += 1
    if b in names[:3]: top3 += 1
    if b in names: found += 1
    else: miss.append(b)
print('back-ports with strings: %d (no usable string: %d); true file first %d (%.0f%%), top 3 %d (%.0f%%), anywhere %d (%.0f%%)' % (
      n, nostr, top1, 100.0 * top1 / max(n, 1), top3, 100.0 * top3 / max(n, 1), found, 100.0 * found / max(n, 1)))
print('not found:', ', '.join(miss[:30]))
