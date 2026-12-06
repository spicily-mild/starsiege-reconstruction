"""Which public symbol of a compiled object is the function a table row means (retail address + name): one answer for all tools.

usage: python3 -I scripts/symfind.py OBJ 0xADDR [NAME] [--size N] [--src FILE.cpp] [--text 0xADDR] [--no-placement]
       prints  symbol <TAB> how <TAB> candidates      (symbol is "-" when none; exit code 0 found, 1 none)
import: from symfind import find;  find(obj, addr, name=None, size=None, src=None, text=None, placement=True)
          -> (mangled symbol or None, how, candidates)   (sys.path must hold scripts/)
Ways, in this order; the first that leaves exactly ONE symbol wins (how says which). A tie never returns a symbol: it goes on to the
next way, and if nothing is unique the answer is None with how = "none: ..." and the tied candidates.
  1 placement   the source has an active tools/swaps.txt line (or text= is given): the public at addr - text address in _TEXT
  2 src-comment recon files (not believed when the tables name the address and no name ends like the symbol: a stale note) carry "// 0xADDR ..." above a function: the name in the signature below it, matched to the demangled publics
  3 name        the names the tables hold for the address (the name given, function_names_recon / _retail / _master.csv), against the
                demangled publics: with the argument list (how "name"), without it (same, "name-noargs"), the last component alone
                ("name-last", only when it is unique)
  4 bytes       the public whose bytes equal retail at addr (fixups masked, rel32 of E8/E9 ignored: calibrate.compare)
  5 guess       size within 10 percent, highest byte similarity (how "guess", the runner-up in candidates; a tie is None)
Written 2026-12-06 (191st), because funcdiff_reloc_gate (29 + 4 rows "no symbol"), draft_classes (3 "no-symbol", six candidates by size),
target_sweep (2 twin rows) and quirk_triggers (constructor form) each guessed their own.
Leaves out: way 2 reads only a name in a signature within 6 lines under the comment (no macros, no templates of the function itself);
a function whose symbol is not a _TEXT public (communal, inline) cannot be found; way 4 needs retail bytes under data/builds.
Verifier's fixes (lead, 2026-12-06): the calling-convention word is cut from the demangled text (way `name` never matched before: 22 of 22
overloads asked by their full name now resolve by `name`); a public that does not demangle stays a candidate when its mangled text holds the
wanted name (a tie, not a wrong answer); way 5 gives a symbol only at 90 percent or more and 10 points ahead of the runner-up, else
`none: guess below the floor` with the candidates. The gate after them: right 383, wrong 0, none 25 of 408.
Gate (2026-12-06, see the report recon/notes/reports/toolfix_symfind_2026-12-06.md): python3 -I scripts/probes/symfind_gate.py
"""
import csv, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c
from borland_demangle import demangle

_C = {}

def _tables():
    """addr (int) -> list of names the tables hold; addr -> size (retail table)"""
    if 'names' in _C: return _C['names']
    nm, sz = {}, {}
    def add(a, n):
        if n and n not in nm.setdefault(a, []): nm[a].append(n)
    for fn, cols in (('function_names_recon.csv', ('name',)), ('function_names_retail.csv', ('best_name',)),
                     ('function_names_master.csv', ('best_name', 'list_name'))):
        p = ROOT + '/tables/' + fn
        if not os.path.exists(p): continue
        for r in csv.DictReader(open(p)):
            try: a = int(r['addr'], 16)
            except (ValueError, KeyError): continue
            for k in cols: add(a, (r.get(k) or '').strip())
            if r.get('size'):
                try: sz[a] = int(r['size'])
                except ValueError: pass
    _C['names'] = nm; _C['sizes'] = sz
    return nm

def _swap_text(src):
    """text address (int) of the active tools/swaps.txt line of src, or None"""
    if not src: return None
    s = os.path.abspath(src); rel = os.path.relpath(s, ROOT).replace(os.sep, '/')
    for ln in open(ROOT + '/tools/swaps.txt'):
        p = ln.split('#')[0].split()
        if len(p) >= 2 and p[0] == rel:
            try: return int(p[1], 16)
            except ValueError: return None
    return None

def _publics(obj):
    """[(symbol, offset, end)] of the _TEXT publics, sorted by offset, plus (segment bytes, fixup offsets)"""
    pb, sg, fx, names = c.parse_omf(obj)
    ti = [i for i, n in names.items() if n == '_TEXT']
    if not ti: return [], b'', set()
    t = ti[0]; seg = bytes(sg.get(t, b''))
    ps = sorted(((o, n) for n, (si, o) in pb.items() if si == t), key=lambda x: (x[0], x[1]))
    out = []
    for i, (o, n) in enumerate(ps):
        e = len(seg)
        for o2, _ in ps[i + 1:]:
            if o2 > o: e = o2; break
        out.append((n, o, e))
    return out, seg, fx.get(t, set())

# ---- name forms
def _strip_args(d):
    """demangled or table name without its argument list and trailing const/convention words"""
    d = d.strip()
    while True:
        m = re.search(r'\s+(const|volatile|__fastcall|__stdcall|__pascal|__cdecl)$', d)
        if not m: break
        d = d[:m.start()]
    if d.endswith(')'):
        depth = 0
        for i in range(len(d) - 1, -1, -1):
            if d[i] == ')': depth += 1
            elif d[i] == '(':
                depth -= 1
                if depth == 0: d = d[:i]; break
    return d.strip()

def _key(s):
    s = re.sub(r'\s+', '', s)
    return s[1:] if s.startswith('_') and '::' not in s else s

def _last(s):
    k = _key(s); d = 0; i = len(k)
    while i > 0:                       # last '::' outside template brackets
        i -= 1
        if k[i] == '>': d += 1
        elif k[i] == '<': d -= 1
        elif d == 0 and k[i] == ':' and i > 0 and k[i - 1] == ':': return k[i + 1:]
    return k

def _sig_name(lines, i):
    """function name of the signature that starts below comment line i (within 6 lines), or None"""
    txt = ''
    for j in range(i + 1, min(i + 7, len(lines))):
        l = lines[j].strip()
        if not l or l.startswith('//'):
            if txt: break
            continue
        txt += ' ' + l
        if '(' in l: break
    m = re.search(r'((?:[A-Za-z_~][\w<>,:~ *&]*?::)*(?:~?[A-Za-z_]\w*(?:<[^()]*>)?|operator\s*(?:\(\)|[^\s(]+)))\s*\(', txt)
    if not m: return None
    n = m.group(1).strip()
    n = re.sub(r'^(?:(?:static|virtual|inline|extern|const|unsigned|signed|struct|class)\s+)+', '', n)
    return n.split()[-1] if ' ' in n and 'operator' not in n else n

def _comment_names(src, addr):
    out = []
    if not src or not os.path.exists(src): return out
    lines = open(src, errors='replace').read().split('\n')
    pat = re.compile(r'^\s*//\s*0x0*%x\b' % addr, re.I)
    for i, l in enumerate(lines):
        if pat.match(l):
            n = _sig_name(lines, i)
            if n and n not in out: out.append(n)
    return out

def _uniq(sy):
    sy = sorted(set(sy)); return sy[0] if len(sy) == 1 else None

def find(obj, addr, name=None, size=None, src=None, text=None, placement=True):
    if isinstance(addr, str): addr = int(addr, 16)
    pubs, seg, fix = _publics(obj)
    if not pubs: return None, 'none: no _TEXT publics', []
    by = {n: (o, e) for n, o, e in pubs}
    allc = [n for n, _, _ in pubs]
    tie = []
    # 1 placement
    if placement:
        t = text if text is not None else _swap_text(src)
        if t is not None:
            hit = [n for n, o, e in pubs if o == addr - t]
            if len(hit) == 1: return hit[0], 'placement', hit
            if len(hit) > 1: tie = hit
    dem = {n: re.sub(r'\s+__(fastcall|cdecl|stdcall|pascal)\b', '', demangle(n)) for n in allc}   # verifier 2026-12-06: way `name` never matched with the word kept
    und = [n for n in allc if dem[n] == n or dem[n].startswith('@')]                              # publics borland_demangle could not decode
    def also(r, lasts):   # verifier 2026-12-06: an undecoded public whose mangled text holds the wanted last name is a candidate too (else a same-named sibling looks unique)
        return r + [n for n in und if n not in r and any(('@%s$' % x) in n for x in lasts if x)]
    # 2 source comments
    cn = _comment_names(src, addr)
    if cn:
        def m2(cands):
            res = set()
            for q in cands:
                k = _key(q)
                full = [n for n in allc if _key(_strip_args(dem[n])) == k]
                if not full and '::' not in k: full = [n for n in allc if _last(_strip_args(dem[n])) == k]
                res.update(full)
            return sorted(res)
        r = also(m2([_strip_args(q) for q in cn]), {_last(_strip_args(q)) for q in cn})
        if len(r) == 1:
            # a stale note ("// 0xADDR name: exact since ...", the function moved to another file) sits above some other function:
            # when the tables name the address and no known name ends like the symbol, the comment is not believed (rows: Tank::loadSoundAnimEvents)
            L = {_last(_strip_args(n)) for n in ([name] if name else []) + _tables().get(addr, []) if n and not re.search(r'sub_[0-9a-f]{5,6}', n)}
            if not L or _last(_strip_args(dem[r[0]])) in L: return r[0], 'src-comment', r
            tie = tie or r
        if len(r) > 1: tie = tie or r
    # 3 names
    names = ([name] if name else []) + [n for n in _tables().get(addr, []) if n != name]
    if names:
        for how, f in (('name', lambda n: _key(n)), ('name-noargs', lambda n: _key(_strip_args(n)))):
            nk = {f(n) for n in names}
            r = also([n for n in allc if (_key(dem[n]) if how == 'name' else _key(_strip_args(dem[n]))) in nk], {_last(_strip_args(n)) for n in names})
            if len(r) == 1: return r[0], how, r
            if len(r) > 1: tie = tie or r
        lk = {_last(_strip_args(n)) for n in names}
        _tables(); zz = size or _C['sizes'].get(addr)
        r = [n for n in allc if _last(_strip_args(dem[n])) in lk and (not zz or abs(by[n][1] - by[n][0] - zz) <= 0.1 * zz)]  # size check: a constructor row on a destructor's address (netCSDelegate_p1 0x66c13c) is not followed
        r = also(r, lk)
        if len(r) == 1: return r[0], 'name-last', r
        if len(r) > 1: tie = tie or r
    # 4 bytes, 5 guess
    _tables(); sz = size or _C['sizes'].get(addr) or (c.retail_sizes() or {}).get(addr)
    exe = c.load_exe() if 'exe' not in _C else _C['exe']; _C['exe'] = exe
    sc = []
    for n, o, e in pubs:
        L = sz or (e - o)
        ret = c.retail_bytes(exe, addr, L)
        cb = seg[o:e]; mask = {k - o for k in fix if o <= k < e}
        if not ret or not cb: continue
        pct, ex, exc = c.compare(cb, mask, ret)
        sc.append((pct, ex or exc, n, e - o))
    eq = [s[2] for s in sc if s[1]]
    if len(eq) == 1: return eq[0], 'bytes', eq
    if len(eq) > 1: return None, 'none: tie (bytes)', eq
    if sz:
        # similarity = difflib ratio of the byte strings (an insertion does not shift everything: calibrate.compare is positional and
        # gave setDataField 14.9 against readObject 81.3 for 0x550f8c)
        import difflib
        ret = c.strip_pad(c.retail_bytes(exe, addr, sz))
        pool = sorted(((round(100.0 * difflib.SequenceMatcher(None, c.strip_pad(seg[o:e]), ret, autojunk=False).ratio(), 1), n)
                       for n, o, e in pubs if abs(e - o - sz) <= 0.1 * sz), reverse=True)
        if pool:
            if len(pool) > 1 and pool[0][0] == pool[1][0]: return None, 'none: tie (guess)', [p[1] for p in pool[:3]]
            # verifier 2026-12-06: without a floor the guess named an unrelated function of similar size (7 of 7 seeded cases). A symbol only
            # at 90 percent or more and 10 points ahead of the runner-up; below that the caller gets the candidates and no symbol.
            if pool[0][0] >= 90.0 and (len(pool) == 1 or pool[0][0] - pool[1][0] >= 10.0): return pool[0][1], 'guess', [p[1] for p in pool[:2]]
            return None, 'none: guess below the floor (best %s %.1f%%)' % (pool[0][1], pool[0][0]), [p[1] for p in pool[:3]]
    if tie: return None, 'none: tie', tie
    return None, 'none: nothing matched', []

def main(av):
    kw = {}; pos = []; i = 0
    while i < len(av):
        a = av[i]
        if a in ('--size', '--src', '--text'): kw[a[2:]] = av[i + 1]; i += 2
        elif a == '--no-placement': kw['placement'] = False; i += 1
        else: pos.append(a); i += 1
    if len(pos) < 2: print(__doc__.split('\n')[2]); return 2
    if 'size' in kw: kw['size'] = int(kw['size'], 0)
    if 'text' in kw: kw['text'] = int(kw['text'], 16)
    s, how, cand = find(pos[0], pos[1], pos[2] if len(pos) > 2 else None, **kw)
    print('%s\t%s\t%s' % (s or '-', how, ' '.join(cand[:6])))
    return 0 if s else 1

if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
