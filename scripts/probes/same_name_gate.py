#!/usr/bin/env python3
"""Gate of tribes_relatives.same_name_files (2026-11-27): does a class's name find its Tribes file?
Truth: the swapped recon files whose base name is also a Tribes .cpp (back-ports: the true Tribes file is known) and that have a verified
code range (tables/split_verified.csv). The classes of such a file = the class names of the named functions in that range
(tables/match_status.csv, `Class::member`, namespace aside), with at least 3 functions there and more functions in this file than in any other.
Per (class, file) pair: FOUND when same_name_files(class) holds the true file, ONLY when it holds nothing else.
A class named unlike its file (helper classes, several classes in one file) cannot be found: the score is the share of classes this
lead line covers, and the wrong answers it gives.
usage (repo root): python3 -I scripts/probes/same_name_gate.py [--misses]
Score 2026-11-27 (one round): 213 classes; the name finds the true file for 88 (41%), and only it for 79; another file for 1 (Base, in
persist.cpp: the name gives base.cpp, simguibase.cpp); nothing for 124. A hit is right 88 times of 89 (98.9%); no hit says nothing."""
import csv, os, re, sys, collections
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); os.chdir(ROOT); sys.path.insert(0, ROOT + '/scripts')
import tribes_relatives as tr
tribes = collections.defaultdict(list)
for d, _, fs in os.walk('tribes'):
    for f in fs:
        if f.lower().endswith('.cpp'): tribes[f.lower()].append(os.path.join(d, f))
ver = []
for r in csv.DictReader(open('tables/split_verified.csv')):
    b = os.path.basename(r['file']).lower()
    if r['text_start'] and b in tribes: ver.append((int(r['text_start'], 16), int(r['text_end'], 16), b))
ver.sort()
cnt = collections.defaultdict(collections.Counter)
for r in csv.DictReader(open('tables/match_status.csv', newline='', encoding='utf-8', errors='replace')):
    m = re.match(r'(?:[A-Za-z_]\w*::)*([A-Za-z_]\w*)::~?\w+', r['name'] or '')
    if not m: continue
    a = int(r['addr'], 16); f = next((b for lo, hi, b in ver if lo <= a < hi), None)
    if f: cnt[m.group(1)][f] += 1
pairs = [(c, v.most_common(1)[0][0]) for c, v in cnt.items() if v.most_common(1)[0][1] >= 3]
found = only = wrong = 0; miss = []
for c, f in pairs:
    got = [os.path.basename(x).lower() for x in tr.same_name_files(c)]
    if f in got: found += 1; only += len(set(got)) == 1
    elif got: wrong += 1; miss.append('%s: in %s, the name gives %s' % (c, f, ', '.join(got)))
    else: miss.append('%s: in %s, the name gives nothing' % (c, f))
print('classes with 3+ named functions in a swapped Tribes-named file: %d; the name finds the true file: %d (%.0f%%), and only it: %d; the name gives another file: %d (%.0f%%); nothing: %d'
      % (len(pairs), found, 100.0 * found / max(len(pairs), 1), only, wrong, 100.0 * wrong / max(len(pairs), 1), len(pairs) - found - wrong))
if '--misses' in sys.argv:
    for m in miss: print('  ' + m)
