"""Classify the whole diff of every draft that still differs from retail (slot, register, order, copies, const, structure) and measure its distance in instructions.

usage: python3 -I scripts/draft_classes.py [--functional [--check] | --list CSV | --one SRC SYMBOL 0xADDR] [--no-compile] [--out PATH]
  --check       (with --functional; --functional --check --list CSV reads another copy of the table) the lost-draft check, 2026-12-06: every row of
                functional.csv must have its file (an existing .cpp), compile, hold a symbol for its function (the name from the master tables, else the
                best by size), of about the retail size (within 10%, not tested for class slot: a bigger frame widens the displacements), classed exact,
                slot, register or order (structure with d2 <= 4 only when the reason says structure/copies/spill/extra/one instruction/differs by);
                one FAIL line per failing row with the reason, then `functional check: N rows, M failed`, exit status 1 when M > 0
  --out PATH    write the table to PATH instead of tables/draft_classes.csv or $SS_WORK/dc/ (so a test run never touches the real table)
  default       rows with state draft_diff of recon/notes/reports/open_ranges_2026-12-05.csv and open_ranges_survey2_2026-12-05.csv
                -> tables/draft_classes.csv (sorted by class, then the SMALLEST of d0/d1/d2: the three are not monotone, each level is aligned by
                   difflib on its own, 31 of 380 rows had d2 > d1 or d1 > d0 on 2026-12-06; then d2, d1, d0) and one stdout line per class (count, bytes, median distance)
  --functional  the rows of tables/functional.csv instead; prints the rows whose class is neither register nor slot, and the register
                rows by sub; table to $SS_WORK/functional_classes.csv (or work/dc/)
  --list CSV    any csv with addr and file columns (name and size columns are used when present); table beside the csv's name in work/dc/
  --one SRC SYMBOL 0xADDR   one function, printed as a row (SYMBOL is the exact mangled name or a substring)
  --no-compile  use cached objects only (cache: $SS_WORK/dc or work/dc, key = md5 of the source's content since 2026-12-06, was path + mtime; headers are NOT part of the key: a header edit
                needs a new SS_WORK folder)
Per row: compile the file once (Borland 5.02 under Wine, a timeout is retried once), find the symbol (the name gives "@Class@method$q",
ctor "@Class@$bctr$", dtor "@Class@$bdtr$", "sub_54cbf0" literal; no unique symbol: the _TEXT publics within 40% of the size, the 6
nearest by size tried, highest strict similarity wins: sym_by = name | symfind | best; since 2026-12-06 scripts/symfind.py is asked before the best-of-six, and a row whose function is in the
relink since the survey, by work/m4/prep.log, is left out and counted), run funcdiff --json (needs .venv), align n0/n1/n2
(strict, -s, -S) with difflib and class the whole diff. Columns: addr size name file symbol sym_by strict_pct s_pct S_pct d0 d1 d2
hunks size_delta class sub detail first. d_k = over the non-equal opcodes the sum of max(compiled run, retail run); hunks = non-equal
opcodes at the loosest level that still differs; first = retail address | compiled text | retail text of the first such row.
CLASSES (first that applies; the rules are in classify()): exact (d0=0) / slot (d1=0; sub frame|order) / register (d2=0; sub swap = one
bijection of registers over the whole function, local = the mapping changes inside, operand-order = only the order of base and
index inside one address operand differs, [ebx+esi-4] against [esi+ebx-4], not a renaming: the detail lists the compiled offsets; such rows are left out of the
mapping) / order (same n2 multiset; sub block|local) /
copies (only mov reg,reg, mov reg<->[SLOT], push/pop reg, xchg rows differ) / const (every hunk a one-to-one replace, only a number
differs; seeded 2026-12-06 in scratch copies of exact sendConnectInfo 0x45cecc: a member offset, an allocation size and a constant each class const, so the class
works and "0 of 380 rows" is a fact: the numbers that differ in the drafts sit in rows of another shape, which is structure) / structure (the rest; sub "copies+const" when removing copies leaves only const hunks). Median distance in the summary is
d0 for exact and slot, d1 for register, d2 for the others.
LEAVES OUT (the last output line counts it): rows whose file is not an existing .cpp, files that do not compile (or time out twice),
no symbol found, funcdiff errors, rows without a cached object under --no-compile, duplicate (addr, file) rows; it also says how many
best-by-size candidates were not tried. 2026-12-06 also leaves out: a `ret N` function is read as (bad) rows by funcdiff (its padding strip), reg_map treats them as the ret; a compiled symbol that
carries a stub after its ret (0x419354, 29 B) is structure and fails --check. The register mapping skips the whole prologue and epilogue (push/pop of saved
registers after `mov ebp,esp`, `add esp,N`, `mov esp,ebp`); before only the pushes at the very start, which made swaps read local.
Not seen: call and jump targets (normalised to L at every level), registers inside a call or
jump operand, headers that changed since the cached object, the compile flags beyond SETS['base'].
Gate (2026-12-06, round 2 of 2, truth = our own records; command: SS_WORK=work/t190/draft_classes python3 -I scripts/draft_classes.py --functional,
then the default run, then the blockers pick of the report): (1) tables/functional.csv, 66 rows whose reason names register, slot, frame or
-S/-s: 29 come out register or slot; of the 37 others 34 are exact now (33 "byte-equal ... -S 100%" rows whose reason is loose, 1 stale: the
file was swapped), 2 are order (reasons name an order), 1 record contradicted (0x44c720: the file now gives 12%): tool wrong 0 of 66
(round 1: 1, 0x5a0f18, funcdiff's padding strip eats the 00 of `ret 8` on the compiled side; round 2 drops that tail). Gate <= 5%: PASSED.
(2) tables/blockers.csv, 12 open rows whose text names the kind and whose function has a draft: round 1 9 of 12, round 2 10 of 12 (needed
10): PASSED at the limit; the two misses (0x4f830c "registers and spills", 0x4bf000 "spills the colour to a stack temp") are structure
because an inc/dec on a stack slot or an added row is more than a copy. Distribution over the 401 draft rows: see the report.
"""
import csv, collections, difflib, hashlib, json, os, re, statistics, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c
WORK = os.path.join(ROOT, os.environ['SS_WORK']) if os.environ.get('SS_WORK') else ROOT + '/work'
CACHE = WORK + '/dc'
PY = ROOT + '/.venv/bin/python'
CLASSES = ['exact', 'slot', 'register', 'order', 'copies', 'const', 'structure']
COLS = 'addr size name file symbol sym_by strict_pct s_pct S_pct d0 d1 d2 hunks size_delta class sub detail first'.split()
OPEN = [ROOT + '/recon/notes/reports/' + n for n in ('open_ranges_2026-12-05.csv', 'open_ranges_survey2_2026-12-05.csv')]
REG = re.compile(r'\b(e[abcd]x|e[sd]i|ebp|esp|[abcd]x|[sd]i|bp|sp|[abcd][lh])\b')
PARENT = {'ax': 'eax', 'al': 'eax', 'ah': 'eax', 'bx': 'ebx', 'bl': 'ebx', 'bh': 'ebx', 'cx': 'ecx', 'cl': 'ecx', 'ch': 'ecx',
          'dx': 'edx', 'dl': 'edx', 'dh': 'edx', 'si': 'esi', 'di': 'edi', 'bp': 'ebp', 'sp': 'esp'}
NUM = re.compile(r'0x[0-9a-f]+|\b\d+\b')
COPY = re.compile(r'^(?:mov|xchg) (?:R|r8|r16), (?:R|r8|r16)$|^mov (?:R|r8|r16), (?:\w+ ptr )?\[SLOT\]$|^mov (?:\w+ ptr )?\[SLOT\], (?:R|r8|r16)$|^(?:push|pop) R$')

def ratio_d(a, b):
    """-> (ratio x 100, d, opcodes) for two lists of rows: d = sum over non-equal opcodes of max(run lengths)"""
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False); ops = [o for o in sm.get_opcodes() if o[0] != 'equal']
    return sm.ratio() * 100, sum(max(i2 - i1, j2 - j1) for _, i1, i2, j1, j2 in ops), ops

def is_const(ca, ra):
    """one-to-one replace, same shape, only numbers differ -> list of 'c|r' pairs, else None"""
    if len(ca) != len(ra) or not ca: return None
    out = []
    for x, y in zip(ca, ra):
        if x == y: continue
        nx, ny = NUM.findall(x), NUM.findall(y)
        if NUM.sub('N', x) != NUM.sub('N', y) or len(nx) != len(ny): return None
        out += ['%s|%s' % p for p in zip(nx, ny) if p[0] != p[1]]
    return out or None

def addr_order(x, y):
    """True when two operand texts differ only in the order of the terms inside a [..] address (base and index swapped): [ebx + esi - 4] / [esi + ebx - 4]"""
    def norm(t): return re.sub(r'\[([^\]]*)\]', lambda m: '[' + '+'.join(sorted(q.lstrip('+') for q in re.findall(r'[+-]?[^+-]+', m.group(1).replace(' ', '')))) + ']', t)
    return x != y and norm(x) == norm(y)

def reg_map(cr, rr, d1):
    """pair the rows (equal at n2) and read the register renaming compiled -> retail -> (sub, detail)"""
    seq, cnt, oo = [], collections.Counter(), []; skip = set()
    k = 0                                       # the saved registers (leading pushes, the pops before each ret) keep their order whoever holds what
    while k < len(cr) and (cr[k][1] == 'push' and REG.fullmatch(cr[k][2]) or cr[k][2] == 'ebp, esp' or cr[k][1] in ('add', 'sub') and cr[k][2].startswith('esp,')):
        if cr[k][1] == 'push': skip.add(k)       # 2026-12-06: the whole prologue (push ebp; mov ebp,esp; add esp,N; push ebx/esi/edi), not only the pushes before the first other row
        k += 1
    for k, a in enumerate(cr):
        if a[1] == 'ret' or a[1:3] == ['(bad)', 'db 0xc2']:                 # `ret N` that funcdiff's padding strip broke into (bad) rows
            j = k - 1
            while j >= 0 and (cr[j][1] == 'pop' and REG.fullmatch(cr[j][2]) or cr[j][2] == 'esp, ebp' or cr[j][1] == 'leave'):
                if cr[j][1] == 'pop': skip.add(j)
                j -= 1
    # verifier 2026-12-06: a prologue with another row between its pushes (push ebx / mov ebx,eax / push esi) left the later saves in the
    # mapping and three true swaps read local (0x477c54, 0x536758, 0x4692dc). A saved register is one an epilogue pops: its FIRST push is the
    # save (a later push of it is an argument and stays in the mapping).
    for r in {cr[j][2] for j in list(skip) if cr[j][1] == 'pop'}:
        for k, a in enumerate(cr):
            if a[1] == 'push' and a[2] == r: skip.add(k); break
    for k, (a, b) in enumerate(zip(cr, rr)):
        if k in skip: continue
        if a[1] in ('call', 'jmp') or a[1].startswith('j'): continue
        if addr_order(a[2], b[2]): oo.append(a[0]); continue                # 2026-12-06: not a renaming, the operand's own term order
        ta = [PARENT.get(t, t) for t in REG.findall(a[2])]; tb = [PARENT.get(t, t) for t in REG.findall(b[2])]
        if len(ta) != len(tb): continue
        for p in zip(ta, tb): cnt[p] += 1
        seq.append((a[0], list(zip(ta, tb))))
    oot = ' operand-order rows at ' + ' '.join('+%#x' % o for o in oo[:5]) + (' (+%d more)' % (len(oo) - 5) if len(oo) > 5 else '') if oo else ''
    if oo and not any(x != y for x, y in cnt): return 'operand-order', ('%d rows:' % len(oo)) + oot[len(' operand-order rows'):]
    if len({y for _, y in cnt}) == len({x for x, _ in cnt}) == len(cnt):       # one bijection over the whole function
        ps = sorted((x, y) for (x, y) in cnt if x != y); seen, out = set(), []
        for x, y in ps:
            if (x, y) in seen: continue
            if (y, x) in ps: seen |= {(x, y), (y, x)}; out.append('%s<>%s' % (x, y))
            else: seen.add((x, y)); out.append('%s>%s' % (x, y))
        return 'swap', ' '.join(out) + ('; ' + oot.strip() if oo else '')
    # one test (2026-12-06): a row departs when one of its pairs contradicts the mapping built from the rows before it (a register already
    # mapped elsewhere, or a retail register already taken by another); the mapping so far is printed, not a separate "dominant" one
    m, rev, first, bad, badp = {}, {}, None, 0, collections.Counter()
    for o, ps in seq:
        cf = [(x, y) for x, y in ps if m.get(x, y) != y or rev.get(y, x) != x]
        if cf:
            bad += 1; badp.update(cf)
            if first is None: first = o
        else:
            for x, y in ps: m[x] = y; rev[y] = x
    mp = ' '.join('%s>%s' % (x, y) for x, y in sorted(m.items()) if x != y) or 'identity'
    return 'local', 'departs at +%#x; %d rows contradict the mapping of the rows before (%s); contradicting pairs %s' % (
        first if first is not None else -1, bad, mp, ' '.join('%s>%s x%d' % (x, y, n) for (x, y), n in badp.most_common(4)) or 'none') + ('; ' + oot.strip() if oo else '')

def classify(comp, ret):
    """the class rules, in order; comp/ret are the funcdiff --json rows -> dict of the table columns"""
    if len(comp) > 1 and ret and comp[-2][1:3] == ['(bad)', 'db 0xc2'] and comp[-1][1] == '(bad)' and ret[-1][1] == 'ret' and ret[-1][2]:
        comp, ret = comp[:-2], ret[:-1]        # funcdiff's padding strip eats the 00 high byte of `ret N` on the compiled side (0x5a0f18): both ends dropped
    n = [[[r[4 + k] for r in rows] for k in range(3)] for rows in (comp, ret)]
    P, D, O = [], [], []
    for k in range(3):
        p, d, o = ratio_d(n[0][k], n[1][k]); P.append(p); D.append(d); O.append(o)
    lvl = 2 if D[2] else 1 if D[1] else 0
    res = dict(strict_pct='%.1f' % P[0], s_pct='%.1f' % P[1], S_pct='%.1f' % P[2], d0=D[0], d1=D[1], d2=D[2], hunks=len(O[lvl]),
               sub='', detail='', first='')
    if O[lvl]:
        _, i1, _, j1, _ = O[lvl][0]
        ct = '%s %s' % tuple(comp[i1][1:3]) if i1 < len(comp) else '-'; rt = '%s %s' % tuple(ret[j1][1:3]) if j1 < len(ret) else '-'
        res['first'] = '%s | %s | %s' % ('%#x' % ret[j1][0] if j1 < len(ret) else 'after %#x' % ret[-1][0] if ret else 'none', ct, rt)   # a compiled-only tail row: after the last retail row
    if D[0] == 0: res['class'] = 'exact'                                   # exact: nothing differs at the strict level
    elif D[1] == 0:                                                        # slot: equal once slots and the frame size are ignored
        fr = any(a[4] != b[4] and 'FRAME' in a[5] for a, b in zip(comp, ret))
        res.update({'class': 'slot', 'sub': 'frame' if fr else 'order'})
    elif D[2] == 0:                                                        # register: equal once registers are ignored (rows pair 1:1)
        res['class'] = 'register'; res['sub'], res['detail'] = reg_map(comp, ret, D[1])   # sub: swap | local | operand-order
    elif sorted(n[0][2]) == sorted(n[1][2]):                               # order: same rows, other order
        res.update({'class': 'order', 'sub': 'block' if any(max(i2 - i1, j2 - j1) >= 3 for _, i1, i2, j1, j2 in O[2]) else 'local'})
    else:
        hs = [(n[0][2][i1:i2], n[1][2][j1:j2]) for _, i1, i2, j1, j2 in O[2]]
        fl = [([x for x in a if not COPY.match(x)], [x for x in b if not COPY.match(x)]) for a, b in hs]
        if all(a == b for a, b in fl): res['class'] = 'copies'             # copies: removing the copy rows leaves nothing to differ
        else:
            cs = [is_const(a, b) for a, b in hs]
            if all(cs):                                                    # const: every hunk is a one-to-one replace, only numbers differ
                res['class'] = 'const'; res['detail'] = ' '.join([p for x in cs for p in x][:5])
            else:
                cs = [is_const(a, b) if a != b else [] for a, b in fl]
                res['class'] = 'structure'
                if all(x is not None for x in cs): res['sub'] = 'copies+const'; res['detail'] = ' '.join([p for x in cs for p in x][:5])
                else:
                    ins = sum(j2 - j1 for t, i1, i2, j1, j2 in O[2] if t == 'insert'); dl = sum(i2 - i1 for t, i1, i2, j1, j2 in O[2] if t == 'delete')
                    rp = sum(max(i2 - i1, j2 - j1) for t, i1, i2, j1, j2 in O[2] if t == 'replace')
                    res['detail'] = 'only compiled %d / only retail %d / replaced %d' % (dl, ins, rp)
    return res

SYMS = {}
def publics(obj):
    """-> [(mangled name, size)] of the _TEXT publics of an object"""
    if obj in SYMS: return SYMS[obj]
    pubs, segs, fix, names = c.parse_omf(obj); out = []
    for si, sn in names.items():
        if sn != '_TEXT': continue
        lst = sorted((o, nm) for nm, (s, o) in pubs.items() if s == si)
        out += [(nm, (lst[k + 1][0] if k + 1 < len(lst) else len(segs[si])) - o) for k, (o, nm) in enumerate(lst)]
    SYMS[obj] = out; return out

def name_candidates(name, obj):
    m = re.search(r'sub_[0-9a-f]{5,6}', name or '')
    if m: return [s for s, _ in publics(obj) if m.group() in s]
    nm = re.sub(r'\(.*', '', (name or '').split(' ')[-1] if ' ' in (name or '').strip().split('(')[0] else (name or '')).strip()
    parts = [p for p in nm.split('::') if p]
    if not parts or any(not re.match(r'^~?\w+$', p) for p in parts): return []
    if len(parts) == 1: pats = ['@%s$q' % parts[0]]
    else:
        cl, me = parts[-2], parts[-1]
        pats = ['@%s@$bdtr$' % cl] if me == '~' + cl else ['@%s@$bctr$' % cl] if me == cl else ['@%s@%s$q' % (cl, me)]
    return [s for s, _ in publics(obj) if any(p in s for p in pats) and (len(parts) > 1 or s.startswith(pats[0]))]

def fdiff(obj, sym, addr, size):
    p = subprocess.run([PY, '-I', ROOT + '/scripts/funcdiff.py', obj, sym, addr] + ([str(size)] if size else []) + ['--json'],
                       capture_output=True, text=True, errors='replace', timeout=300)
    try: return json.loads(p.stdout)
    except Exception: return None

def get_obj(src, no_compile, why):
    key = hashlib.md5(open(src, 'rb').read()).hexdigest()[:16]             # 2026-12-06: the content of the source (was path + mtime)
    out = '%s/%s' % (CACHE, key); obj = '%s/%s.obj' % (out, os.path.basename(src)[:-4])
    if os.path.exists(obj): return obj
    if no_compile: why['no-cached-object'] += 1; return None
    for t in (1, 2):
        try:
            if c.compile_at(src, out, c.SETS['base'] if hasattr(c, 'SETS') else c.BASE): return obj
            why['compile-error'] += 1; return None
        except subprocess.TimeoutExpired: pass
    why['compile-timeout'] += 1; return None

def relinked():
    """[(lo, hi, stem)]: the _TEXT ranges of the files of the last full relink (work/m4/prep.log); [] when there is no log"""
    try:
        import swap_preflight as pf
        return sorted((g[0], g[1], s) for s, g in pf.prep_ranges(ROOT + '/work/m4/prep.log').items() if g and g[0] and g[1])
    except Exception: return []

def do_row(r, obj, why, st):
    """one table row (dict) for the function of row r in object obj, or None (counted in why)"""
    size = int(r['size']) if r.get('size') else (c.retail_sizes() or {}).get(int(r['addr'], 16), 0)
    cands = [r['symbol']] if r.get('symbol') else name_candidates(r.get('name', ''), obj)
    by = 'name'
    best = None
    if len(cands) != 1:                                                     # 2026-12-06: scripts/symfind.py first (the source's `// 0xADDR` comment, the tables' names, bytes;
        try:                                                                # gate 383 of 408 right, 0 wrong); a guess of it is not taken, the best-of-six below stays for those
            import symfind
            sf, how, _c = symfind.find(obj, int(r['addr'], 16), r.get('name') or None, size or None, r.get('file'), placement=False)
        except Exception as e: sf, how = None, ''; st['symfind-error %s' % type(e).__name__] += 1
        if sf and not how.startswith('guess'): cands = [sf]; by = 'symfind'
    if len(cands) != 1:
        by = 'best'
        pool = [(s, z) for s, z in publics(obj) if (not cands or s in cands) and size and abs(z - size) <= 0.4 * size]
        pool.sort(key=lambda x: abs(x[1] - size)); st['untried'] += max(0, len(pool) - 6)
        for s, z in pool[:6]:
            d = fdiff(obj, s, r['addr'], size)
            if d:
                q = difflib.SequenceMatcher(None, [x[4] for x in d['compiled']], [x[4] for x in d['retail']], autojunk=False).ratio()
                if best is None or q > best[0]: best = (q, s, d)
        if not best: why['no-symbol'] += 1; return None
        sym, d = best[1], best[2]
    else:
        if by != 'symfind': by = 'name'
        sym = cands[0]; d = fdiff(obj, sym, r['addr'], size)
        if not d: why['funcdiff-error'] += 1; return None
    row = classify(d['compiled'], d['retail'])
    row.update(addr=r['addr'], size=size or d['retail_size'], name=r.get('name', ''), file=os.path.relpath(r['file'], ROOT) if os.path.isabs(r['file']) else r['file'],
               symbol=sym, sym_by=by, size_delta=d['compiled_size'] - d['retail_size'])
    return row

LOOSE = re.compile(r'structure|copies|spill|extra|one instruction|differs by', re.I)
def check_row(r, row):
    """the lost-draft test for one functional.csv row: the function of the row must still be in its file, of about the retail size (10%), and
    classed exact, slot, register or order (structure with d2 <= 4 when the reason names it) -> '' or the reason it fails"""
    size = int(row['size'])
    if row['class'] != 'slot' and abs(row['size_delta']) > max(4, 0.1 * size): return 'size %+d B against retail %d (symbol %s, found by %s)' % (row['size_delta'], size, row['symbol'], row['sym_by'])
    if row['class'] in ('exact', 'slot', 'register', 'order'): return ''
    if row['class'] == 'structure' and row['d2'] <= 4 and LOOSE.search(r.get('reason', '')): return ''
    return 'class %s d0/d1/d2 %s/%s/%s (symbol %s, found by %s)' % (row['class'], row['d0'], row['d1'], row['d2'], row['symbol'], row['sym_by'])

def resolve_draft(f, given):
    """2026-12-06: (path, how). A survey row whose path lacks the recon/ prefix is read with it ('recon-prefix'); a draft kept as a text file (.txt, .draft.txt)
    is copied as .cpp into $SS_WORK/txtdrafts/<lib>/code/ with the other files of recon/<lib>/code linked beside it, so quoted includes and the `code\\<name>.cpp`
    compile path work ('txt-copy'); the table row keeps the original path. Anything else is returned unchanged (and left out as before)."""
    how = ''
    if not os.path.isfile(f) and not os.path.isabs(given) and os.path.isfile(os.path.join(ROOT, 'recon', given)): f = os.path.join(ROOT, 'recon', given); how = 'recon-prefix'
    if f.endswith('.txt') and os.path.isfile(f):
        rel = os.path.relpath(f, ROOT + '/recon').split(os.sep); lib = rel[0]
        d = '%s/txtdrafts/%s/code' % (WORK, lib); os.makedirs(d, exist_ok=True)
        src = ROOT + '/recon/%s/code' % lib
        if os.path.isdir(src):
            for n in os.listdir(src):
                if not os.path.lexists(d + '/' + n): os.symlink(src + '/' + n, d + '/' + n)
        dst = d + '/' + os.path.basename(f)[:-4].replace('.', '_') + '.cpp'
        t = open(f, errors='replace').read()
        if not os.path.exists(dst) or open(dst, errors='replace').read() != t: open(dst, 'w').write(t)
        f, how = dst, 'txt-copy'
    return f, how

def load(mode, arg):
    if mode == 'functional': return list(csv.DictReader(open(arg or ROOT + '/tables/functional.csv')))
    if mode == 'list': return list(csv.DictReader(open(arg)))
    return [r for f in OPEN for r in csv.DictReader(open(f)) if r['state'] == 'draft_diff']

def main():
    a = sys.argv[1:]; no_compile = '--no-compile' in a; a = [x for x in a if x != '--no-compile']
    check = '--check' in a; a = [x for x in a if x != '--check']
    outp = None
    if '--out' in a:
        k = a.index('--out'); outp = os.path.abspath(a[k + 1]) if k + 1 < len(a) else sys.exit(__doc__); a = a[:k] + a[k + 2:]
    if check:                                    # --functional --check [--list CSV]: the lost-draft check over functional.csv (or CSV)
        if '--functional' in a: a.remove('--functional')
        if a and (a[0] != '--list' or len(a) < 2): sys.exit(__doc__)
        a = ['--functional'] + a[1:]
    if a and a[0] not in ('--functional', '--list', '--one'): sys.exit(__doc__)
    mode = a[0][2:] if a else 'draft'
    if mode == 'one' and len(a) < 4 or mode == 'list' and len(a) < 2: sys.exit(__doc__)
    why, st = collections.Counter(), collections.Counter()
    names = {}
    if os.path.exists(ROOT + '/tables/function_names_master.csv'):
        names = {r['addr']: r['best_name'] for r in csv.DictReader(open(ROOT + '/tables/function_names_master.csv'))}
    if os.path.exists(ROOT + '/tables/function_names_recon.csv'):          # the recon name is the fallback (the master lacks many drafts)
        for r in csv.DictReader(open(ROOT + '/tables/function_names_recon.csv')): names.setdefault(r['addr'], r['name'])
    rows = [dict(addr=a[3], file=os.path.abspath(a[1]), name='', symbol=a[2])] if mode == 'one' else load(mode, a[1] if mode == 'list' or (mode == 'functional' and len(a) > 1) else None)
    todo, seen, fails = [], set(), []; RL = relinked() if mode == 'draft' else []
    if mode == 'draft' and not RL: print('note: no work/m4/prep.log: rows whose function is in the relink since the survey are not dropped')
    for r in rows:
        if not r.get('name'): r['name'] = names.get(r['addr'], '')
        f = r['file'] if os.path.isabs(r['file']) else os.path.join(ROOT, r['file'])
        r['orig'] = ''
        if mode == 'draft':                      # 2026-12-06 (192nd): rows the surveys left out: a path without the recon/ prefix, a draft kept as a .txt
            f, via = resolve_draft(f, r['file'])
            if via: st[via] += 1; r['orig'] = r['file'] if via == 'txt-copy' else ''
        if not f.endswith('.cpp') or not os.path.isfile(f):
            why['not-an-existing-cpp'] += 1; fails.append((r, 'file missing or not a .cpp')); continue
        if (r['addr'], f) in seen: why['duplicate'] += 1; continue
        if mode == 'draft':                      # 2026-12-06: the surveys are older than the relink: a function that went in since has left its draft, and the
            ad = int(r['addr'], 16)              # best-of-six then classed an unrelated function of similar size (7 rows of the 380)
            own = next((s_ for lo, hi, s_ in RL if lo <= ad < hi), None)
            if own and own != os.path.basename(f)[:-4]: why['in-the-relink-since-the-survey'] += 1; continue
        seen.add((r['addr'], f)); r['file'] = f; todo.append(r)
    out, objs = [], {}
    for r in todo:
        if r['file'] not in objs: objs[r['file']] = get_obj(r['file'], no_compile, why)
        obj = objs[r['file']]
        if not obj: fails.append((r, 'does not compile (or no cached object)')); continue
        w0 = dict(why); row = do_row(r, obj, why, st)
        if row and r.get('orig'): row['file'] = r['orig']
        if row:
            out.append(row)
            if check: bad = check_row(r, row); bad and fails.append((r, bad))
        else: fails.append((r, 'no symbol for the function (%s)' % ', '.join(k for k in why if why[k] != w0.get(k, 0))))
    out.sort(key=lambda x: (CLASSES.index(x['class']), min(x['d0'], x['d1'], x['d2']), x['d2'], x['d1'], x['d0']))   # 2026-12-06 (verifier): the nearest level first
    if check:
        # verifier 2026-12-06: the check had no way to accept a row, so it failed on the real table for ever. A row whose own reason says why
        # its function is not compiled in the file as it stands (`#if 0`) or carries `check-accepted:` is printed and not counted as failed.
        acc = [(r, w) for r, w in fails if re.search(r'#if 0|check-accepted:', r.get('reason', ''))]
        fails = [x for x in fails if x not in acc]
        for r, why_ in acc: print('ACCEPTED by the row\'s own text %s %s: %s' % (r['addr'], os.path.relpath(r['file'], ROOT), why_))
        for r, why_ in fails: print('FAIL %s %s: %s' % (r['addr'], os.path.relpath(r['file'], ROOT), why_))
        print('functional check: %d rows, %d failed, %d accepted by their own text' % (len(rows), len(fails), len(acc)))
        print('left out: %d input rows (%s); best-by-size candidates not tried: %d' % (
            sum(why.values()), ', '.join('%s %d' % kv for kv in sorted(why.items())) or 'none', st['untried']))
        if outp:
            os.makedirs(os.path.dirname(outp), exist_ok=True); w = csv.DictWriter(open(outp, 'w', newline=''), COLS); w.writeheader(); w.writerows(out)
        sys.exit(1 if fails else 0)
    if mode == 'one':
        for x in out: print('\n'.join('%-10s %s' % (k, x[k]) for k in COLS))
    else:
        dest = outp or (ROOT + '/tables/draft_classes.csv' if mode == 'draft' else (CACHE + '/%s_classes.csv' % (mode if mode == 'functional' else os.path.basename(a[1])[:-4])))
        os.makedirs(os.path.dirname(dest), exist_ok=True)
        w = csv.DictWriter(open(dest, 'w', newline=''), COLS); w.writeheader(); w.writerows(out)
        print('wrote %s (%d rows)' % (os.path.relpath(dest, ROOT), len(out)))
        for k in CLASSES:
            g = [x for x in out if x['class'] == k]
            if g: print('%-9s %3d rows %6d B  median d%d %.1f' % (k, len(g), sum(int(x['size']) for x in g), 1 if k == 'register' else 2 if k not in ('exact', 'slot') else 0,
                        statistics.median(x['d1' if k == 'register' else 'd2' if k not in ('exact', 'slot') else 'd0'] for x in g)))
        if mode == 'functional':
            for x in out:
                if x['class'] not in ('register', 'slot'): print('  NOT-REG/SLOT %s %s %s d0=%s d1=%s d2=%s' % (x['addr'], x['class'], x['sub'], x['d0'], x['d1'], x['d2']))
            for k, g in collections.Counter(x['sub'] for x in out if x['class'] == 'register').items(): print('  register sub %s: %d' % (k, g))
    print('left out: %d input rows (%s); best-by-size candidates not tried: %d%s' % (
        sum(why.values()), ', '.join('%s %d' % kv for kv in sorted(why.items())) or 'none', st['untried'],
        '; taken in by resolve_draft: recon-prefix %d, txt-copy %d' % (st['recon-prefix'], st['txt-copy']) if st['recon-prefix'] or st['txt-copy'] else ''))
if __name__ == '__main__': main()   # verifier 2026-12-06: an import ran a full pass and rewrote tables/draft_classes.csv
