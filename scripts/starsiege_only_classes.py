#!/usr/bin/env python3
"""Summarise RTTI classes that have no counterpart in the Tribes source.

usage: python3 -I starsiege_only_classes.py <outdir>
reads  outdir/classes.csv, src_classes.csv, vtable_slot_names.csv, ctor_dtor_candidates.csv,
       strrefs.csv, function_list.csv
writes outdir/starsiege_only_classes.csv
A class counts as Starsiege-only when neither its full name nor its last name component
is declared anywhere in the Tribes tree (template instantiations are judged by their
argument). This is a name test: a Starsiege class may still be a renamed Tribes class.
"""
import sys, os, csv, re, collections
od = sys.argv[1]
R = lambda f: list(csv.DictReader(open(os.path.join(od, f), encoding='latin-1')))
src = set()
for r in R('src_classes.csv'):
    src.add(r['class']); src.add(r['class'].split('::')[-1])
def core(n):
    m = re.match(r'(?:Persistent::TaggedClass|Vector|VectorPtr|SortableVector)<(.+?)\s*\*?>$', n)
    return core(m.group(1)) if m else n
cls = {r['name']: r for r in R('classes.csv')}
bases = {n: [b.split('@')[0] for b in r['bases'].split(';') if b] for n, r in cls.items()}
def chain(c):
    out = []
    while bases.get(c) and len(out) < 20: c = bases[c][0]; out.append(c)
    return out
slots = collections.defaultdict(list)
for r in R('vtable_slot_names.csv'): slots[r['class']].append(r)
cd = collections.defaultdict(list)
for r in R('ctor_dtor_candidates.csv'):
    for c in r['classes_whose_vtable_is_stored'].split(';'): cd[c].append(r['func'])
strs = collections.defaultdict(list)
for r in R('strrefs.csv'): strs[r['func']].append(r['string'])
rows = []
for n, r in cls.items():
    c = core(n)
    if c != n and c in cls: continue           # wrappers reported via their class
    if not re.match(r'^[A-Za-z_][\w:]*$', n) or len(n) < 3: continue   # junk/array names
    if c in src or c.split('::')[-1] in src: continue
    sl = slots.get(n, [])
    funcs = sorted({x['func'] for x in sl if x['kind'] != 'inherited'} | set(cd.get(n, [])), key=lambda x: int(x, 16))
    ss = []
    for f in funcs:
        for s in strs.get(f, []):
            s = ' '.join(s.split())
            if s not in ss and len(s) > 3: ss.append(s)
    rows.append([n, r['size'], ' > '.join(chain(n)), r['tpid'], r['vtables'],
                 sum(1 for x in sl if x['kind'] == 'override'), sum(1 for x in sl if x['kind'] in ('new-virtual', 'override-unnamed')),
                 ';'.join(cd.get(n, [])[:6]), (funcs[0] + '-' + funcs[-1]) if funcs else '',
                 ' | '.join(ss[:6])[:300]])
rows.sort(key=lambda x: int(x[3], 16))
with open(os.path.join(od, 'starsiege_only_classes.csv'), 'w', newline='') as fh:
    w = csv.writer(fh)
    w.writerow(['class', 'size', 'base_chain', 'tpid', 'vtables', 'named_overrides', 'unnamed_virtuals',
                'ctor_dtor_candidates', 'own_func_range', 'sample_strings'])
    w.writerows(rows)
print('starsiege-only classes', len(rows))
