#!/usr/bin/env python3
"""Propose names for unnamed sub_XXXXXX functions from source-order layout.

usage: python3 -I propose_sub_names.py <outdir>
reads  outdir/function_list.csv, verified_matches.csv, string_matches.csv, src_functions.csv
writes outdir/sub_name_proposals.csv, outdir/layout_backtest.txt

Why the earlier attempt overlapped: it bracketed each Tribes file by the min/max
address of all its matches, and any stray match (duplicate class names in two files,
template code) stretched ranges over each other. Here a file is never given a range.
We only look at the gap between two *consecutive* anchors in address order:
  * both anchors from the same source file F, lines la < lb, and every function in the
    gap is a sub_  ->  the gap's functions come from F (file attribution).
  * the out-of-line source functions of F defined between la and lb that are not
    already matched anywhere are the candidates. If #candidates == #gap functions they
    are assigned in order ('ordered-fit'); otherwise candidates are listed, unassigned.
  * anchors from different files: the gap is a file boundary; candidates are F1's tail
    and F2's head, listed, unassigned.
Anchors: list names verified at confidence >= 50, plus sub_ functions whose string
literals match a single source function (string_matches high/medium), which are also
proposed directly ('string-anchor').
Confidence numbers come from the leave-one-out backtest written to layout_backtest.txt.
All proposals are guesses about names and origin, not recovered source.
"""
import sys, os, csv, collections, re
od = sys.argv[1]
R = lambda f: list(csv.DictReader(open(os.path.join(od, f), encoding='latin-1')))
L = sorted(R('function_list.csv'), key=lambda r: int(r['start'], 16))
addr = [int(r['start'], 16) for r in L]; name = {int(r['start'], 16): r['name'] for r in L}
is_sub = lambda n: n.startswith('sub_')

srcf = collections.defaultdict(list)  # file -> [(line, func)] out-of-line defs in .cpp
for r in R('src_functions.csv'):
    if r['file'].lower().endswith(('.cpp', '.c')):
        srcf[r['file']].append((int(r['line']), r['function']))
for f in srcf: srcf[f].sort()

anchors = {}  # addr -> (file, line, func, kind, conf)
for r in R('verified_matches.csv'):
    if r['status'] == 'name_match' and int(r['confidence']) >= 50:
        f, l = r['source_loc'].rsplit(':', 1)
        if f.lower().endswith(('.cpp', '.c')):
            anchors[int(r['addr'], 16)] = (f, int(l), r['source_name'], 'list-name', int(r['confidence']))
line_of = {(f, fn): l for f, v in srcf.items() for l, fn in v}
str_props = []
for r in R('string_matches.csv'):
    a = int(r['bin_func'], 16)
    if r['confidence'] in ('high', 'medium') and is_sub(name.get(a, '')) and r['src_file'].lower().endswith(('.cpp', '.c')):
        l = line_of.get((r['src_file'], r['src_function']))
        if l is None: continue
        c = 80 if r['confidence'] == 'high' else 65   # string anchors agreed with list names 150/158
        anchors[a] = (r['src_file'], l, r['src_function'], 'string-anchor', c)
        str_props.append((a, r['src_function'], r['src_file'], l, c))

def fill(anchors, used):
    """returns {addr: (proposed_name|'', file, kind, conf, candidates)}"""
    out = {}
    A = sorted(anchors)
    pos = {a: i for i, a in enumerate(addr)}
    for x, y in zip(A, A[1:]):
        i, j = pos[x], pos[y]
        gap = addr[i + 1:j]
        if not gap or not all(is_sub(name[g]) for g in gap): continue
        fx, lx, _, _, cx = anchors[x]; fy, ly, _, _, cy = anchors[y]
        if fx == fy and lx < ly:
            cands = [fn for l, fn in srcf[fx] if lx < l < ly and fn not in used]
            if len(cands) == len(gap):
                c = 80 if len(gap) == 1 else 75   # backtest ~99%; discounted for selection bias
                for g, fn in zip(gap, cands): out[g] = (fn, fx, 'ordered-fit', c, '')
            else:
                for g in gap:
                    out[g] = ('', fx, 'file-only', 80, ';'.join(cands[:8]) + (';...' if len(cands) > 8 else ''))
        elif fx != fy:
            tail = [fn for l, fn in srcf[fx] if l > lx and fn not in used][:4]
            head = [fn for l, fn in srcf[fy] if l < ly and fn not in used][-4:]
            for g in gap:
                out[g] = ('', f'{fx} | {fy}', 'file-boundary', 25, ';'.join(tail + head))
    return out

used = {v[2] for v in anchors.values()}
props = fill(anchors, used)

# leave-one-out backtest on list-name anchors that sit between two same-file anchors
A = sorted(anchors); tot = collections.Counter(); ok = collections.Counter(); fok = collections.Counter()
for k in range(1, len(A) - 1):
    a = A[k]; f, l, fn, kind, c = anchors[a]
    if kind != 'list-name' or c < 70: continue
    p, q = anchors[A[k - 1]], anchors[A[k + 1]]
    if not (p[0] == q[0] == f): continue
    sub = {x: v for x, v in anchors.items() if x != a}
    real = name[a]; name[a] = 'sub_test'
    res = fill({x: sub[x] for x in (A[k - 1], A[k + 1])}, used - {fn}).get(a)
    name[a] = real
    if not res: continue
    tot[res[2]] += 1; fok[res[2]] += res[1] == f
    ok[res[2]] += res[0] == fn
# random-hide backtest: hide 30% of strong list-name anchors at once, bucket by gap size
import random
gs_tot = collections.Counter(); gs_ok = collections.Counter()
for seed in range(5):
    rnd = random.Random(seed)
    hidden = {a for a, v in anchors.items() if v[3] == 'list-name' and v[4] >= 70 and rnd.random() < 0.3}
    keep = {a: v for a, v in anchors.items() if a not in hidden}
    saved = {a: name[a] for a in hidden}
    for a in hidden: name[a] = 'sub_test'
    res = fill(keep, {v[2] for v in keep.values()})
    for a in hidden: name[a] = saved[a]
    # gap size per hidden function
    Ak = sorted(keep); import bisect
    for a in hidden:
        r = res.get(a)
        if not r or r[2] != 'ordered-fit': continue
        i = bisect.bisect_left(Ak, a); lo, hi = Ak[i - 1], Ak[i]
        g = sum(1 for x in addr if lo < x < hi)
        b = '1' if g == 1 else '2-3' if g <= 3 else '4+'
        gs_tot[b] += 1; gs_ok[b] += r[0] == anchors[a][2]
with open(os.path.join(od, 'layout_backtest.txt'), 'w') as fh:
    fh.write('Leave-one-out: hide a verified (conf>=70) named function between two same-file anchors,\n'
             're-derive it from layout alone.\n')
    for k in tot:
        fh.write(f'{k}: {tot[k]} trials, exact name {ok[k]} ({ok[k]/tot[k]:.1%}), right file {fok[k]} ({fok[k]/tot[k]:.1%})\n')
    fh.write('Random-hide (30% of strong anchors, 5 seeds), ordered-fit accuracy by gap size:\n')
    for b in ('1', '2-3', '4+'):
        if gs_tot[b]: fh.write(f'  gap {b}: {gs_tot[b]} trials, exact name {gs_ok[b]/gs_tot[b]:.1%}\n')
print(open(os.path.join(od, 'layout_backtest.txt')).read())

with open(os.path.join(od, 'sub_name_proposals.csv'), 'w', newline='') as fh:
    w = csv.writer(fh)
    w.writerow(['addr', 'list_name', 'proposed_name', 'source_file', 'source_line', 'method', 'confidence', 'candidates', 'note'])
    for a, fn, f, l, c in str_props:
        w.writerow([f'{a:#x}', name[a], fn, f, l, 'string-anchor', c, '', 'GUESS'])
    for a in sorted(props):
        if a in anchors: continue
        fn, f, kind, c, cands = props[a]
        w.writerow([f'{a:#x}', name[a], fn, f, line_of.get((f, fn), ''), kind, c, cands, 'GUESS'])
print('string-anchor', len(str_props), collections.Counter(v[2] for a, v in props.items() if a not in anchors))
