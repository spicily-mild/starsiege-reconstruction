#!/usr/bin/env python3
"""Census of names (2026-11-24; owner: "How many names found vs how many missing"): retail 1.000 functions with and without a name, the
June 1999 engine names not yet on any retail function, and retail classes by where their member names can come from.
usage (repo root): python3 -I scripts/probes/names_census.py [--csv tables/names_missing_classes.csv]
Reads tables/function_names_retail.csv (best_name, confidence), match_status.csv (status, tu, size), msvc1999_symbols.csv (the June 1999
MSVC debug build, scripts/msvc1999.py), msvc1999_class_sizes.csv, rtti_classes_retail.csv, the class definitions of tribes/ and the fork
headers (scripts/fork_names.py). Class order of preference: a June 1999 PDB layout, a definition in the Tribes tree, the same name in
the fork headers, a similar name there, the same name in the Tribes 2 / V12 checkout (data/tribes2_engine/engine), none. Bytes: every unstarted function is counted once, under the first class of its run label.
What a line means: "named" includes guesses (see the confidence line); "declared in the Tribes tree" means names exist for the Tribes
form of the class, the Starsiege form can differ; a June name "not on any retail function" can be an inline that retail does not have
as a function, or code added after 1.000. No gate: it only counts what the tables say."""
import collections, csv, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
os.chdir(ROOT); sys.path.insert(0, ROOT + '/scripts')
import fork_names as fk

def rows(name):
    return list(csv.DictReader(open('tables/' + name, newline='', encoding='utf-8', errors='replace')))

fn = rows('function_names_retail.csv'); ms = rows('match_status.csv'); st = {r['addr']: r for r in ms}
named = [r for r in fn if r['best_name'].strip()]
print('1. RETAIL FUNCTIONS: %d in the table; named %d (%.1f%%); unnamed %d' % (len(fn), len(named), 100.0 * len(named) / len(fn), len(fn) - len(named)))
def conf(r):
    try: return float(r['confidence'] or 0)
    except ValueError: return 0
b = collections.Counter('>=90' if conf(r) >= 90 else '50-89' if conf(r) >= 50 else '<50' for r in named)
print('   named, by confidence: ' + ', '.join('%s: %d' % (k, b[k]) for k in ('>=90', '50-89', '<50')))
x = collections.Counter(); xb = collections.Counter()
for r in fn:
    k = (st.get(r['addr'], {}).get('status', '?'), 'named' if r['best_name'].strip() else 'unnamed'); x[k] += 1
    try: xb[k] += int(r['size'] or 0)
    except ValueError: pass
for k in sorted(x): print('   %-11s %-8s %6d functions %9d B' % (k[0], k[1], x[k], xb[k]))

if os.path.exists('tables/msvc1999_symbols.csv'):
    sym = rows('msvc1999_symbols.csv')
    fq = {r['qualified'] for r in sym if 'function' in r['kind'].lower() and r['qualified'] and not r['folder'].lower().startswith('3dmax')}
    norm = lambda n: re.sub(r'\s+', '', n).replace('`', '').replace("'", '')
    rnn = {norm(r['best_name']) for r in named}
    hit = sum(1 for q in fq if norm(q) in rnn)
    print('2. JUNE 1999 ENGINE FUNCTION NAMES (exporter left out): %d distinct; a retail function already carries the name: %d; on no retail function yet: %d' % (len(fq), hit, len(fq) - hit))

rt = [r['name'] for r in rows('rtti_classes_retail.csv') if r.get('kind', 'class') == 'class']   # kind: class/type/false (C-rtti-junk, 2026-11-25)
pdb = {r['class'] for r in rows('msvc1999_class_sizes.csv')} if os.path.exists('tables/msvc1999_class_sizes.csv') else set()
txt = subprocess.run(['grep', '-rhoE', r'^\s*(class|struct)\s+(DLLAPI\s+)?[A-Za-z_]\w*\s*($|[:{/])', 'tribes/darkstar', 'tribes/program',
                      '--include=*.h', '--include=*.H', '--include=*.cpp', '--include=*.CPP'], capture_output=True, text=True, errors='replace').stdout
tree = {m.group(3) for m in (re.match(r'\s*(class|struct)\s+(DLLAPI\s+)?(\w+)', l) for l in txt.splitlines()) if m}
idx = fk.index(); fex = {e['bare'] for e in idx}; flo = {fk.loose(e['bare']) for e in idx}
_f = fk.FORKS[:]; fk.FORKS[:] = [('V12', ROOT + '/data/tribes2_engine/engine')]   # Tribes 2 / V12 checkout (R-050, 2026-11-24)
v12 = {e['bare'] for e in fk.index()}; fk.FORKS[:] = _f
by = collections.Counter(); other = tot = 0
for r in ms:
    if r['status'] != 'unstarted': continue
    sz = int(r['size'] or 0); tot += sz
    if r['tu'].startswith('class:'): by[r['tu'][6:].split('+')[0]] += sz
    else: other += sz
def kind(n):
    bare = n.split('::')[-1]
    if '<' in n: return 'g: template instance (names follow its template)'
    if n in pdb: return 'a: Dynamix debug layout (June 1999 PDB)'
    if bare in tree: return 'b: defined in the Tribes tree'
    if bare in fex: return 'c: same name in the fork headers'
    if len(fk.loose(bare)) >= 5 and fk.loose(bare) in flo: return 'd: similar name in the fork headers'
    if bare in v12: return 'e: same name in the V12 tree (2001, later state)'
    return 'f: no source of member names yet'
cat = collections.Counter(); catb = collections.Counter()
for n in rt: cat[kind(n)] += 1; catb[kind(n)] += by.get(n, 0)
print('3. RETAIL CLASSES (RTTI): %d' % len(rt))
for k in sorted(cat): print('   %-52s %5d classes   %8d B of their code unstarted' % (k, cat[k], catb[k]))
norun = sum(v for n, v in by.items() if n not in set(rt))
print('   unstarted code in all: %d B = runs of the classes above %d B + runs whose label is not an RTTI class %d B + outside class runs %d B' % (tot, sum(catb.values()), norun, other))
e = sorted(((by.get(n, 0), n) for n in rt if kind(n).startswith('f:')), reverse=True)
print('   largest classes without a name source: ' + ', '.join('%s %d' % (n, v) for v, n in e[:16]))
if '--csv' in sys.argv:      # one row per retail class: where its member names can come from, and how much of its code is still unstarted
    cnt = collections.Counter()
    for r in ms:
        if r['status'] == 'unstarted' and r['tu'].startswith('class:'): cnt[r['tu'][6:].split('+')[0]] += 1
    w = csv.writer(open(sys.argv[sys.argv.index('--csv') + 1], 'w', newline=''), lineterminator='\n')
    w.writerow(['class', 'name_source', 'unstarted_bytes', 'unstarted_functions'])
    for n in sorted(rt, key=lambda n: (-by.get(n, 0), n)): w.writerow([n, kind(n)[3:], by.get(n, 0), cnt.get(n, 0)])
