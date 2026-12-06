"""Finds functions that recon/ declares more than once with different return types (Borland's mangling leaves the return type out).

usage: python3 -I scripts/probes/rettype_scan.py [--root DIR] [--csv FILE] [--top N]
  --root DIR  scan DIR (all .h/.cpp below it) instead of recon/   --csv FILE  table (default tables/rettype_conflicts.csv)   --top N  rows printed (default 40)
Why: "@K@get$qqrv" carries class, name, calling convention and parameter types, not the return type. `bool K::get()` in one file and
`int K::get()` in another compile, link and call the same symbol, but a caller gets `test al,al` against `test eax,eax`
(measured 2026-12-06, work/t190/rettype_scan/x: identical symbols, differing caller code). A register or width difference in a
draft can therefore be a wrong signature and not compiler behaviour (BORLAND_QUIRKS C46, C50, C139 were met one by one).
How: every declaration or definition in recon/*.h, *.cpp (not recon/notes, recon/twins/jobs) is found by comment stripping and brace
depth (no C++ parser), keyed by (qualified name, calling convention, normalised parameter types, const). Typedefs of global/namespace
scope are resolved (`typedef int Int32;`, `typedef Real Stand_in;` also in qualifiers); two return types that differ only by a typedef
that is class-scoped or defined twice differently are flagged "unresolved-typedef?". __fastcall is the project default (-pr, $qqr) and
is dropped from the key; __cdecl/__stdcall/__pascal stay in it. Leading ALL-CAPS macro words before the type (EXPORT) are stripped.
kind = prim (primitives, void, by value) | ptr-vs-int | ptr-only (same width), sorted in that order inside a class.
Output: the CSV (name, params, return_types, n_decls, used_by_exact, places, class, kind, flags) and stdout ranked by class:
  A1 a swapped .cpp (active line of tools/swaps.txt) itself declares/defines type T, another file declares a different type
  A2 the same through a header the swapped .cpp includes (transitive #include "x", by file name)  R both types are on the relink side
  B  drafts and headers only.  used_by_exact = the type declared by the swapped files when exactly one type exists (own file first).
Leaves out (counted on the last line): constructors/destructors, no-return-type statements (macros), templates, odd operators
(operator() and conversions), extern "C", static free functions and anonymous namespaces (internal linkage), declarations inside
function bodies, pointer-to-function returns, unparseable statements. Does not see macro-declared functions or #define'd types.
Flags (rows are kept): `same-last-name?` (one nested type written with and without its qualifier), `enum-vs-int (same code)`,
`unresolved-typedef?`, and since 2026-12-06 (191st) `class-body-in-N-files?`: the function's class has a body in N files and at least two
of them declare the function, so the two declarations may belong to two classes of one name (a twin or draft that declares the class
again for itself): compare the two class bodies before changing a signature. It is a note: it does not move a row in the order. The
last-but-one line counts each flag and the rows without one (2026-12-06: class-body 29, enum-vs-int 12, same-last-name? 6, none 18 of 57;
the 57 rows and their order are the ones of before the flag; fixture: 6 of 6, 0 of 2).
Gate (2026-12-06, round 1 of 2, passed; the second round was not needed):
  Truth 1, fixture work/t190/rettype_scan/fixture (8 seeded forms, 6 real conflicts, 2 non-conflicts): 6 of 6 found, 0 of 2 non-conflicts reported.
    python3 -I scripts/probes/rettype_scan.py --root work/t190/rettype_scan/fixture --csv /tmp/fix.csv
  Truth 2, the real tree: the first 20 rows read by hand against the source lines: 20 of 20 are one function declared with two return
    types (needs the fixture's parser fixes made before this count: definitions `{`, nested-type qualification, base-class lookup).
    python3 -I scripts/probes/rettype_scan.py   (57 conflicts of 11590 keys from 25731 declarations, 2206 files, 5 s)
"""
import sys, os, re, csv, bisect, collections
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

KW_NOTFUNC = set('if while for switch return sizeof int char short long unsigned signed float double void bool typeof __declspec catch new delete'.split())
INTW = {'unsigned', 'signed', 'short', 'long', 'int', 'char'}
SPEC = set('virtual static inline extern friend explicit __inline _inline register __export _export __import _import __far __near __huge'.split())
CONV = {'__cdecl': '__cdecl', '_cdecl': '__cdecl', 'cdecl': '__cdecl', '__stdcall': '__stdcall', '_stdcall': '__stdcall', 'WINAPI': '__stdcall',
        'CALLBACK': '__stdcall', 'APIENTRY': '__stdcall', '__pascal': '__pascal', '_pascal': '__pascal', 'PASCAL': '__pascal',
        '__fastcall': '', '_fastcall': ''}
BUILTIN_TD = {'BOOL': 'int', 'BYTE': 'unsigned char', 'WORD': 'unsigned short', 'DWORD': 'unsigned long', 'UINT': 'unsigned', 'ULONG': 'unsigned long',
              'LONG': 'long', 'INT': 'int', 'LPVOID': 'void*', 'LPSTR': 'char*', 'LPCSTR': 'const char*', 'HANDLE': 'void*', 'size_t': 'unsigned'}
TOKRE = r'(?:::)?[A-Za-z_]\w*(?:\s*::\s*[A-Za-z_]\w*)*|\.\.\.|[*&]|\S'

def blank(s):  # comments, strings, chars, preprocessor lines, #if 0 blocks -> spaces (newlines kept, so offsets and line numbers stay)
    s = re.sub(r'extern\s*"C"', 'extern __EXTC__', s)
    sp = lambda m: re.sub(r'[^\n]', ' ', m.group(0))
    s = re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])+\'', sp, s, flags=re.S)
    out, depth0, stack = [], 0, []   # stack of 'zero' flags per open #if
    for line in re.split(r'(?<=\n)', s):
        t = line.lstrip()
        if t.startswith('#'):
            d = t[1:].lstrip()
            if re.match(r'if\b', d): stack.append(bool(re.match(r'if\s+0\s*$', d.strip())))
            elif re.match(r'el(se|if)\b', d) and stack: stack[-1] = False
            elif d.startswith('endif') and stack: stack.pop()
            out.append(re.sub(r'[^\n]', ' ', line))
        else: out.append(re.sub(r'[^\n]', ' ', line) if any(stack) else line)
    s = ''.join(out)
    return s

def tokens(s): return re.findall(TOKRE, s)

class Scan:
    def __init__(s):
        s.decls = []; s.td = {}; s.td_bad = set(); s.types = set(); s.enums = set(); s.bases = {}; s.left = collections.Counter(); s.files = 0; s.cdefs = {}; s.cur = ''

    # ---- type normalisation
    def subst(s, toks):
        for _ in range(8):
            new, ch = [], False
            for t in toks:
                if t in s.td and t not in s.td_bad: new += tokens(s.td[t]); ch = True
                else: new.append(t)
            toks = new
            if not ch: break
        return toks
    def qual(s, toks, path):   # a name written inside scope PATH: the longest scope prefix under which it is a known class/enum/typedef
        out = []
        for t in toks:
            if re.match(r'[A-Za-z_]', t) and t not in INTW and t not in ('const', 'void', 'float', 'double', 'bool', 'struct', 'class', 'enum', 'union'):
                done = False
                for k in range(len(path), -1, -1):
                    for sc in s.scopeplus('::'.join(path[:k])):
                        c = (sc + '::' if sc else '') + t
                        if c in s.types or c in s.td: t = c; done = True; break
                    if done: break
            out.append(t)
        return out
    def scopeplus(s, sc, depth=0):   # a scope and its base classes (resolved the way the base list was written: from the scope's own enclosing scopes)
        yield sc
        if depth > 6: return
        for b in s.bases.get(sc, []):
            up = sc.split('::')[:-1]
            for k in range(len(up), -1, -1):
                c = '::'.join(up[:k] + [b])
                if c in s.types:
                    yield from s.scopeplus(c, depth + 1); break
    def ntype(s, txt, path=()):
        toks = [re.sub(r'\s+', '', t) if '::' in t else t for t in tokens(txt)]
        toks = s.qual(toks, path)
        toks = [t for t in s.subst(toks) if t not in ('struct', 'class', 'enum', 'union', 'typename', 'volatile', 'register')]
        i = next((k for k, t in enumerate(toks) if t in '*&' and len(t) == 1), len(toks))
        base, tail = toks[:i], toks[i:]
        const = 'const' in base; base = [t for t in base if t != 'const']
        ints = [t for t in base if t in INTW]; oth = [t for t in base if t not in INTW]
        if ints and not oth:
            u, sg, n = 'unsigned' in ints, 'signed' in ints, ints.count('long')
            b = ('unsigned ' if u else 'signed ' if sg and 'char' in ints else '') + ('char' if 'char' in ints else 'short' if 'short' in ints else 'long long' if n > 1 else 'long' if n else 'int')
            if u and 'char' not in ints and 'short' not in ints and not n: b = 'unsigned'
        else: b = ' '.join(oth + ints)
        t = ('const ' if const else '') + b
        for x in tail: t += x if x in '*&' else ' const '
        return re.sub(r'\s+', ' ', t).strip()
    def nparam(s, p, path=()):
        p = p.strip()
        if p in ('', 'void'): return None
        if p == '...': return p
        p = re.sub(r'=.*$', '', p, flags=re.S).strip()
        p = re.sub(r'\(\s*(__\w+\s+)?\*\s*\w*\s*\)', '(*)', p)
        while re.search(r'\[[^\]]*\]\s*$', p): p = re.sub(r'\[[^\]]*\]\s*$', '*', p)
        tk = tokens(p)
        if len(tk) > 1 and re.match(r'[A-Za-z_]\w*$', tk[-1]) and tk[-1] not in INTW and tk[-1] not in ('const', 'volatile', 'void', 'float', 'double', 'bool'):
            rest = [t for t in tk[:-1] if t not in ('const', 'volatile', 'struct', 'class', 'enum', 'union')]
            if rest: tk = tk[:-1]
        return s.ntype(' '.join(tk), path)

    # ---- one statement
    def stmt(s, txt, pos, scopes, path, f, ln):
        txt = re.sub(r'^\s*((public|private|protected)\s*:\s*)+', '', txt)
        if not txt.strip(): return
        pos += len(txt) - len(txt.lstrip()); txt = txt.strip(); defn = txt.endswith('{')
        if defn: txt = txt[:-1].rstrip()
        kind = scopes[-1][0] if scopes else 'global'
        if kind in ('tmpl',): s.left['template (class body)'] += '(' in txt and 1 or 0; return
        if re.match(r'typedef\b', txt):
            m = re.match(r'typedef\s+([^(){}\[\];]+?)\s+([A-Za-z_]\w*)$', txt)
            if m:
                if kind in ('global', 'ns', 'extc'):
                    nm, tg = m.group(2), re.sub(r'\s+', ' ', m.group(1))
                    if nm in s.td and s.td[nm] != tg: s.td_bad.add(nm)
                    s.td[nm] = tg
                else: s.td['::'.join(list(path) + [m.group(2)])] = re.sub(r'\s+', ' ', m.group(1))
            return
        m = re.match(r'(?:friend\s+)?(?:class|struct|union|enum)\s+(\w+)$', txt)
        if m and not txt.startswith('friend'): s.types.add('::'.join(list(path) + [m.group(1)])); return
        if '(' not in txt: return
        if re.match(r'template\b', txt): s.left['template'] += 1; return
        m = re.search(r'(?<![\w:])((?:[A-Za-z_]\w*\s*::\s*)*(?:~\s*)?[A-Za-z_]\w*)\s*\(', txt)
        mo = re.search(r'((?:[A-Za-z_]\w*\s*::\s*)*)operator\s*(\(\s*\)|\[\s*\]|[^\w\s(]+|\w+[^(]*?)\s*\(', txt)
        if mo and mo.group(2).replace(' ', '') == '()' or mo and re.match(r'\w', mo.group(2)) and mo.group(2) not in ('new', 'delete'):
            s.left['odd operator'] += 1; return
        if mo: m = mo; name = re.sub(r'\s+', '', mo.group(1)) + 'operator' + re.sub(r'\s+', '', mo.group(2)); st = mo.start()
        else:
            if not m: s.left['not a function (function-pointer variable, array, ##)'] += 1; return
            name = re.sub(r'\s+', '', m.group(1)); st = m.start()
        if name.split('::')[-1] in KW_NOTFUNC: s.left['not a function (function-pointer variable, array, ##)'] += 1; return
        pre = txt[:st]
        if re.match(r'[A-Z][A-Z0-9_]{2,}$', name) and pre.strip(): s.left['macro-declared (CAPS name)'] += 1; return
        # balanced close
        i = m.end(); d = 1
        while i < len(txt) and d:
            d += (txt[i] == '(') - (txt[i] == ')'); i += 1
        if d: s.left['not a function (function-pointer variable, array, ##)'] += 1; return
        params, tail = txt[m.end():i - 1], txt[i:].strip()
        tm = re.match(r'(const\b)?\s*(volatile\b)?\s*(=\s*0\s*)?(:[^:].*|throw\s*\(.*\))?$', tail, re.S)
        if not tm:
            if re.match(r'[A-Za-z_]', tail) and not pre.strip():   # DECLARE_X(a) followed by a declaration, no ';' in between
                return s.stmt(tail, pos + i, scopes, path, f, ln)
            s.left['not a function (function-pointer variable, array, ##)'] += 1; return
        const = bool(tm.group(1))
        if re.search(r'[=,(){}]', pre): s.left['not a function (function-pointer variable, array, ##)'] += 1; return
        ptoks = tokens(pre); conv = ''; ret = []; spec = set(); extc = False
        for t in ptoks:
            if t in CONV: conv = CONV[t] or conv
            elif t in SPEC: spec.add(t)
            elif t == '__EXTC__': extc = True
            else: ret.append(t)
        if extc or kind == 'extc': s.left['extern "C"'] += 1; return
        while len(ret) > 1 and re.match(r'[A-Z][A-Z0-9_]{2,}$', ret[0]) and ret[0] not in s.td and ret[0] not in BUILTIN_TD: ret.pop(0)
        comps = [c for c in name.split('::') if c]
        last = comps[-1]
        if not ret:
            outer = (path[-1] if path else '')
            if last.startswith('~') or (len(comps) > 1 and comps[-2] == last) or (len(comps) == 1 and outer == last): s.left['constructor/destructor'] += 1
            else: s.left['no return type (macro)'] += 1
            return
        if 'static' in spec and kind != 'class': s.left['static free function'] += 1; return
        if any(p == '' for p in path): s.left['anonymous namespace'] += 1; return
        if 'friend' in spec: full = comps
        else: full = list(path) + comps
        full = [s.td[c] if c in s.td and c not in s.td_bad and re.match(r'[A-Za-z_]\w*$', s.td[c]) and c != full[-1] or False else c for c in full[:-1]] + [full[-1]]
        full = '::'.join(sum((c.split('::') for c in full), []))
        ps = [s.nparam(p, tuple(full.split('::')[:-1])) for p in split_top(params)]
        ps = tuple(p for p in ps if p is not None)
        s.decls.append(dict(name=full, params=','.join(ps), const=const, conv=conv, ret=s.ntype(' '.join(ret), tuple(path)), raw=' '.join(ret), file=f, line=ln(pos), defn=defn))

    def run(s, f, rel, text):
        s.files += 1; s.cur = rel
        t = blank(text); nl = [m.start() for m in re.finditer('\n', t)]
        ln = lambda p: bisect.bisect_left(nl, p) + 1
        scopes = []; path = []; buf = 0; pd = 0; i = 0; n = len(t); body = 0
        while i < n:
            c = t[i]
            if body:
                if c == '{': body += 1
                elif c == '}':
                    body -= 1
                    if not body: buf = i + 1
                i += 1; continue
            if c == '(': pd += 1
            elif c == ')': pd = max(0, pd - 1)
            elif c == ';': s.stmt(t[buf:i], buf, scopes, path, rel, ln); buf = i + 1; pd = 0
            elif c == '{' and pd == 0:
                h = re.sub(r'^\s*((public|private|protected)\s*:\s*)+', '', t[buf:i]).strip(); hh = re.sub(r'^typedef\s+', '', h)
                tmpl = re.match(r'template\s*<', hh) is not None
                if tmpl: hh = re.sub(r'^template\s*<.*?>\s*', '', hh, flags=re.S)
                kind = scopes[-1][0] if scopes else 'global'
                m = re.match(r'(class|struct|union)\b([^():;]*)', hh); mn = re.match(r'namespace\b\s*(\w*)', hh)
                if re.match(r'extern\s+__EXTC__\s*$', hh): scopes.append(('extc', ''))
                elif mn and kind in ('global', 'ns', 'extc'): scopes.append(('ns', mn.group(1))); path.append(mn.group(1))
                elif m and '(' not in hh:
                    w2 = re.findall(r'[A-Za-z_]\w*', re.split(r'(?<!:):(?!:)', m.group(2))[0])
                    nm = w2[-1] if w2 else ''
                    scopes.append(('tmpl' if tmpl else 'class', nm)); path.append(nm); s.types.add('::'.join(path)); s.cdefs.setdefault('::'.join(path), set()).add(s.cur)
                    bl = re.split(r'(?<!:):(?!:)', m.group(2), 1)
                    if len(bl) > 1 and nm: s.bases['::'.join(path)] = [re.sub(r'\s+', '', x.split()[-1]) for x in bl[1].split(',') if x.split() and '<' not in x]
                elif re.match(r'enum\b', hh) and (re.match(r'enum\s+(\w+)', hh) and (s.types.add('::'.join(path + [re.match(r'enum\s+(\w+)', hh).group(1)])), s.enums.add('::'.join(path + [re.match(r'enum\s+(\w+)', hh).group(1)]))) or True) or re.search(r'=\s*$', hh) or '(' not in hh and kind in ('class', 'global', 'ns') and not re.search(r'\)\s*(const)?\s*$', hh):
                    body = 1
                    if '(' in hh: s.stmt(hh, buf, scopes, path, rel, ln)
                    i += 1; continue
                else:
                    if not tmpl and kind != 'tmpl': s.stmt(hh + '{', buf + (len(t[buf:i]) - len(t[buf:i].lstrip())), scopes, path, rel, ln)
                    elif '(' in hh: s.left['template'] += 1
                    body = 1; i += 1; continue
                buf = i + 1; pd = 0
            elif c == '}':
                if scopes:
                    k, nm = scopes.pop()
                    if k in ('ns', 'class', 'tmpl'): path.pop()
                buf = i + 1; pd = 0
            i += 1

def kind(rts):   # prim: differing primitives / void / by-value; ptr-vs-int: pointer against a non-pointer; ptr-only: pointers or references only (same width)
    ptr = [t.endswith(('*', '&')) for t in rts]
    return 'ptr-only' if all(ptr) else 'ptr-vs-int' if any(ptr) else 'prim'

def split_top(p):
    out, d, cur = [], 0, ''
    for c in p:
        if c in '(<[': d += 1
        elif c in ')>]': d -= 1
        if c == ',' and d == 0: out.append(cur); cur = ''
        else: cur += c
    return out + [cur]

def swapped(root):
    out = set()
    for l in open(os.path.join(ROOT, 'tools/swaps.txt'), errors='replace'):
        if l.strip() and not l.startswith('#'): out.add(l.split()[0])
    return out

def closure(files, texts, byname):
    seen = set(); st = list(files)
    while st:
        f = st.pop()
        if f in seen: continue
        seen.add(f)
        for inc in re.findall(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', texts.get(f, ''), re.M):
            for g in byname.get(os.path.basename(inc).lower(), []): st.append(g)
    return seen

def main():
    a = sys.argv[1:]; root = ROOT + '/recon'; csvp = ROOT + '/tables/rettype_conflicts.csv'; top = 40
    if '--root' in a: root = os.path.abspath(a[a.index('--root') + 1])
    if '--root' in a: csvp = None   # a scan of another root never overwrites the table
    if '--csv' in a: csvp = a[a.index('--csv') + 1]
    if '--top' in a: top = int(a[a.index('--top') + 1])
    sc = Scan(); texts = {}; byname = collections.defaultdict(list); order = []
    for dp, dn, fn in os.walk(root):
        rel = os.path.relpath(dp, root)
        if rel.startswith('notes') or rel.startswith('twins/jobs') or rel.startswith('twins' + os.sep + 'jobs'): dn[:] = []; continue
        for f in sorted(fn):
            if f.endswith(('.h', '.cpp')):
                p = os.path.join(dp, f); r = os.path.relpath(p, ROOT) if root.startswith(ROOT) else os.path.relpath(p, root)
                texts[r] = open(p, errors='replace').read(); byname[f.lower()].append(r); order.append(r)
    for r in order:   # typedefs first (pass 1), declarations second (pass 2)
        sc.run(None, r, texts[r])
    td, bad = sc.td, sc.td_bad; sc2 = Scan(); sc2.td, sc2.td_bad, sc2.types, sc2.bases, sc2.enums = {**BUILTIN_TD, **td}, bad, sc.types, sc.bases, sc.enums
    for r in order: sc2.run(None, r, texts[r])
    sc = sc2
    sw = swapped(root); sw = {x for x in sw if x in texts}
    own = sw; seen = closure(sw, texts, byname) - own
    groups = collections.defaultdict(list)
    for d in sc.decls: groups[(d['name'], d['conv'], d['params'], d['const'])].append(d)
    rows = []; nkeys = len(groups)
    for k, ds in groups.items():
        rts = sorted({d['ret'] for d in ds})
        if len(rts) < 2: continue
        dedup = {(d['file'], d['line']): d for d in ds}.values()
        ds = sorted(dedup, key=lambda d: (d['file'], d['line']))
        o = {d['ret'] for d in ds if d['file'] in own}; h = {d['ret'] for d in ds if d['file'] in seen}
        rel_side = o | h; out = {d['ret'] for d in ds if d['file'] not in own and d['file'] not in seen}
        cls = 'A1' if o and (set(rts) - o) else 'A2' if h and (set(rts) - h) else 'R' if rel_side and len(rel_side) > 1 else 'B'
        if cls == 'A1' and not (set(rts) - o): cls = 'B'
        used = next(iter(o)) if len(o) == 1 else next(iter(h)) if not o and len(h) == 1 else ''
        flags = []; kd = kind(rts)
        names = {x for d in ds for x in tokens(d['raw'])}
        if names & bad: flags.append('unresolved-typedef?')
        last = {t.split('::')[-1].rstrip('*&') for t in rts}
        if len({t.replace('const ', '').rstrip('*& ').split('::')[-1] + '*' * t.count('*') for t in rts}) < len(rts) or len(last) < len(rts) and kd == 'ptr-only': flags.append('same-last-name?')
        if rts and all(t in sc.enums or t in ('int', 'unsigned') for t in rts): flags.append('enum-vs-int (same code)')
        cq = k[0].rsplit('::', 1)[0] if '::' in k[0] else ''                # 2026-12-06 (191st, item 21): a class with a body in several of the row's files
        cf = sorted(sc2.cdefs.get(cq, ())) if cq else []                     # (a twin or a draft that declares the class again for itself): the two
        if len(cf) > 1 and len({d['file'] for d in ds} & set(cf)) > 1:      # declarations may be two classes of one name, each right for its file
            flags.append('class-body-in-%d-files?' % len(cf))
        pl = ['%s:%d' % (d['file'], d['line']) for d in ds]
        places = ' '.join(pl[:6]) + (' +%d more' % (len(pl) - 6) if len(pl) > 6 else '')
        rows.append(dict(name=k[0] + ('/const' if k[3] else '') + (' ' + k[1] if k[1] else ''), params=k[2], return_types=' | '.join(rts), n_decls=len(ds),
                         used_by_exact=used, places=places, cls=cls, kind=kd, flags=' '.join(flags), nt=len(rts)))
    rk = {'A1': 0, 'R': 1, 'A2': 2, 'B': 3}
    kk = {'prim': 0, 'ptr-vs-int': 1, 'ptr-only': 2}
    rows.sort(key=lambda r: (rk[r['cls']], bool(re.sub(r'class-body-in-\d+-files\?', '', r['flags']).strip()), kk[r['kind']],   # the 191st's flag is a note: it does not move a row (the gate's first 20 stay)
                              '/fearCC/' in r['places'], -r['n_decls'], r['name']))
    if csvp: os.makedirs(os.path.dirname(os.path.abspath(csvp)), exist_ok=True)
    with open(csvp or os.devnull, 'w', newline='') as fh:
        w = csv.DictWriter(fh, ['name', 'params', 'return_types', 'n_decls', 'used_by_exact', 'places', 'class', 'kind', 'flags'], extrasaction='ignore')
        w.writeheader()
        for r in rows: w.writerow({**r, 'class': r['cls']})
    for i, r in enumerate(rows[:top], 1):
        print('%2d %-2s %-10s %s(%s) : %s  [n=%d exact=%s] %s %s' % (i, r['cls'], r['kind'], r['name'], r['params'], r['return_types'], r['n_decls'], r['used_by_exact'] or '-', r['places'][:150], r['flags']))
    cnt = collections.Counter(r['cls'] for r in rows)
    print('conflicts %d (%s) of %d keys from %d declarations in %d files; swapped files %d, header closure %d; csv %s' % (
        len(rows), ' '.join('%s=%d' % kv for kv in sorted(cnt.items())), nkeys, len(sc.decls), sc.files, len(own), len(seen), csvp or '(none, --root)'))
    fc = collections.Counter(re.sub(r'\d+', 'N', f) for r in rows for f in (r['flags'].replace('enum-vs-int (same code)', 'enum-vs-int').split() or ['none']))
    print('flags (a row can carry several; flagged rows are kept, not dropped): %s; rows without a flag: %d' % (
        ', '.join('%s %d' % kv for kv in sorted(fc.items()) if kv[0] != 'none'), fc['none']))
    print('left out: ' + ('; '.join('%s %d' % kv for kv in sorted(sc.left.items())) or 'nothing') + '; typedef names ambiguous or class-scoped: %d' % len(bad))

if __name__ == '__main__': main()
