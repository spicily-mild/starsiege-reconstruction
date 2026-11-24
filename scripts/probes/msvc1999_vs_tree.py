"""msvc1999_vs_tree.py - the June 1999 MSVC build (tables/msvc1999_symbols.csv) against the Borland objects the project
compiles from the Tribes tree (work/cov/all/*.obj, Borland OMF, mangled public names @Class@method$qqr...).

  python3 -I scripts/probes/msvc1999_vs_tree.py            writes tables/msvc1999_vs_tree.csv and prints totals + per-file gate

Comparison is by (qualified class, member name) and a normalised parameter list: class/struct/enum keywords, const and
volatile dropped, integer types folded to short names, template arguments erased to <> on both sides, function pointers
folded to 'func'. A member's const flag is kept. Overloads are paired exactly first, then by parameter count, then in order.
Gate (first Core objects present on both sides; bitstream.obj has no tree object): base 89% in both, bitset 43%, blkstrm 81%,
crc16 100%, filename 26% (template instantiations the tree emits and MSVC does not), filrstrm 94%, filstrm 94%, filwstrm 94%,
lzhrstrm 100%, lzhuff 81%; of the members in both, 98% have the same normalised parameter list. 'Only in June' is mostly inline
members Borland did not emit; 'only in the tree' is mostly template instantiations and implicit destructors.
Borland decoding (own): $q..., $x const, $bctr/$bdtr/$basg/$bsubs..., t<n> back-reference to parameter n, <len>name,
%Template$t...% (arguments skipped), q... function types."""
import sys, os, csv, glob, re, collections
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, 'scripts'))
import omf, msvc1999

# ---------- Borland ----------
def bor_publics(path):
    out = []
    for t, b, _ in omf.records(open(path, 'rb').read()):
        if t in (0x90, 0x91):
            big = (t == 0x91); i = 0
            def idx():
                nonlocal i
                v = b[i]; i += 1
                if v & 0x80: v = ((v & 0x7f) << 8) | b[i]; i += 1
                return v
            idx(); sg = idx()
            if sg == 0: i += 2
            while i < len(b):
                n = b[i]; out.append(b[i + 1:i + 1 + n].decode('latin1')); i += 1 + n + (4 if big else 2); idx()
        elif t == 0xB0:   # communal names (virtual segments)
            i = 0
            while i < len(b):
                n = b[i]; out.append(b[i + 1:i + 1 + n].decode('latin1')); i += 1 + n
                def rd():
                    nonlocal i
                    v = b[i]; i += 1
                    if v & 0x80: v = ((v & 0x7f) << 8) | b[i]; i += 1
                    return v
                rd(); dt = b[i]; i += 1
                for _ in range(2 if dt == 0x61 else 1):
                    l = b[i]; i += 1
                    i += {0x81: 2, 0x84: 3, 0x88: 4}.get(l, 0)
    return out

BOPS = {'bctr': None, 'bdtr': None, 'bsubs': 'operator[]', 'basg': 'operator=', 'brmul': 'operator*=', 'brdiv': 'operator/=',
        'brplu': 'operator+=', 'brmin': 'operator-=', 'brlsh': 'operator<<=', 'brrsh': 'operator>>=', 'beql': 'operator==',
        'bneq': 'operator!=', 'blss': 'operator<', 'binc': 'operator++', 'bdec': 'operator--', 'bcall': 'operator()',
        'badd': 'operator+', 'bsub': 'operator-', 'bmul': 'operator*', 'bdiv': 'operator/', 'bgtr': 'operator>',
        'bleq': 'operator<=', 'bgeq': 'operator>=', 'bnot': 'operator!', 'barow': 'operator->', 'bnew': 'operator new',
        'bdele': 'operator delete', 'bind': 'operator*', 'brmod': 'operator%=', 'bmod': 'operator%'}
PRIMS = {'v': 'void', 'c': 'char', 's': 'short', 'i': 'int', 'l': 'long', 'f': 'float', 'd': 'double', 'g': 'long double',
         'j': '__int64', 'w': 'wchar_t', 'o': 'bool'}
class BFail(Exception): pass
class BP:
    def __init__(s, t): s.t = t; s.i = 0; s.params = []
    def peek(s): return s.t[s.i:s.i + 1]
    def get(s):
        if s.i >= len(s.t): raise BFail('eof')
        c = s.t[s.i]; s.i += 1; return c
    def counted(s):
        j = s.i
        while s.t[j:j + 1].isdigit(): j += 1
        n = int(s.t[s.i:j]); raw = s.t[j:j + n]
        if len(raw) < n: raise BFail('count')
        s.i = j + n; return bor_cname(raw)
    def type(s):
        c = s.get()
        if c in 'pr': return s.type() + ('*' if c == 'p' else '&')
        if c in 'xy': return s.type()
        if c == 'u': return 'unsigned ' + {'c': 'char', 's': 'short', 'i': 'int', 'l': 'long', 'j': '__int64'}[s.get()]
        if c == 'z': s.get(); return 'signed char'
        if c in PRIMS: return PRIMS[c]
        if c.isdigit(): s.i -= 1; return s.counted()
        if c == 't':
            j = s.i
            while s.t[j:j + 1].isdigit(): j += 1
            if j == s.i: raise BFail('t')
            n = int(s.t[s.i:j]); s.i = j
            if n < 1 or n > len(s.params): raise BFail('tref')
            return s.params[n - 1]
        if c == 'e': return '...'
        if c == 'q':
            if s.peek() == 'q': s.i += 2
            while s.peek() != '$':
                if not s.peek(): raise BFail('fn')
                s.params_inner = s.type()
            s.i += 1; s.type(); return '(func)'
        if c == 'a':
            j = s.i
            while s.t[j:j + 1].isdigit(): j += 1
            s.i = j
            if s.peek() == '$': s.i += 1
            return s.type() + '[]'
        if c == 'm':   # pointer to member: m<class>...
            return s.type() + '(::*)'
        raise BFail('type ' + c)

def bor_cname(raw):
    """a counted/qualified Borland name: Scope@Name, %Tmpl$t...% -> Tmpl<>"""
    out = []; i = 0; n = len(raw)
    while i < n:
        if raw[i] == '%':
            i += 1; j = raw.index('$', i) if '$' in raw[i:] else n; base = raw[i:j]; i = j
            depth = 1
            while i < n:                              # skip arguments: counted names are skipped as a block
                ch = raw[i]
                if ch.isdigit():
                    k = i
                    while k < n and raw[k].isdigit(): k += 1
                    i = k + int(raw[i:k]) if k > i else i + 1
                    continue
                if ch == '%': break
                i += 1
            i += 1
            out.append(base + '<>')
        else:
            j = i
            while j < n and raw[j] not in '@%': j += 1
            out.append(raw[i:j]); i = j
        if i < n and raw[i] == '@': i += 1
    return '::'.join(out)

def split_top(name):
    """@A@%T$t..%@m$q... -> (scope comps, last component, rest); None if not a function-like name"""
    if not name.startswith('@'): return None
    i = 1; comps = []; n = len(name)
    while i < n:
        if name[i] == '%':
            d = 0; j = i
            # skip the template: counted names inside make '%' unreliable, so scan with the count rule
            j = i + 1
            while j < n and name[j] != '%':
                if name[j].isdigit():
                    k = j
                    while k < n and name[k].isdigit(): k += 1
                    j = k + int(name[j:k]) if k > j else j + 1
                else: j += 1
            j += 1
            comps.append(name[i:j]); i = j
        else:
            j = i
            while j < n and name[j] not in '@$': j += 1
            if j > i: comps.append(name[i:j])
            i = j
        if i < n and name[i] == '@': i += 1
        elif i < n and name[i] == '$': break
    return comps, name[i:]

def bor_member(name):
    """-> (scope, member, params list, const) or None"""
    sp = split_top(name)
    if not sp: return None
    comps, rest = sp
    if not rest.startswith('$') or comps and comps[-1] == '' and False: return None
    # rest: $x?q... possibly after $bctr/$bdtr etc: '$bctr$qqr...' ; or '$xt$..' typeinfo
    m = re.match(r'\$(b[a-z]+)(.*)$', rest)
    mname = None
    if m:
        code, rest = m.group(1), m.group(2)
        if code not in BOPS: return None
        mname = code
    const = False
    if rest.startswith('$x'): const = True; rest = '$' + rest[2:]
    if not rest.startswith('$q'): return None
    if mname is None:
        if not comps: return None
        mname = comps[-1]; comps = comps[:-1]
    scope = '::'.join(bor_cname(c) if c.startswith('%') else c for c in comps)
    if mname == 'bctr': member = scope.split('::')[-1].split('<')[0]
    elif mname == 'bdtr': member = '~' + scope.split('::')[-1].split('<')[0]
    elif mname in BOPS: member = BOPS[mname]
    else: member = mname
    if mname.startswith('%'): return None
    p = BP(rest[2:])
    if p.peek() == 'q': p.i += 2     # qqr...: calling convention marker
    try:
        while p.i < len(p.t):
            p.params.append(p.type())
    except (BFail, IndexError, ValueError, KeyError):
        return scope, member, None, const
    params = p.params
    if params == ['void']: params = []
    return scope, member, params, const

INTS = {'unsigned int': 'uint', 'unsigned long': 'ulong', 'unsigned short': 'ushort', 'unsigned char': 'uchar',
        'signed char': 'schar', 'unsigned __int64': 'uint64', '__int64': 'int64', 'long double': 'ldouble'}
def erase_targs(s):
    out = []; d = 0
    for ch in s:
        if ch == '<':
            if d == 0: out.append('<>')
            d += 1
        elif ch == '>': d -= 1
        elif d == 0: out.append(ch)
    return ''.join(out)
def canon(t):
    t = erase_targs(t)
    if '(' in t: return 'func*' if '*' in t.split(')')[0] or '(func)' in t else 'func'
    t = re.sub(r'\b(class|struct|union|enum|const|volatile)\b', '', t)
    t = re.sub(r'\s+', ' ', t).strip()
    for k, v in INTS.items(): t = t.replace(k, v)
    return t.replace(' ', '')
def canon_ms_name(s): return erase_targs(s)
PRIMSET = {'void', 'char', 'short', 'int', 'long', 'float', 'double', 'bool', 'uint', 'ulong', 'ushort', 'uchar', 'schar', 'ldouble',
           'int64', 'uint64', 'wchar_t', '...', 'char*', 'void*'}
def sig_of(scope, params, const):
    ps = tuple(canon(p) for p in params)
    if '<>' in scope: ps = tuple(p if p in PRIMSET else 'T' for p in ps)   # element-type dependent: shape only
    return (ps, bool(const))

def load_tree():
    """-> {(scope, member): [(params tuple, const, objname)]} plus per-file dict"""
    mem = collections.defaultdict(set); files = collections.defaultdict(set); bad = 0; total = 0
    for f in sorted(glob.glob(os.path.join(ROOT, 'work/cov/all/*.obj'))):
        base = os.path.basename(f).lower()
        for n in bor_publics(f):
            r = bor_member(n)
            if not r: continue
            total += 1
            scope, member, params, const = r
            if params is None: bad += 1; continue
            key = (canon_ms_name(scope), member)
            sig = sig_of(key[0], params, const)
            mem[key].add(sig); files[base].add((key, sig))
    return mem, files, total, bad

def load_june():
    mem = collections.defaultdict(set); files = collections.defaultdict(set); folder = {}
    for r in msvc1999.load_rows():
        if r['kind'] not in ('member function', 'virtual function', 'static member function', 'constructor', 'destructor',
                             'operator', 'global function'): continue
        if r['name'].startswith('`'): continue
        ps = [p.strip() for p in msvc1999_split(r['parameters'])] if r['parameters'] not in ('', 'void') else []
        key = (canon_ms_name(r['scope']), r['name'])
        sig = sig_of(key[0], ps, r['const'])
        mem[key].add(sig)
        base = os.path.basename(r['obj']).split('(')[0].lower()
        files[base].add((key, sig)); folder[key] = r['folder'].split('/')[-1]; folder[key[0]] = folder[key]
    return mem, files, folder

def msvc1999_split(s):
    out = []; d = 0; cur = ''
    for ch in s:
        if ch in '<(': d += 1
        elif ch in '>)': d -= 1
        if ch == ',' and d == 0: out.append(cur); cur = ''
        else: cur += ch
    if cur.strip(): out.append(cur)
    return out

def compare_sets(a, b):
    """a = June sigs, b = tree sigs -> list of (status, june sig, tree sig)"""
    a = set(a); b = set(b); res = []
    both = a & b
    for x in sorted(both): res.append(('in both, same parameters', x, x))
    a -= both; b -= both
    a = sorted(a); b = sorted(b)
    for x in list(a):
        m = [y for y in b if len(y[0]) == len(x[0]) and y[1] == x[1]]
        if m: res.append(('in both, parameters differ', x, m[0])); a.remove(x); b.remove(m[0])
    for x in list(a):
        if b: y = b.pop(0); res.append(('in both, parameters differ', x, y)); a.remove(x)
    for x in a: res.append(('only in June 1999', x, None))
    for y in b: res.append(('only in the tree', None, y))
    return res

def fmt(sig): return '' if sig is None else '(' + ', '.join(sig[0]) + ')' + (' const' if sig[1] else '')

def main():
    tmem, tfiles, ttotal, tbad = load_tree()
    jmem, jfiles, jfolder = load_june()
    tclasses = {k[0] for k in tmem}; jclasses = {k[0] for k in jmem}
    common = tclasses & jclasses
    rows = []; tot = collections.Counter()
    # global functions (scope ''): only for objects present on both sides
    cf = set(jfiles) & set(tfiles); gj = collections.defaultdict(set); gt = collections.defaultdict(set); gfold = {}
    for b in cf:
        for k, sg in jfiles[b]:
            if k[0] == '': gj[k].add(sg)
        for k, sg in tfiles[b]:
            if k[0] == '': gt[k].add(sg)
    for r0 in msvc1999.load_rows():
        if r0['kind'] == 'global function': gfold[(('', r0['name']))] = r0['folder'].split('/')[-1]
    for key in sorted(set(gj) | set(gt)):
        for st, a, b in compare_sets(gj.get(key, ()), gt.get(key, ())):
            rows.append(dict(library=gfold.get(key, ''), cls='(global)', member=key[1], status=st, june1999=fmt(a), tree=fmt(b)))
            tot[st] += 1; tot['  of which global functions: ' + st] += 1
    for key in sorted(set(jmem) | set(tmem)):
        if key[0] not in common or key[0] == '': continue
        for st, a, b in compare_sets(jmem.get(key, ()), tmem.get(key, ())):
            rows.append(dict(library=jfolder.get(key, jfolder.get(key[0], '')), cls=key[0], member=key[1], status=st, june1999=fmt(a), tree=fmt(b)))
            tot[st] += 1
    with open(os.path.join(ROOT, 'tables/msvc1999_vs_tree.csv'), 'w', newline='') as f:
        w = csv.DictWriter(f, ['library', 'cls', 'member', 'status', 'june1999', 'tree']); w.writeheader(); w.writerows(rows)
    print('tree publics decoded as members', ttotal, 'param-parse failures', tbad)
    print('classes: June', len(jclasses), 'tree', len(tclasses), 'both', len(common))
    print(dict(tot))
    # per file gate: first 10 alphabetically among Core objects
    core = sorted({os.path.basename(r['obj']).lower() for r in msvc1999.load_rows() if r['folder'].endswith('/Core') and r['obj'].endswith('.obj')}, key=str.lower)
    n = 0
    print('per-file gate (first 10 Core objects present on both sides):')
    for b in core:
        if b not in tfiles: print('  (tree side lacks %s)' % b); continue
        if b not in jfiles: continue
        n += 1
        J = {sig_key for sig_key in jfiles[b]}; T = tfiles[b]
        # compare per file by member keys and signatures
        jk = collections.defaultdict(set); tk = collections.defaultdict(set)
        for k, s in J: jk[k].add(s)
        for k, s in T: tk[k].add(s)
        keys = set(jk) | set(tk); c = collections.Counter()
        for k in keys:
            for st, _, _ in compare_sets(jk.get(k, ()), tk.get(k, ())): c[st] += 1
        both = c['in both, same parameters'] + c['in both, parameters differ']
        union = sum(c.values())
        print('  %-18s same %3d differ %3d onlyJune %3d onlyTree %3d  both-rate %.0f%%  same-of-both %.0f%%' % (b, c['in both, same parameters'], c['in both, parameters differ'], c['only in June 1999'], c['only in the tree'], 100.0 * both / max(union, 1), 100.0 * c['in both, same parameters'] / max(both, 1)))
        if n == 10: break

if __name__ == '__main__':
    main()
