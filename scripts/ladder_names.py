#!/usr/bin/env python3
"""Mine the build ladder (every Starsiege exe we hold) for names retail 1.000 lacks: strings and class lineage. Standard library only.
usage (repo root): python3 -I scripts/ladder_names.py [--write]
Made 2026-11-24 after the archive's R050_FINDINGS showed that the names census did not use the pre-release builds (owner: an
oversight failure; find what else was missed). Reads data/builds/*.exe and the 1.003 exe (data/patches/out/1003), and the RTTI
tables work/rtti/<build>/classes.csv (scripts/extract_rtti.py; see class_history.py for the command). Prints one screen:
  1. strings per build, and how many are absent from retail, by kind: source path (.cpp/.h), text with `::`, other text;
  2. strings absent from retail that name a class without a source of member names (tables/names_missing_classes.csv,
     name_source 'no source...'): whole-word match of the class's last name part;
  2b. `Class::member` tokens absent from retail whose Class is a retail class (a member or function name retail lost);
  3. class lineage: for each step of the ladder, classes that vanish and classes that appear, paired when one name holds the
     other's words (HudRadar -> HudMtrRadar) and they share a base or a vtable length within 12 slots.
--write: tables/ladder_lineage.tsv (step, old, new, old size/slots/base, new size/slots/base, retail has new, new is a no-source
class). No strings table is written: the archive publishes one with better kinds, from_archive/docs/R050_strings_by_build.tsv
(every string not in all 15 builds, a column per build; kinds class_member, assert_like, identifier, src_path, text): use that
(build nothing twice). The `text` kind here also holds debug and usage texts that name functions (`Attack::process %s:%i, form %i`,
`parseOrder: ...`, `SetHercOwner: ...`): section 2 does not count them, read them in the archive's table.
Gate (known truth): the pairs HudRadar -> HudMtrRadar, HudShields -> HudMtrShields, HudDamage -> HudMtrDamage, HudTarget ->
HudMtrTarget at the 0064 -> 0147 step (confirmed by hand from the RTTI, EXCHANGE_NOTES N-009) must be found: 4 of 4 (2026-11-24).
A hint list: a pair is a rename to test in the two builds' code, not a proof. Future uses: rerun when a build is added to
data/builds; the strings table is the place to look before guessing a member or file name."""
import sys, os, re, csv, glob, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ORDER = ['0040_19980121', '0064_19980206', '0147_19980721', 'atr2_19980803', '0147_19980803_server', '0183_19980918',
         '0198_19981007', '0215_19981026', '0230_19981112', '0249_19981210', '0263_19990108', 'demo_19990326', '1000_retail',
         '1002_patch', '1003', '1004_19990813_actionpack']
def path(b):
    return os.path.join(ROOT, 'data/patches/out/1003/Starsiege.exe') if b == '1003' else os.path.join(ROOT, 'data/builds/Starsiege_%s.exe' % b)
def strings(p):
    d = open(p, 'rb').read()
    return {m.group().decode('latin-1') for m in re.finditer(rb'[\x20-\x7e]{5,}', d)}
def kind(s):
    if re.search(r'\.(cpp|h|hpp|inl|asm|c)\b', s, re.I) and re.search(r'[\\/]|^\w+\.(cpp|h|asm)$', s, re.I): return 'path'
    if re.search(r'[A-Za-z_]\w*::[A-Za-z_~]', s): return 'scope'
    if re.search(r'[A-Za-z]{3,}', s) and re.fullmatch(r'[\w .,:;!?%\'"()\[\]<>/\\*+=#$@&|~^{}-]+', s): return 'text'
    return 'other'
S = {b: strings(path(b)) for b in ORDER if os.path.exists(path(b))}
builds = [b for b in ORDER if b in S]; ret = S['1000_retail']
nosrc = {}
for r in csv.DictReader(open(os.path.join(ROOT, 'tables/names_missing_classes.csv'))):
    if r['name_source'].startswith('no source'): nosrc[r['class']] = int(r['unstarted_bytes'] or 0)
print('== 1. strings per build (5+ printable); absent from retail by kind')
allabs = collections.defaultdict(list)
for b in builds:
    ab = S[b] - ret; c = collections.Counter(kind(s) for s in ab)
    for s in ab: allabs[s].append(b)
    print('  %-22s %6d strings | absent from retail %5d: path %4d, scope %4d, text %5d' % (b, len(S[b]), len(ab), c['path'], c['scope'], c['text']))
kinds = {s: kind(s) for s in allabs}
print('   distinct absent strings: %d; path %d, scope %d, text %d' % (len(allabs), sum(k == 'path' for k in kinds.values()),
      sum(k == 'scope' for k in kinds.values()), sum(k == 'text' for k in kinds.values())))
last = {c: c.split('::')[-1] for c in nosrc}
GENERIC = {'Data', 'Entry', 'Node', 'Info', 'Event', 'Image', 'State', 'Item', 'Type', 'Order', 'Group', 'Team', 'Point', 'Player', 'Mission', 'Planet', 'Object', 'Camera', 'Sound', 'Message', 'Record', 'Timer', 'Weapon', 'Vehicle', 'Console', 'World'}
word = {c: re.compile(r'(?<![A-Za-z0-9_])%s(?![a-z0-9_])' % re.escape(l)) for c, l in last.items() if len(l) >= 5 and l not in GENERIC}
named = collections.defaultdict(list)
for s in allabs:
    if kinds[s] == 'other': continue
    for c, rx in word.items():
        if rx.search(s): named[s].append(c)
print('== 2. absent strings that name a no-source class: %d strings, %d classes' % (len(named), len({c for v in named.values() for c in v})))
bycls = collections.defaultdict(list)
for s, cs in named.items():
    for c in cs: bycls[c].append(s)
for c in sorted(bycls, key=lambda c: -nosrc[c])[:40]:
    ex = sorted(bycls[c], key=len)[:6]
    print('  %-34s %6d B  %3d strings: %s' % (c, nosrc[c], len(bycls[c]), ' | '.join(x[:60] for x in ex)))
# 2b. member-like names: `Class::member` tokens absent from retail whose Class is a retail class (any, not only no-source)
def section2b(R):
    retc = R['1000_retail']; allc = set().union(*[set(R[b]) for b in R if R[b]])
    lastmap = collections.defaultdict(set)
    for c in retc: lastmap[c.split('::')[-1]].add(c)
    out = collections.defaultdict(list)
    for s in allabs:
        for m in re.finditer(r'(?<![\w:])((?:[A-Za-z_]\w*::)*[A-Za-z_]\w*)::([A-Za-z_~]\w*)', s):
            cls, mem = m.group(1), m.group(2); full = cls + '::' + mem
            if full in allc or any(full in x for x in allc): continue          # a class name itself
            if cls.split('::')[-1] in lastmap: out[full].append(s)
    print('== 2b. `Class::member` tokens absent from retail, Class being a retail class: %d' % len(out))
    for full in sorted(out):
        s = out[full][0]; cls = full.rsplit('::', 1)[0].split('::')[-1]
        tag = 'NO-SOURCE' if any(c in nosrc for c in lastmap[cls]) else ''
        print('   %-44s %-9s %-40s %s' % (full, tag, ' '.join(allabs[s])[:40], s[:70] if s != full else ''))
    return out
# 3. lineage
def rtti(b):
    name = 'Starsiege_' + b; p = os.path.join(ROOT, 'work/rtti', name, 'classes.csv'); out = {}
    if not os.path.exists(p): return None
    for r in csv.DictReader(open(p)):
        n = r['name']
        if '<' in n or '[' in n or not re.fullmatch(r'[A-Za-z_][\w:~]{3,}', n) or int(r['size'] or 0) > 1 << 20: continue   # templates, arrays, false RTTI hits
        m = re.search(r'\((\d+)\)', r['vtables'] or ''); out[n] = (int(r['size'] or 0), int(m.group(1)) if m else 0, (r['bases'] or '').split('@')[0])
    return out
def words(n): return [w.lower() for w in re.findall(r'[A-Z][a-z0-9]+|[A-Z]+(?![a-z])|[a-z0-9]+', n.split('::')[-1])]
R = {b: rtti(b) for b in builds}; rb = [b for b in builds if R[b]]
retc = R['1000_retail']; pairs = []
members = section2b({b: R[b] for b in rb})
print('== 3. class lineage (RTTI of %d builds; templates left out)' % len(rb))
for a, b in zip(rb, rb[1:]):
    gone = set(R[a]) - set(R[b]); new = set(R[b]) - set(R[a]); n = 0
    for o in sorted(gone):
        wo = words(o); best = None
        for w in new:
            ww = words(w)
            if not wo or not ww or wo == ww: 
                if wo == ww and o != w: best = (w, 9); 
                continue
            sub = all(x in ww for x in wo) or all(x in wo for x in ww)
            so, sn = R[a][o], R[b][w]
            near = (so[2] == sn[2] and so[2]) or (so[1] and abs(so[1] - sn[1]) <= 12)
            if sub and near and min(len(wo), len(ww)) >= 2:
                sc = 5 - abs(len(wo) - len(ww))
                if not best or sc > best[1]: best = (w, sc)
        if best:
            w = best[0]; so, sn = R[a][o], R[b][w]; n += 1
            pairs.append((a + ' -> ' + b, o, w, '%d/%d/%s' % so, '%d/%d/%s' % sn, 'yes' if w in retc else 'no', 'yes' if w in nosrc else ''))
    print('  %-16s -> %-22s vanished %3d, appeared %3d, paired %2d' % (a, b, len(gone), len(new), n))
gate = {('SimGui::HudRadar', 'SimGui::HudMtrRadar'), ('SimGui::HudShields', 'SimGui::HudMtrShields'), ('SimGui::HudDamage', 'SimGui::HudMtrDamage'), ('SimGui::HudTarget', 'SimGui::HudMtrTarget')}
print('   gate: %d of 4 known renames found' % len(gate & {(p[1], p[2]) for p in pairs}))
for p in pairs:
    print('   %-34s %-30s -> %-32s %s -> %s%s' % (p[0], p[1], p[2], p[3], p[4], '  NO-SOURCE' if p[6] else ''))
first = {}
for c in nosrc:
    for b in rb:
        if c in R[b]: first[c] = b; break
fc = collections.Counter(first.values())
print('   no-source classes by the first build that has them:', ', '.join('%s %d' % (b, fc[b]) for b in rb if fc[b]), '| in no build:', len(nosrc) - len(first))
if '--write' in sys.argv:
    with open(os.path.join(ROOT, 'tables/ladder_lineage.tsv'), 'w', newline='') as f:
        w = csv.writer(f, delimiter='\t'); w.writerow(['step', 'old', 'new', 'old_size_slots_base', 'new_size_slots_base', 'new_in_retail', 'new_is_no_source'])
        w.writerows(pairs)
    print('written: tables/ladder_lineage.tsv (strings: the archive\'s from_archive/docs/R050_strings_by_build.tsv)')
