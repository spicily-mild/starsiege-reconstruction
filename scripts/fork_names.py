#!/usr/bin/env python3
"""Names from a third party's re-created Tribes game headers: which retail 1.000 classes have a same-named class there (2026-11-23).

Why: the TribesRebirth tree lacks the game headers (program/inc). Two forks re-created them (AlexHuck 2021: 213 files; dwayneyuen
2022: 51 stubs), by reverse engineering Tribes 1.11 and from the uses in the 205 game .cpp files. Owner, 2026-11-23: "Even if there
are differences in r-049 files, the class names etc are likely HIGHLY informed you need that information". So they are read for NAMES
(class, base classes, member functions, data members, enum and id constants) before a class run. What they are NOT: Dynamix files.
A member NAME that a Tribes .cpp uses is Dynamix's; member ORDER, sizes and constant VALUES are the fork author's work and stay
guesses until retail shows them (the layout is decided from retail, CLAUDE.md). Quote a name taken from here as "fork header (AlexHuck)".

usage (repo root):
  python3 -I scripts/fork_names.py --survey [--all]   retail RTTI classes against the fork's classes: exact bare-name matches and
                                                 looser ones (prefixes Fear/FearGui/FG/Gui/ES/Sim/Hud dropped), with the unstarted
                                                 bytes of each class (tables/match_status.csv); --all also lists matched classes
                                                 that have no unstarted code
  python3 -I scripts/fork_names.py CLASS [--body]     the fork's declaration(s) of CLASS (bare name, any namespace; loose match
                                                 when there is no exact one): file, namespace, bases, counts; --body prints it
  python3 -I scripts/fork_names.py --grep WORD        lines of the fork headers that hold WORD (an id, an enum value, a member)
  python3 -I scripts/fork_names.py --dir TREE ...    the same over another header tree, read recursively (2026-11-24: the
                                                 Tribes 2 / V12 checkout data/tribes2_engine/engine, R-050; shown as "AlexHuck"
                                                 in the fork column). Check of --dir: 1022 classes in 375 headers, survey = the
                                                 earlier symlink-flattened run (66 exact, 33 loose).
Folders read: data/tribes_forks/alexhuck_cf52c2e/program/inc and data/tribes_forks/dwayneyuen_9425f7d/program/inc (made with
`git -C tribes archive REV program/inc | tar -x -C DIR`; the forks are refs in tribes/.git). Private like tribes/: nothing printed
here goes into the exchange.
Gate (two rounds at most): the one known game-layer pair must be found, retail SimGui::SmackerCtrl = Tribes FearGui::SmackerCtrl
(fearGuiSmacker.h): found by exact bare name (2026-11-23, round 1). A lead tool: a same name is a class to READ, not a proof."""
import csv, os, re, sys, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OTHER_TREE = None   # set by --dir
FORKS = [('AlexHuck', ROOT + '/data/tribes_forks/alexhuck_cf52c2e/program/inc'),
         ('dwayneyuen', ROOT + '/data/tribes_forks/dwayneyuen_9425f7d/program/inc')]
TOK = re.compile(r'\bnamespace\s+(\w+)\s*\{|\b(class|struct)\s+(?:DLLAPI\s+)?(\w+)\s*(?:final\s*)?(:[^{;]*)?\{|\{|\}')
PREFIX = re.compile(r'^(FearGui|Fear|FG|Gui|ES|Sim|Hud|Herc|Tribes)+', re.I)

def strip(text):
    text = re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), text, flags=re.S)
    text = re.sub(r'//[^\n]*', '', text)
    return re.sub(r'"(?:\\.|[^"\\\n])*"', '""', text)

def classes(path):
    """-> list of (qualified name, bare, bases, body text) for every class/struct DEFINED in the file."""
    text = strip(open(path, 'rb').read().decode('latin-1'))
    out, stack = [], []
    for m in TOK.finditer(text):
        if m.group(1): stack.append(('ns', m.group(1), None))
        elif m.group(3): stack.append(('cl', m.group(3), (m.end(), (m.group(4) or '')[1:].strip())))
        elif m.group(0) == '{': stack.append(('{', '', None))
        elif stack:
            kind, name, info = stack.pop()
            if kind == 'cl':
                q = '::'.join(s[1] for s in stack if s[0] in ('ns', 'cl'))
                out.append(((q + '::' if q else '') + name, name, re.sub(r'\s+', ' ', info[1]), text[info[0]:m.start()]))
    return out

def index():
    idx = []
    for label, d in FORKS:
        if not os.path.isdir(d): continue
        for top, dirs, files in os.walk(d):
          dirs[:] = sorted(x for x in dirs if x != '.git')
          for fn in sorted(files):
            if not fn.lower().endswith('.h'): continue
            fn = os.path.relpath(os.path.join(top, fn), d)
            for q, bare, bases, body in classes(os.path.join(d, fn)):
                idx.append(dict(fork=label, file=fn, q=q, bare=bare, bases=bases, body=body))
    return idx

def loose(name):
    return PREFIX.sub('', name).lower() or name.lower()

def counts(body):
    depth0 = re.sub(r'\{[^{}]*\}', '{}', body)
    for _ in range(4): depth0 = re.sub(r'\{[^{}]*\}', '{}', depth0)
    fn = len(re.findall(r'\w\s*\([^;{}]*\)\s*(?:const\s*)?(?:=\s*0\s*)?[;{]', depth0))
    stm = [s for s in depth0.split(';') if s.strip() and '(' not in s and not re.search(r'\b(enum|typedef|friend|using|class|struct)\b', s)]
    return fn, len(stm)

def unstarted():
    by = collections.Counter()
    for r in csv.DictReader(open(ROOT + '/tables/match_status.csv', newline='', encoding='utf-8', errors='replace')):
        if r['status'] == 'unstarted' and r['tu'].startswith('class:'):
            for c in r['tu'][6:].split('+'): by[c] += int(r['size'] or 0)
    return by

def survey(show_all):
    idx = index()
    exact = collections.defaultdict(list); lo = collections.defaultdict(list)
    for e in idx:
        if e['fork'] == 'AlexHuck' or e['bare'] not in exact: exact[e['bare']].append(e)
        lo[loose(e['bare'])].append(e)
    uns = unstarted()
    rt = [r['name'] for r in csv.DictReader(open(ROOT + '/tables/rtti_classes_retail.csv', newline='')) if r.get('kind', 'class') == 'class']
    rows = []
    for name in rt:
        bare = name.split('::')[-1]
        hit = exact.get(bare); kind = 'exact'
        if not hit:
            hit = [e for e in lo.get(loose(bare), []) if len(loose(bare)) >= 5]; kind = 'loose'
        if not hit: continue
        e = hit[0]
        rows.append((uns.get(name, 0), kind, name, e['q'], e['file'], e['fork'], e['bases'][:50], counts(e['body'])))
    print('fork classes defined: %d in %d files (AlexHuck %d, dwayneyuen %d); retail RTTI classes: %d' % (
        len(idx), len({(e['fork'], e['file']) for e in idx}), sum(e['fork'] == 'AlexHuck' for e in idx),
        sum(e['fork'] == 'dwayneyuen' for e in idx), len(rt)))
    for kind in ('exact', 'loose'):
        k = [r for r in rows if r[1] == kind]
        print('%s name match: %d retail classes, %d of them with unstarted code (%d B unstarted)' % (
            kind, len(k), sum(1 for r in k if r[0]), sum(r[0] for r in k)))
    print('%-7s %8s  %-38s %-38s %-26s fn/data  bases' % ('match', 'unst. B', 'retail class', 'fork class', 'fork header'))
    for r in sorted(rows, key=lambda r: (r[1] != 'exact', -r[0], r[2])):
        if not r[0] and not show_all: continue
        print('%-7s %8d  %-38s %-38s %-26s %3d/%-3d  %s' % (r[1], r[0], r[2][:38], r[3][:38], r[4][:26], r[7][0], r[7][1], r[6]))

def lines_for(cls):
    """Summary lines for a brief (tribes_relatives.py): the fork's classes named like CLS, exact first, else loose."""
    idx = index(); bare = cls.split('::')[-1]
    hit = [e for e in idx if e['bare'] == bare]; kind = 'same name'
    if not hit:
        hit = [e for e in idx if loose(e['bare']) == loose(bare) and len(loose(bare)) >= 5]; kind = 'similar name'
    out = []
    for e in hit[:4]:
        fn, dm = counts(e['body'])
        out.append(((OTHER_TREE or 'fork header (%s, re-created: names informed, layout and values guessed)')+', %s: %s  class %s%s  [%d function, %d data declarations]; '
                   'read it: python3 -I scripts/fork_names.py %s --body') % (e['fork'], kind, e['file'], e['q'], ' : ' + e['bases'] if e['bases'] else '', fn, dm, e['bare']))
    return out or ['fork headers (re-created Tribes game headers): no class named like `%s`' % bare]

def lookup(cls, body):
    idx = index(); bare = cls.split('::')[-1]
    hit = [e for e in idx if e['bare'] == bare] or [e for e in idx if loose(e['bare']) == loose(bare)]
    if not hit: print('fork headers: no class named like %s' % bare); return 1
    for e in hit:
        fn, dm = counts(e['body'])
        print(((OTHER_TREE or 'fork header (%s, re-created: names informed, layout and values guessed)')+': %s  class %s%s  [%d function, %d data declarations]') % (
            e['fork'], e['file'], e['q'], ' : ' + e['bases'] if e['bases'] else '', fn, dm))
        if body:
            for ln in e['body'].split('\n'):
                if ln.strip(): print('   ' + ln.rstrip()[:160])
    return 0

def grep(word):
    n = 0
    for label, d in FORKS:
        if not os.path.isdir(d): continue
        for fn in sorted(os.listdir(d)):
            for i, ln in enumerate(open(os.path.join(d, fn), 'rb').read().decode('latin-1').split('\n'), 1):
                if word in ln:
                    n += 1
                    if n <= 60: print('%s/%s:%d: %s' % (label, fn, i, ln.strip()[:150]))
    print('%d lines hold %r' % (n, word)); return 0 if n else 1

if __name__ == '__main__':
    a = sys.argv[1:]
    if len(a) > 1 and a[0] == '--dir':        # another header tree (recursive), e.g. data/tribes2_engine/engine
        OTHER_TREE = 'header tree ' + a[1].replace('%', '%%') + ' (%s label; a later state: names only)'
        FORKS[:] = [('AlexHuck', os.path.abspath(a[1]))]; a = a[2:]
    if not a: sys.exit(__doc__)
    if a[0] == '--survey': survey('--all' in a)
    elif a[0] == '--grep' and len(a) > 1: sys.exit(grep(a[1]))
    else: sys.exit(lookup(a[0], '--body' in a))
