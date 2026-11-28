#!/usr/bin/env python3
"""Probe (2026-11-28): Tribes source files hidden under Starsiege class-run labels. For every `class:A+B+...` label of
tables/match_status.csv with unstarted bytes, each class name (and its last component) is looked up in the Tribes tree (darkstar and
program, Tools/3DMax left out): a .cpp that DEFINES a method of it (`Name::method(` at a line start, after an optional return type).
Why: simGuiBulletSimpleText.cpp (SimGui::BulletSimpleText, 1,036 B unstarted) was queued as a Starsiege-only class run; m_random.cpp,
ts_color.cpp sat under class labels of other classes (those are found by darkstar_accounting.py, not here: this probe needs the class name).
usage (repo root): python3 -I scripts/probes/tribes_classes_in_runs.py [--min BYTES]
Output: per label with a Tribes definer: unstarted bytes, the Tribes file(s) and how many of its methods name the class, and whether
a file of that name is swapped. Last line: labels checked, labels with a definer, labels left out (none of their names in Tribes).
GATE (2026-11-28): the labels of matching code (swapped class runs) give the false-positive side: a Starsiege-only class that a Tribes
file also defines (same name, other class) shows up there too; printed as a count.
Result 2026-11-28 (one round): 663 labels with unstarted code, 61 with a Tribes definer; all known (class runs worked or their Tribes
namesake swapped as our partial files, toolPlugin, glidesfc/obs Surface) except SimGui::BulletSimpleText (996 B unstarted,
simGuiBulletSimpleText.cpp: no class run, no recon file). 169 fully matched labels also have a definer (the same-name noise level).
Log recon/notes/tribes_classes_in_runs_2026-11-28.log."""
import csv, os, re, sys, collections
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
os.chdir(ROOT)
MIN = int(sys.argv[sys.argv.index('--min') + 1]) if '--min' in sys.argv else 0
lab = collections.defaultdict(collections.Counter)
for r in csv.DictReader(open('tables/match_status.csv', newline='', encoding='utf-8', errors='replace')):
    if r['tu'].startswith('class:'): lab[r['tu']][r['status']] += int(r['size'])
defs = collections.defaultdict(collections.Counter)          # last class component -> {tribes file: count}
DEF = re.compile(r'(\w+)::~?\w+[ \t]*\(')        # per line: a definition starts at column 0 and does not end with ';'
for top in ('darkstar', 'program'):
    for dp, dn, fn in os.walk('tribes/' + top):
        rel = os.path.relpath(dp, 'tribes/darkstar').split(os.sep)
        if rel[0] in ('Tools', '3DMax'): dn[:] = []; continue
        for f in fn:
            if not f.lower().endswith(('.cpp', '.c')): continue
            p = os.path.join(dp, f)
            for line in open(p, errors='replace'):
                if not line[:1].isalpha() or '::' not in line or line.rstrip().endswith(';'): continue
                m = DEF.search(line)
                if m: defs[m.group(1)][os.path.relpath(p, 'tribes')] += 1
sw = {re.sub(r'_p\d+[a-z]*$', '', os.path.basename(l.split()[0]).lower().rsplit('.', 1)[0]) for l in open('tools/swaps.txt') if l.strip() and not l.startswith('#')}
out = []; fp = 0; checked = 0
for tu, st in lab.items():
    names = tu[6:].split('+'); hits = collections.Counter()
    for n in names:
        last = re.sub(r'<.*', '', n.split('::')[-1])
        if n.startswith('Persistent::TaggedClass'): continue
        for f, k in defs.get(last, {}).items(): hits[f] += k
    if st['unstarted'] < MIN: continue
    if st['unstarted'] == 0:
        fp += bool(hits); continue
    checked += 1
    if hits: out.append((st['unstarted'], tu, hits))
out.sort(reverse=True)
for b, tu, h in out:
    print('%7d B  %-58s %s' % (b, tu[:58], '; '.join('%s x%d%s' % (f, k, ' [swapped]' if re.sub(r'\.\w+$', '', os.path.basename(f)).lower() in sw else '') for f, k in h.most_common(3))))
print('labels with unstarted code checked: %d, with a Tribes definer: %d; labels of fully matched code with a Tribes definer (same name, maybe another class): %d' % (checked, len(out), fp))
