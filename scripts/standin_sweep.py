#!/usr/bin/env python3
"""Sweep: the not-yet-exact functions of recon/ that still call a manager by a RAW object id or through a low-confidence stand-in; `--named`: the stand-ins whose retail address already holds another name in the relink map or the names table.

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
  --named [--all] [--root DIR]   (2026-11-30, review of the 126th session) the declarations whose retail address ALREADY holds another
            name: every `extern ...; // 0xADDR ...` line and every `sub_ADDR(...)` declaration (with its enclosing class) of
            recon/include/*.h and recon/*/code/*.cpp against the publics of the last relink's map (work/retail_relink/x.map, or SS_MAP;
            names of swapped objects only: the delinker's labels `@C12_0`, `anc_`, `$..` and the per-file `hsADDR::` namespaces are no
            names) and, where the map has only a label, tables/function_names_retail.csv (method tribes* or carried:verified at
            confidence >= 80). A row = the address is defined by a swapped file under a different name or in a different class, so the
            stand-in cannot link there as written and its real name is known. Rows are ranked by the bytes of the not-matching
            functions that use the stand-in. Then: the addresses declared under two or more extern names. --root scans another tree.
            Why: both stand-ins fixed in the 126th session (`listenerSet`, `worldFarPlane`) and the `sub_471734` that Tank and Herc
            each declared as their own member were named in the relink already; each was found alone, two of them only by a failed
            swap_preflight.
            Column `2nd tier` (2026-11-30, STATUS T3): of the functions that use the stand-in, those tables/second_tier.csv lists as
            function-exact outside the relink (source `recon`; counted only in the file whose copy second_tier.py found exact). Such
            a function is kept out of the relink by the name alone, so the rows are ranked by this column first (its bytes), then
            as before. `--second`: only the rows where it is not 0, each with its functions. The table is as old as the last
            `second_tier.py` run (its date is printed).
A hint list, not a verdict: a row says where to try the header's inline, the strict `try_func.py` (no flag) says whether it helped.
Gate (2026-11-30): the draft simGuiHudChat.cpp of recon f899042~1 (before the fix of 2026-11-29) lists addLine 0x524ef8 with raw 0x15 and the
stand-in playHudSound; the fixed draft lists it with 0x27c only. Whole tree that day: 1170 files, 3892 blocks, 88 not matching
(53,396 B; 26 of them with 0x15, the sound manager), 75 matching (19,524 B).
Gate of --named (2026-11-30, two rounds; round 1 took a global's public `_name` for another name: 175 rows, 76 of them false): on the
recon tree of a5b7adf (before the 126th session's fix) it lists the three known cases, 4 of 4 rows: listenerSet 0x5af93c ->
Sfx::Manager::setListenerTransform, worldFarPlane 0x6eaa10 -> SimTerrain::CurrentScopeDistance, sub_471734 in class Tank and in class
Herc -> Vehicle::sub_471734 (103 rows in all); on the fixed tree none of the four (99 rows, 18 addresses under two or more names;
701 extern declarations with an address, 365 sub_ADDR declarations, 50 extern lines left out). The other 99 rows are NOT scored: a
row is true by construction only as "the map holds another name there"; which of the two names is right is decided with sources.py.
Gate of the `2nd tier` column (2026-11-30, two rounds, the stop; known truth: three rows checked by hand in PlayerManager.cpp, grep line
-> enclosing definition -> its symbol in tables/second_tier.csv). Round 1 (functions found by their `// 0xADDR` block only): 0 rows,
WRONG: 119 of the 159 second-tier functions sit in files without address comments (PlayerManager 60, toolPlugin 51, simVolumetric 4,
snowfall 3, simGuiScrollCtrl 1). Round 2 (found by the symbol too: 40 by block, 118 by symbol, 1 not found: Snowfall::getClass, a macro):
3 of 3 rows equal the hand count: broadcastMessage 1 (onPlayerKilled 0x420a18; processEvent uses it too and is not second tier),
teamCombatValueLimit 1 (onPlayerReady 0x41fbd8), teamMask 0 (the one second-tier function with the word, sendPriorityMessage 0x41bb3c,
has a PARAMETER of that name: left out and printed). Gate met. Whole tree that day: 4 second-tier functions (3,169 B), all in
PlayerManager.cpp, use a stand-in of the list, in 5 rows (teamCombatValueLimit, teamMassLimit, teamIndex, broadcastMessage,
configureVehicle); the other 94 rows have none. Not scored: locals of the same name (a word match), uses through a header inline.
Fix of the block rule (2026-11-30, 129th session; WORK_PACKAGES 4a blocker; two rounds, the stop): round 1, a block ends at the next
`// 0xADDR` line OR the first column-0 `}` line: the 5 false PlayerManager rows of 0x41ccc0 (teamMask, broadcastSound, fn55ac80,
gHostilitiesChanged, setGuiFlags; checked by hand: chooseTeam uses none of them) are gone, one left (sub_4194c4 in "class StaticShape").
Round 2, a class written on ONE line (`class StaticShape {...};` in missionBrief_p2.h) no longer turns the following file-scope
declarations into its members: that row and 17 more class rows were file-scope functions (checked by hand: vehicle_m5.h, shieldState.cpp,
playerPacketStream.cpp); 7 of them come back as file-scope rows. Tree of recon c1408da: 96 -> 85 rows, --second 0 rows (was 6, all false).
The three hand rows of the 127th were fixed by renames in the 128th, so they no longer exist to re-score.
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
RAW = re.compile(r'findObject\((0x[0-9a-fA-F]+|\d+)\)'); BLK = re.compile(r'^// (0x[0-9a-fA-F]{6})\b', re.M); END = re.compile(r'^\}', re.M)


def named(root):
    """--named: declarations of a stand-in whose retail address already holds ANOTHER name (see the docstring)."""
    mp = os.environ.get('SS_MAP', 'work/retail_relink/x.map')
    SYN = re.compile(r'@\w+_\d+$|anc_|\$|hs[0-9a-f]{6}::')            # the delinker's own labels and the per-file hsADDR namespaces
    base = {}; real = {}; on = False
    for l in open(mp, errors='replace'):
        if 'Publics by Name' in l: on = True; continue
        if 'Publics by Value' in l: break
        m = re.match(r'\s*(\d{4}):([0-9A-Fa-f]{8})\s+(.+?)\s*$', l)
        if not m: continue
        if not on:
            if re.match(r'[0-9A-Fa-f]+H\s+_(TEXT|DATA|BSS)\b', m.group(3)): base[m.group(1)] = int(m.group(2), 16)
        elif m.group(1) in base and not SYN.match(m.group(3)):
            real.setdefault(base[m.group(1)] + int(m.group(2), 16), set()).add(m.group(3))
    table = {}
    with open('tables/function_names_retail.csv', newline='') as f:
        for r in csv.DictReader(f):
            if r['best_name'] and (r['method'].startswith(('tribes', 'carried:verified'))) and (r['confidence'] or '0').isdigit() and int(r['confidence']) >= 80:
                table[int(r['addr'], 16)] = '%s [names table: %s %s]' % (r['best_name'], r['method'], r['confidence'])
    def parts(n):
        q = n.split(' [')[0].split('(')[0].strip().split('::'); return q[-1], (q[-2] if len(q) > 1 else '')
    def other(name, cls, ad, before):
        """the name retail's address holds when it is not `name` in scope `cls` ('' = file scope), else None"""
        cands = sorted(real.get(ad, ())) or ([table[ad]] if ad in table else [])
        if not cands: return None
        for n in cands:
            last, qual = parts(n)
            if not qual and '(' not in n and last.startswith('_'): last = last[1:]      # a C++ global's public is `_name`
            if last == name and (qual == cls or (not cls and qual and re.search(r'\bnamespace\s+%s\b' % re.escape(qual), before))): return None
        return cands[0] + (' [relink map]' if ad in real else '')
    EXT = re.compile(r'^[ \t]*extern\b([^;\n]*);[ \t]*//[ \t]*([^\n]*)', re.M)
    SUB = re.compile(r'^(\s*)(?!(?:return|else|delete|case|goto|throw)\b)(?:[\w:<>]+[\s\*&]+)+sub_([0-9a-f]{6})\s*\([^;{]*\)[^;{]*;')
    CLS = re.compile(r'^(?:class|struct)\s+(\w+)\b(?![^{]*;\s*(?://.*)?$)')
    hits = {}; byaddr = {}; n_ext = n_noaddr = n_sub = 0
    srcs = sorted(glob.glob(root + '/include/*.h') + glob.glob(root + '/*/code/*.cpp'))
    for p in srcs:
        s = open(p, errors='replace').read(); fn = os.path.basename(p)
        for m in EXT.finditer(s):
            d = m.group(1).strip()
            if d.startswith('"'): continue
            a = re.match(r'(0x[0-9a-fA-F]{6})\b', m.group(2))
            if not a: n_noaddr += 1; continue
            f = re.search(r'\(\s*\*\s*(\w+)\s*\)', d) or (re.search(r'([\w~]+)\s*\(', d) if '(' in d else re.search(r'(\w+)\s*(?:\[[^\]]*\]\s*)*(?:=.*)?$', d))
            if not f: n_noaddr += 1; continue
            n_ext += 1; name = f.group(1); ad = int(a.group(1), 16)
            byaddr.setdefault(ad, {}).setdefault(name, set()).add(fn)
            o = other(name, '', ad, s[:m.start()])
            if o: hits.setdefault((name, ad, o, 'file scope'), set()).add(fn)
        cur = ''; one = False
        for l in s.split('\n'):
            if one: cur = ''; one = False                  # a class written on one line ends with it (129th: missionBrief_p2.h `class StaticShape {...};`)
            c = CLS.match(l)
            if c: cur = c.group(1); one = '};' in l[c.end():]
            elif l.startswith('};'): cur = ''
            m = SUB.match(l)
            if not m or l.lstrip().startswith('extern') or (not cur and m.group(1)): continue
            n_sub += 1; ad = int(m.group(2), 16)
            o = other('sub_' + m.group(2), cur, ad, s)
            if o: hits.setdefault(('sub_' + m.group(2), ad, o, 'class ' + cur if cur else 'file scope'), set()).add(fn)
    blocks = []
    for p in sorted(glob.glob(root + '/*/code/*.cpp')):
        s = open(p, errors='replace').read(); cuts = [(m.start(), int(m.group(1), 16)) for m in BLK.finditer(s)]
        # a block ends at the next `// 0xADDR` line or at the first column-0 `}` line after it, whichever comes first (2026-11-30, 129th: a
        # draft with few address lines, PlayerManager.cpp since part_move.py, made the block of 0x41ccc0 run over lines 568-1488)
        for k, (pos, ad) in enumerate(cuts):
            end = cuts[k + 1][0] if k + 1 < len(cuts) else len(s); e = END.search(s, pos, end)
            blocks.append((ad, s[pos:e.end() if e else end], os.path.basename(p).rsplit('.', 1)[0]))
    # the second tier (2026-11-30, STATUS T3): functions that are function-exact in a recon file outside the relink (tables/second_tier.csv,
    # source `recon`). One that uses a stand-in of this list is kept out of the relink by the NAME alone: the cheapest rows to work.
    tier = {}; t2 = 'tables/second_tier.csv'
    if os.path.exists(t2):
        with open(t2, newline='') as f:
            for r in csv.DictReader(f):
                if r['source'] == 'recon': tier[int(r['addr'], 16)] = (int(r['size'] or 0), r['file'], r['symbol'])
    # A second-tier function is found in its file by its `// 0xADDR` block, else by its symbol (round 2: PlayerManager.cpp, toolPlugin.cpp,
    # snowfall.cpp, simVolumetric.cpp are Tribes-style files without address comments: 120 of the 159 functions had no block and the
    # column read 0): the mangled name gives Class::name, the body runs from that column-0 definition to the first column-0 `}`.
    have = set((ad, stem) for ad, _, stem in blocks); tblocks = []; how = {'block': 0, 'symbol': 0, 'overloads': 0}; lost = []; srcof = {}
    for p in glob.glob(root + '/*/code/*.cpp'): srcof.setdefault(os.path.basename(p).rsplit('.', 1)[0], p)
    for ad, (size, stem, sym) in sorted(tier.items()):
        if (ad, stem) in have: how['block'] += 1; continue
        q = sym.lstrip('@').split('$q')[0].split('@'); nm = q[-1]; cl = q[-2] if len(q) > 1 else ''
        nm = {'$bctr': cl, '$bdtr': '~' + cl}.get(nm, nm)
        s = open(srcof[stem], errors='replace').read() if stem in srcof and not nm.startswith('$') else ''
        ds = list(re.finditer(r'^(?![ \t/#}])[^;{}()\n]*?\b%s\s*\(' % re.escape((cl + '::' if cl else '') + nm), s, re.M))
        if not ds: lost.append('%s 0x%06x %s' % (stem, ad, (cl + '::' if cl else '') + nm)); continue
        how['symbol'] += 1; how['overloads'] += len(ds) > 1
        for m in ds:
            e = re.search(r'^\}', s[m.start():], re.M)
            tblocks.append((ad, s[m.start():m.start() + e.end()] if e else s[m.start():m.start() + 4000], stem))
    use = {}; use2 = {}; shadow = set()
    names = sorted(set(k[0] for k in hits))
    if names:
        rx = re.compile(r'\b(%s)\b' % '|'.join(map(re.escape, names)))
        for ad, body, stem in blocks:
            for n in set(rx.findall(body)):
                use.setdefault(n, set()).add(ad)
                if ad in tier and tier[ad][1] == stem:                                          # counted in the file whose copy is the exact one
                    sig = body.split('{', 1)[0]
                    if re.search(r'\b%s\b' % re.escape(n), sig[sig.find('('):] if '(' in sig else ''): shadow.add((n, ad)); continue
                    use2.setdefault(n, set()).add(ad)
        for ad, body, stem in tblocks:
            sig = body.split('{', 1)[0]                     # a parameter of the same name is not the stand-in (teamMask in sendPriorityMessage)
            for n in set(rx.findall(body)):
                if re.search(r'\b%s\b' % re.escape(n), sig[sig.find('('):]): shadow.add((n, ad)); continue
                use2.setdefault(n, set()).add(ad)
    def split(n):
        ads = use.get(n, ()); o = [a for a in ads if (st.get(a) or {}).get('status') != 'matching']
        return len(o), sum(int((st.get(a) or {}).get('size') or 0) for a in o), len(ads) - len(o)
    def second(n):
        ads = use2.get(n, ()); return len(ads), sum(tier[a][0] for a in ads), sorted(set(tier[a][1] for a in ads))
    rows = sorted(hits.items(), key=lambda kv: (-second(kv[0][0])[1], -second(kv[0][0])[0], -split(kv[0][0])[1], -split(kv[0][0])[0], kv[0][0]))
    if '--second' in sys.argv: rows = [kv for kv in rows if second(kv[0][0])[0]]
    print('standin_sweep --named (%s; map %s, %s): %d sources; %d `extern ...; // 0xADDR` declarations, %d `sub_ADDR` declarations;' % (
        root, mp, __import__('time').strftime('%Y-%m-%d %H:%M', __import__('time').localtime(os.path.getmtime(mp))), len(srcs), n_ext, n_sub))
    print('  %d declare a name retail\'s address does NOT hold (the relink map names it otherwise, or the names table does at confidence >= 80)%s:' % (
        len(hits), '; --second: the %d rows a second-tier function uses' % len(rows) if '--second' in sys.argv else ''))
    n2 = set(); [n2.update(use2.get(k[0], ())) for k, _ in rows]
    print('  second tier (%s of %s, %d function-exact functions outside the relink): %d of them (%d B) use a stand-in of this list, in %d rows; ranked by that column first' % (
        t2, __import__('time').strftime('%Y-%m-%d %H:%M', __import__('time').localtime(os.path.getmtime(t2))) if os.path.exists(t2) else 'MISSING', len(tier),
        len(n2), sum(tier[x][0] for x in n2), sum(1 for k, _ in rows if use2.get(k[0]))))
    print('    found in their file: %d by the `// 0xADDR` block, %d by the symbol (Class::name at column 0; %d of them with overloads: every body is read); NOT found, so not counted: %d%s' % (
        how['block'], how['symbol'], how['overloads'], len(lost), ' (' + '; '.join(lost[:6]) + (' ...' if len(lost) > 6 else '') + ')' if lost else ''))
    print('    a use is a WORD match in the body; left out: %d where the function has a parameter of that name%s. A local of the same name still counts: read the function.' % (
        len(shadow), ' (' + ', '.join('%s in 0x%06x' % x for x in sorted(shadow)[:5]) + ')' if shadow else ''))
    print('  stand-in                  addr      declared            2nd tier (B)   functions using it: open (B) / matching   what the address holds | declared in | 2nd-tier files')
    for (name, ad, o, where), fl in rows[:top]:
        u = split(name); v = second(name)
        print('  %-24s  0x%06x  %-18s  %2d (%5d B)   %3d (%6d B) / %3d   %s | %s%s' % (name[:24], ad, where[:18], v[0], v[1], u[0], u[1], u[2], o[:86], ' '.join(sorted(fl)[:3]) + (' +%d' % (len(fl) - 3) if len(fl) > 3 else ''),
              ' | ' + ' '.join(v[2][:3]) if v[2] else ''))
        if '--second' in sys.argv:
            for x in sorted(use2[name]): print('      0x%06x %5d B  %s' % (x, tier[x][0], tier[x][1]))
    if len(rows) > top: print('  ... %d more rows: --all' % (len(rows) - top))
    two = sorted(((ad, d) for ad, d in byaddr.items() if len(d) > 1), key=lambda kv: -sum(len(v) for v in kv[1].values()))
    print('  one address under two or more extern names: %d addresses (only one name can link once the defining file is swapped):' % len(two))
    for ad, d in two[:top]:
        print('    0x%06x  %s%s' % (ad, '; '.join('%s (%d: %s)' % (n, len(v), sorted(v)[0]) for n, v in sorted(d.items(), key=lambda kv: -len(kv[1])))[:150],
                                  '  -> ' + sorted(real[ad])[0][:60] if ad in real else ''))
    if len(two) > top: print('    ... %d more: --all' % (len(two) - top))
    print('  left out: %d extern lines whose comment does not start with a 0xADDR (or that did not parse); addresses the map holds only under a delinker label'
          ' and the table does not name (still true stand-ins); members that are not named sub_ADDR; uses inside headers (inlines).' % n_noaddr)
    print('  A row is a fact about the NAME (it cannot link there as written); whether the real spelling moves a function: `sources.py NAME`, then strict try_func.py.')

if '--named' in a:
    named(a[a.index('--root') + 1] if '--root' in a else 'recon'); sys.exit(0)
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
