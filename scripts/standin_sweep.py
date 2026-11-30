#!/usr/bin/env python3
"""Sweep: the not-yet-exact functions of recon/ that still call a manager by a RAW object id or through a low-confidence stand-in.

Why (2026-11-30, review of the C98/C99 sessions): three functions of 2026-11-29 became exact or functional when a raw
`manager->findObject(0x15)` plus a stand-in `extern` (GUESS 0.2) was replaced by the inline the Tribes header already had
(`Sfx::Manager::Play`, `Sfx::Manager::find`, a `findPM` inline). Each was found alone, as a blocker. This prints all of them at once.

For every function block of recon/*/code/*.cpp (a block starts at a `// 0xADDR` comment line and ends at the next one) it counts
  raw   calls `findObject(0x..)` / `findObject(N)` with a literal id;
  guess calls of a function the same file declares `extern ... (GUESS 0.0-0.2)`;
and keeps the blocks whose address is not `matching` in tables/match_status.csv (the relink decides `matching`). One address found in
several files (a draft and its partial files) is one row. Then: the raw ids by count, and the inline finders our headers hold
(`findObject(<Name>Id)` inside recon/include), which are what a raw id may really be: `python3 -I scripts/sources.py NAME` before use.

usage (repo root): python3 -I scripts/standin_sweep.py [--top N | --all] [--exact] [--file SRC.cpp ...]
  --exact   also count the `matching` functions that still hold a raw id (names to recover; the bytes must stay the same)
  --file    scan these files instead of recon/*/code/*.cpp
A hint list, not a verdict: a row says where to try the header's inline, the strict `try_func.py` (no flag) says whether it helped.
Gate (2026-11-30): the draft simGuiHudChat.cpp of recon f899042~1 (before the fix of 2026-11-29) lists addLine 0x524ef8 with raw 0x15 and the
stand-in playHudSound; the fixed draft lists it with 0x27c only. Whole tree that day: 1170 files, 3892 blocks, 88 not matching
(53,396 B; 26 of them with 0x15, the sound manager), 75 matching (19,524 B).
"""
import csv, glob, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(ROOT)
a = sys.argv[1:]; top = 25
files = []
if '--file' in a: i = a.index('--file'); files = [x for x in a[i + 1:] if not x.startswith('--')]
if '--top' in a: top = int(a[a.index('--top') + 1])
if '--all' in a: top = 10 ** 9
files = files or sorted(glob.glob('recon/*/code/*.cpp'))
st = {}
with open('tables/match_status.csv', newline='') as f:
    for r in csv.DictReader(f): st[int(r['addr'], 16)] = r
RAW = re.compile(r'findObject\((0x[0-9a-fA-F]+|\d+)\)'); BLK = re.compile(r'^// (0x[0-9a-fA-F]{6})\b', re.M)
rows = {}; ids = {}; nblk = 0
for p in files:
    s = open(p, errors='replace').read()
    guess = set(m.group(1) for m in re.finditer(r'^extern [^\n;]*?\b(\w+)\s*\([^\n;]*\)\s*;[^\n]*\(GUESS 0\.[0-2]', s, re.M))
    cuts = [(m.start(), int(m.group(1), 16)) for m in BLK.finditer(s)]
    for k, (pos, ad) in enumerate(cuts):
        body = s[pos:cuts[k + 1][0] if k + 1 < len(cuts) else len(s)]; nblk += 1
        raw = RAW.findall(body); gs = sorted(g for g in guess if re.search(r'\b%s\s*\(' % re.escape(g), body))
        if not raw and not gs: continue
        r = rows.setdefault(ad, {'raw': set(), 'guess': set(), 'files': []})
        r['raw'].update(raw); r['guess'].update(gs); r['files'] += [os.path.basename(p)] * (os.path.basename(p) not in r['files'])
for ad, r in rows.items():
    for i in r['raw']: ids[i] = ids.get(i, 0) + 1
def info(ad): m = st.get(ad); return (m['status'] if m else 'no row'), (int(m['size'] or 0) if m else 0)
open_ = sorted(((info(ad)[1], ad) for ad in rows if info(ad)[0] != 'matching'), reverse=True)
exact = [ad for ad in rows if info(ad)[0] == 'matching']
print('standin_sweep: %d files, %d function blocks; with a raw id or a GUESS<=0.2 stand-in: %d not matching (%d B), %d matching (%d B)' % (
    len(files), nblk, len(open_), sum(z for z, _ in open_), len(exact), sum(info(ad)[1] for ad in exact)))
print('  addr       size  status      raw ids              stand-ins (GUESS<=0.2)          files')
for z, ad in open_[:top]:
    r = rows[ad]
    print('  0x%06x %6d  %-10s  %-19s  %-30s  %s' % (ad, z, info(ad)[0], ' '.join(sorted(r['raw']))[:19], ' '.join(sorted(r['guess']))[:30], ' '.join(r['files'][:2])[:60]))
if len(open_) > top: print('  ... %d more rows (%d B): --all' % (len(open_) - top, sum(z for z, _ in open_[top:])))
print('raw ids in these rows (functions): ' + ', '.join('%s %d' % kv for kv in sorted(ids.items(), key=lambda kv: -kv[1])[:14]))
fin = []
for h in sorted(glob.glob('recon/include/*.h')):
    L = open(h, errors='replace').read().split('\n')
    for n, l in enumerate(L):
        m = re.search(r'findObject\((\w*Id)\)', l)
        if not m or m.group(1) == 'SimObjectId': continue      # the declaration of findObject itself
        fn = next((re.search(r'([\w:~]+)\s*\(', L[j]).group(1) for j in range(n, max(n - 8, -1), -1) if re.search(r'^\S.*\w\s*\(.*\)\s*(const)?\s*$|^\s*(static\s+)?inline\b.*\(', L[j]) and 'findObject' not in L[j]), '?')
        fin.append('%s (%s, %s:%d)' % (fn, m.group(1), os.path.basename(h), n + 1))
print('inline finders in recon/include (%d): ' % len(fin) + '; '.join(fin[:30]) + (' ...' if len(fin) > 30 else ''))
if '--exact' in a:
    print('matching functions that still hold a raw id (names to recover, bytes must not change):')
    for ad in sorted(exact, key=lambda x: -info(x)[1])[:top]:
        print('  0x%06x %6d  %-19s  %s' % (ad, info(ad)[1], ' '.join(sorted(rows[ad]['raw']))[:19], ' '.join(rows[ad]['files'][:2])[:60]))
