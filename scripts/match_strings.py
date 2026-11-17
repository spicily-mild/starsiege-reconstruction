#!/usr/bin/env python3
"""Attribute binary functions to Tribes source functions via shared string literals.

usage: python3 -I match_strings.py <outdir>
reads  outdir/strrefs.csv, outdir/src_strings.csv, outdir/functions.csv
writes outdir/string_matches.csv
  bin_func, src_file, src_function, score, n_shared, n_unique_shared, runner_up_score,
  confidence, shared_examples

Scoring: each shared string contributes 1/(#source functions using it) *
1/(#binary functions using it), so a literal found in one place on each side counts 1.0.
Confidence:
  high   : >=2 strings unique on both sides, or score>=2.5, and best >= 2x runner-up
  medium : one string unique on both sides with length>=10 and no tie, or score>=1.2
  low    : anything else with score>0
Every row is a hypothesis about which source function the binary function was
compiled from; it is NOT a proof that the code is unchanged.
"""
import sys, csv, collections, os
od = sys.argv[1]
SKIP_DIRS = ('darkstar/3DMax', 'darkstar/Tools/obsolete')

def norm(s):
    return ' '.join(s.split())

src = collections.defaultdict(set)  # norm string -> {(file, func)}
for r in csv.DictReader(open(os.path.join(od, 'src_strings.csv'), encoding='latin-1')):
    if r['file'].startswith(SKIP_DIRS) or r['function'] == '<global>': continue
    if r.get('assert_macro') and r['assert_macro'] != 'AssertISV': continue  # compiled out
    s = norm(r['string'])
    if len(s) < 4: continue
    src[s].add((r['file'], r['function']))

binf = collections.defaultdict(set)   # func -> strings
users = collections.defaultdict(set)  # string -> funcs
for r in csv.DictReader(open(os.path.join(od, 'strrefs.csv'), encoding='latin-1')):
    s = norm(r['string'])
    if s in src:
        binf[r['func']].add(s); users[s].add(r['func'])

rows = []
for f, ss in binf.items():
    score = collections.Counter(); uniq = collections.Counter(); ex = collections.defaultdict(list)
    for s in ss:
        cands = src[s]
        w = 1.0 / len(cands) / len(users[s])
        for c in cands:
            score[c] += w; ex[c].append(s)
            if len(cands) == 1 and len(users[s]) == 1: uniq[c] += 1
    best = score.most_common(2)
    (bf, bs) = best[0]; ru = best[1][1] if len(best) > 1 else 0.0
    u = uniq[bf]; longest = max(len(s) for s in ex[bf])
    if (u >= 2 or bs >= 2.5) and bs >= 2 * ru: conf = 'high'
    elif (u >= 1 and longest >= 10 and bs > ru) or (bs >= 1.2 and bs > 1.5 * ru): conf = 'medium'
    else: conf = 'low'
    rows.append((f, bf[0], bf[1], round(bs, 3), len(ex[bf]), u, round(ru, 3), conf,
                 ' | '.join(sorted(ex[bf], key=len, reverse=True)[:3])[:200]))
rows.sort(key=lambda r: int(r[0], 16))
with open(os.path.join(od, 'string_matches.csv'), 'w', newline='') as fh:
    w = csv.writer(fh)
    w.writerow(['bin_func', 'src_file', 'src_function', 'score', 'n_shared', 'n_unique_shared',
                'runner_up_score', 'confidence', 'shared_examples'])
    w.writerows(rows)
print('binary funcs with any shared literal:', len(rows))
print(collections.Counter(r[7] for r in rows))
