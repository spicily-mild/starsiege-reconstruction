#!/usr/bin/env python3
"""Name virtual-method overrides from RTTI vtables and base-class slot names.

usage: python3 -I name_virtual_overrides.py <outdir>
reads  outdir/classes.csv, class_vtables.csv, function_list.csv, sub_name_proposals.csv
writes outdir/vtable_slot_names.csv, outdir/vtable_backtest.txt, outdir/ctor_dtor_candidates.csv

Rule: for class C, vtable slot i holding function f. Walk C's primary-base chain to the
nearest ancestor A whose slot i holds a function with a known method name m
(list name, or an ordered-fit/string-anchor proposal). If f differs from A's slot i,
f is proposed as C::m (an override). If f equals A's, C inherits it (no new name).
Slots past the ancestor's vtable length are new virtuals of C: named C::vfunc_<i>.
Backtest: classes whose override functions already carry list names -> accuracy.
Sibling vote: unnamed overrides of a slot take the name most other overriders of that slot
carry (>=2 named, >=80% agreement); kind 'override-sibling'.
ctor/dtor candidates: functions storing C's vtable address into an object
(mov DWORD PTR [reg(+off)], vtable).
"""
import sys, os, csv, re, collections
od = sys.argv[1]
R = lambda f: list(csv.DictReader(open(os.path.join(od, f), encoding='latin-1')))
lname = {int(r['start'], 16): r['name'] for r in R('function_list.csv')}
known = {}
for a, n in lname.items():
    if not n.startswith(('sub_', 'nullsub', 'j_', 'Parent__')) and '__' in n.strip('_'):
        parts = [x for x in re.sub(r'_\d+$', '', n).split('__') if x]
        if len(parts) >= 2:
            # Class__Class (ctor/dtor style) in a vtable is the virtual destructor
            known[a] = '~' if parts[-1] == parts[-2] or len(parts) == 1 else parts[-1]
for r in R('sub_name_proposals.csv'):
    if r['proposed_name'] and r['method'] in ('ordered-fit', 'string-anchor'):
        known.setdefault(int(r['addr'], 16), r['proposed_name'].split('::')[-1])
cls = {r['name']: r for r in R('classes.csv')}
bases = {n: [b.split('@')[0] for b in r['bases'].split(';') if b] for n, r in cls.items()}
prim = {}
for r in R('class_vtables.csv'):
    prim.setdefault(r['class'], {}).setdefault(r['vtable'], {})[int(r['slot'])] = int(r['func'], 16)
primary = {c: v[min(v, key=lambda x: int(x, 16))] for c, v in prim.items()}
primary_vt = {c: min(v, key=lambda x: int(x, 16)) for c, v in prim.items()}

def chain(c):
    out = []; seen = set()
    while bases.get(c) and c not in seen:
        seen.add(c); c = bases[c][0]; out.append(c)
    return out

def slot_name(c, i):
    # prefer the root-most ancestor that has slot i named: roots (SimObject, ...) are the
    # best-verified names, and the list carries some swapped names in subclasses
    anc = [a for a in chain(c) if i in primary.get(a, {})]
    if not anc: return None, None, 'new'
    for a in reversed(anc):
        f = primary[a][i]
        if f in known: return known[f], a, 'named'
    return None, anc[-1], 'unnamed'

rows = []; bt = collections.Counter(); disagree = []
for c, slots in primary.items():
    for i, f in sorted(slots.items()):
        anc = chain(c)
        inherited = any(primary.get(a, {}).get(i) == f for a in anc[:1])
        m, a, why = slot_name(c, i)
        if inherited:
            kind = 'inherited'
            prop = ''
        elif why == 'named':
            kind = 'override'
            prop = f"{c}::~{c.split('::')[-1]}" if m == '~' else f'{c}::{m}'
        elif why == 'new':
            kind = 'new-virtual'; prop = f'{c}::vfunc_{i}'
        else:
            kind = 'override-unnamed'; prop = f'{c}::{a}_vfunc_{i}'
        cur = lname.get(f, '')
        if kind == 'override' and cur and not cur.startswith(('sub_', 'nullsub')) and '__' in cur:
            bt['trials'] += 1
            lm = re.sub(r'_\d+$', '', cur).split('__')
            good = lm[-1] == m or (m == '~' and lm[-1] == lm[-2] if len(lm) > 1 else False)
            bt['ok'] += good
            if not good: disagree.append((c, i, cur, prop))
            bt['class_ok'] += cur.split('__')[0] == c.split('::')[-1]
        rows.append([c, primary_vt[c], i, f'{f:#x}', cur, kind, prop, a or ''])
# sibling vote: an unnamed override of slot i introduced by ancestor A takes the method name
# that other classes' overrides of (A, i) carry in the list, when >=2 are named and >=80% agree
votes = collections.defaultdict(collections.Counter)
for r in rows:
    if r[5] in ('override', 'override-unnamed') and r[7]:
        nm = known.get(int(r[3], 16))
        if nm: votes[(r[7], r[2])][nm] += 1
sib = 0
for r in rows:
    if r[5] == 'override-unnamed' and r[7]:
        v = votes.get((r[7], r[2]))
        if v:
            (m, c), tot = v.most_common(1)[0], sum(v.values())
            if c >= 2 and c / tot >= 0.8:
                r[5] = 'override-sibling'; r[6] = f"{r[0]}::~{r[0].split('::')[-1]}" if m == '~' else f'{r[0]}::{m}'; sib += 1
print('named by sibling vote', sib)
with open(os.path.join(od, 'vtable_slot_names.csv'), 'w', newline='') as fh:
    w = csv.writer(fh)
    w.writerow(['class', 'vtable', 'slot', 'func', 'list_name', 'kind', 'proposed_name', 'named_from_ancestor'])
    w.writerows(rows)
with open(os.path.join(od, 'vtable_backtest.txt'), 'w') as fh:
    fh.write(f"override slots whose function already has a list name: {bt['trials']}\n"
             f"method name agrees: {bt['ok']} ({bt['ok']/max(1,bt['trials']):.1%})\n"
             f"class name agrees:  {bt['class_ok']} ({bt['class_ok']/max(1,bt['trials']):.1%})\n")
with open(os.path.join(od, 'vtable_backtest.txt'), 'a') as fh:
    fh.write('\nDisagreements (list name vs slot-derived name). Some are list errors, e.g.\n'
             'inspectRead/inspectWrite swaps; some are IDA artefacts (__pure_error_, CRTL linkage):\n')
    for d in disagree: fh.write(f'  {d[0]} slot {d[1]}: list={d[2]} derived={d[3]}\n')
print(open(os.path.join(od, 'vtable_backtest.txt')).read()[:400])
print(collections.Counter(r[5] for r in rows))

# ctor/dtor candidates from vtable stores
vt2cls = {}
for c, v in prim.items():
    for vt in v: vt2cls[int(vt, 16)] = c
asm = sys.argv[2] if len(sys.argv) > 2 else None
if asm:
    import bisect
    starts = sorted(lname); cand = collections.defaultdict(set)
    rx = re.compile(r'^\s*([0-9a-f]+):\s+mov\s+DWORD PTR \[e[a-z]{2}(?:\+0x[0-9a-f]+)?\],0x([0-9a-f]+)$')
    for ln in open(asm):
        m = rx.match(ln)
        if m and int(m.group(2), 16) in vt2cls:
            a = int(m.group(1), 16); s = starts[bisect.bisect_right(starts, a) - 1]
            cand[s].add(vt2cls[int(m.group(2), 16)])
    with open(os.path.join(od, 'ctor_dtor_candidates.csv'), 'w', newline='') as fh:
        w = csv.writer(fh); w.writerow(['func', 'list_name', 'classes_whose_vtable_is_stored'])
        for s in sorted(cand): w.writerow([f'{s:#x}', lname[s], ';'.join(sorted(cand[s]))])
    print('ctor/dtor candidate functions', len(cand))
