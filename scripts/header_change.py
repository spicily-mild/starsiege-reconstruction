#!/usr/bin/env python3
"""header_change.py - what a change to recon headers does to every file that includes them: one table.

Why (2026-11-28): the same loop was written by hand twice in one day. The lead renamed six members and compiled the 21
includers in a shell loop that hid the compiler's errors (a full check failed); the W-049 headers agent wrote its own includer
list and an A/B object comparison in 13 calls. This is that loop, once: the includers (through other headers too), which of
them are in the relink, a build of each BEFORE (a recon commit) and AFTER (the working tree), and a comparison of the objects.

usage (repo root):
  .venv/bin/python -I scripts/header_change.py HEADER [HEADER ...] [--base REV] [--tree DIR] [--list] [--fresh] [-j N]
  .venv/bin/python -I scripts/header_change.py --files FILE.cpp [FILE.cpp ...] [--base REV] ...     # these sources, no includer search
  .venv/bin/python -I scripts/header_change.py --gate
  HEADER   a header by name (simGuiHud.h) or path; several: the union of their includers
  --base   the recon commit the BEFORE objects are built from (default HEAD: "what did my uncommitted change do")
  --tree   the AFTER tree (default recon/, the working tree); the gate uses changed copies
  --list   only list the includers and whether each is in the relink (no compile)
  --fresh  rebuild the BEFORE objects (they are kept per commit in work/hc/, because a commit does not change)
  -j N     compiles at once (default 6)
Verdicts per includer:
  same      the object is equal record by record (the two Borland comment records that carry time stamps and include paths,
            classes E8 and E9, are left out): a pure rename or a comment change shows `same` everywhere
  CHANGED   the object differs; the kinds are named (bytes = code or data, fixups, names = public/external/communal names,
            segments = segment sizes). Expected when a layout, a signature or code changed; then the relink decides
  FAILS     the file compiled BEFORE and does not compile AFTER; the first error line is printed
  new       the file is not in the BEFORE tree; base-fails: it did not compile BEFORE either (not counted against the change)
Exit 1 when a file FAILS, else 0. `same` on every includer in the relink is strong evidence, not the gate: a file is done
when `tools/check_state --full` passes.
Includers: every .cpp under the tree (not notes/, tools_*/, include/) that includes a named header by name, directly or
through headers of recon/include and the Tribes include path (matched by file name, as the compiler's path would: the first
folder on the path wins). Left out, and printed: files that include a header only under a macro the build does not define
are still listed (the search does not evaluate #if); sources outside the tree.

Gate (2026-11-28, `--gate`; round 1): four known truths, 4 of 4.
  1. no change: scanXEntry_p.h, HEAD against the working tree at the same commit: every includer `same` (the comparison adds no noise).
  2. the member renames of recon 1dc7721 (scanXEntry_p.h, encyclopediaEntry_p.h; `check_state --full` passed with every byte
     unchanged): --base 1dc7721~1 against 1dc7721: every includer `same`.
  3. a layout change (the two members `date` and `type` of ScanXEntry trade places in a copy of the tree): scanXEntry.cpp,
     which reads and writes both, is CHANGED (bytes), and at least one includer that touches neither stays `same`.
  4. a broken rename (`longTxt` renamed in the header only): scanXEntry.cpp FAILS with the compiler's line naming the member.
The figures of the run are printed by --gate."""
import concurrent.futures, os, re, shutil, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c, omf

HC = os.path.join(ROOT, 'work/hc')
RECON = os.path.join(ROOT, 'recon')
INC = re.compile(r'^[ \t]*#[ \t]*include[ \t]*[<"]([^>"]+)[>"]', re.M)
KIND = {0xA0: 'bytes', 0xA1: 'bytes', 0xA2: 'bytes', 0xA3: 'bytes', 0xC2: 'bytes', 0xC3: 'bytes', 0x9C: 'fixups', 0x9D: 'fixups',
        0x8C: 'names', 0x90: 'names', 0x91: 'names', 0xB0: 'names', 0xB4: 'names', 0xB5: 'names', 0xB6: 'names', 0xB7: 'names',
        0x96: 'names', 0x98: 'segments', 0x99: 'segments'}
_PATH = None


def inc_path(tree):
    """the compiler's include folders with recon/include taken from TREE"""
    global _PATH
    if _PATH is None: _PATH = c.glob_inc()
    return [os.path.join(tree, 'include') if p == ROOT + '/recon/include' else p for p in _PATH]


def includes(path):
    try: return {os.path.basename(x.replace('\\', '/')).lower() for x in INC.findall(open(path, errors='replace').read())}
    except OSError: return set()


def sources(tree):
    out = []
    for dp, dn, fn in os.walk(tree):
        dn[:] = [d for d in dn if d not in ('.git', 'notes', 'include') and not d.startswith('tools_')]
        out += [os.path.join(dp, f) for f in fn if f.lower().endswith('.cpp')]
    return sorted(out)


def includers(tree, headers):
    """-> (sources that reach one of the headers, the headers on the way)"""
    first = {}                                             # file name -> the first file of that name on the include path
    for d in inc_path(tree):
        if not os.path.isdir(d): continue
        for f in sorted(os.listdir(d)):
            if f.lower().endswith(('.h', '.hpp', '.inl')): first.setdefault(f.lower(), os.path.join(d, f))
    inc_of = {n: includes(p) for n, p in first.items()}
    want = {os.path.basename(h).lower() for h in headers}
    missing = sorted(w for w in want if w not in first)
    grew = True
    while grew:
        grew = False
        for n, inc in inc_of.items():
            if n not in want and inc & want: want.add(n); grew = True
    return [s for s in sources(tree) if includes(s) & want], want, missing


def relink_set():
    out = set()
    for l in open(os.path.join(ROOT, 'tools/swaps.txt'), errors='replace'):
        t = l.split()
        if t and not t[0].startswith('#') and t[0].startswith('recon/'): out.add(t[0][len('recon/'):])
    return out


def base_tree(rev, fresh=False):
    h = subprocess.run(['git', '-C', RECON, 'rev-parse', '--verify', rev + '^{commit}'], capture_output=True, text=True).stdout.strip()
    if not h: sys.exit('header_change.py: %s is not a commit of recon/' % rev)
    d = os.path.join(HC, 'base_' + h[:12])
    if fresh and os.path.isdir(d): shutil.rmtree(d); shutil.rmtree(os.path.join(HC, 'before_' + h[:12]), ignore_errors=True)
    if not os.path.isdir(d):
        os.makedirs(d + '.tmp', exist_ok=True)
        a = subprocess.Popen(['git', '-C', RECON, 'archive', h], stdout=subprocess.PIPE)
        subprocess.run(['tar', '-x', '-C', d + '.tmp'], stdin=a.stdout, check=True); a.wait()
        os.rename(d + '.tmp', d)
    return d, h[:12]


def build(tree, rels, out, jobs, reuse=False):
    """compile TREE/rel for every rel into OUT/<folder>/<name>.obj -> {rel: obj path or None}"""
    path = inc_path(tree); orig = c.glob_inc; c.glob_inc = lambda: path
    def one(rel):
        o = os.path.join(out, os.path.dirname(rel).replace('/', '_'))
        obj = os.path.join(o, os.path.basename(rel).rsplit('.', 1)[0] + '.obj')
        if reuse and os.path.exists(obj[:-4] + '.log'): return rel, obj if os.path.exists(obj) else None
        if not os.path.exists(os.path.join(tree, rel)): return rel, 'absent'
        return rel, c.compile_at(os.path.join(tree, rel), o, c.BASE)
    try:
        with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as ex: return dict(ex.map(one, rels))
    finally: c.glob_inc = orig


def norm(obj):
    out = {}
    for t, body, chk in omf.records(open(obj, 'rb').read()):
        if t == 0x88 and len(body) >= 2 and body[1] in (0xE8, 0xE9): continue      # source and dependency records: time stamps, paths
        out.setdefault(KIND.get(t, 'other'), []).append((t, body))
    return out


def first_error(obj_dir, rel):
    log = os.path.join(obj_dir, os.path.dirname(rel).replace('/', '_'), os.path.basename(rel).rsplit('.', 1)[0] + '.log')
    try: e = [l.strip() for l in open(log, errors='replace') if l.startswith(('Error', 'Fatal'))]
    except OSError: e = []
    return (e[0][:150] + ('  (+%d more)' % (len(e) - 1) if len(e) > 1 else '')) if e else 'no object, no error line (see %s)' % os.path.relpath(log, ROOT)


def run(headers, base='HEAD', tree=RECON, jobs=6, fresh=False, only_list=False, files=None, quiet=False):
    """-> {rel: verdict string}; prints the table unless quiet"""
    say = (lambda *a: None) if quiet else print
    tree = os.path.abspath(tree)
    if files:
        rels = sorted(os.path.relpath(os.path.abspath(f), tree) for f in files); via = set(); missing = []
    else:
        srcs, via, missing = includers(tree, headers)
        rels = [os.path.relpath(s, tree) for s in srcs]
    for m in missing: say('NOT FOUND on the include path: %s (no includer can be found for it)' % m)
    inrel = relink_set()
    say('%d includers of %s (%d in the relink)%s' % (len(rels), ' '.join(os.path.basename(h) for h in headers) or 'the named files',
                                                    sum(1 for r in rels if r in inrel),
                                                    '; reached through %d headers' % (len(via) - len(headers)) if len(via) > len(headers) else ''))
    if only_list:
        for r in rels: say('   %-52s %s' % (r, 'relink' if r in inrel else '-'))
        return {}
    bdir, h = base_tree(base, fresh)
    before = build(bdir, rels, os.path.join(HC, 'before_' + h), jobs, reuse=True)
    adir = os.path.join(HC, 'after'); shutil.rmtree(adir, ignore_errors=True)
    after = build(tree, rels, adir, jobs)
    res = {}
    for r in rels:
        b, a = before[r], after[r]
        if b == 'absent': v = 'new' if a else 'FAILS  ' + first_error(adir, r)
        elif b is None: v = 'base-fails' + ('' if a is None else ' (compiles now)')
        elif a is None: v = 'FAILS  ' + first_error(adir, r)
        else:
            nb, na = norm(b), norm(a)
            kinds = [k for k in ('bytes', 'fixups', 'names', 'segments', 'other') if nb.get(k) != na.get(k)]
            v = 'same' if not kinds else 'CHANGED  ' + ', '.join(kinds)
        res[r] = v
        if v != 'same' or len(rels) <= 40: say('   %-52s %-6s %s' % (r, 'relink' if r in inrel else '-', v))
    n = lambda w: sum(1 for v in res.values() if v.split()[0] == w)
    say('%d includers against recon %s: same %d, CHANGED %d, FAILS %d, new %d, base-fails %d%s'
        % (len(rels), h, n('same'), n('CHANGED'), n('FAILS'), n('new'), n('base-fails'),
           '' if len(rels) <= 40 else '   (the `same` rows are not listed above 40 includers)'))
    return res


def gate():
    ok = 0
    print('-- 1. no change (HEAD against the working tree of the same commit)')
    dirty = subprocess.run(['git', '-C', RECON, 'status', '--porcelain'], capture_output=True, text=True).stdout.strip()
    if dirty: print('   recon/ has uncommitted changes: truth 1 needs a clean tree'); r = {}
    else: r = run(['scanXEntry_p.h'], quiet=True)
    t1 = bool(r) and all(v == 'same' for v in r.values()); ok += t1
    print('   %s: %d includers, %d same' % ('OK' if t1 else 'MISS', len(r), sum(1 for v in r.values() if v == 'same')))
    print('-- 2. the renames of recon 1dc7721 (--base 1dc7721~1 against 1dc7721)')
    t, _ = base_tree('1dc7721')
    r = run(['scanXEntry_p.h', 'encyclopediaEntry_p.h'], base='1dc7721~1', tree=t, quiet=True)
    t2 = bool(r) and all(v == 'same' for v in r.values()); ok += t2
    print('   %s: %d includers, %d same' % ('OK' if t2 else 'MISS', len(r), sum(1 for v in r.values() if v == 'same')))
    for name, edit, want in (
            ('3. a layout change (date and type trade places)',
             lambda s: s.replace('Int32 date; ', 'Int32 @@; ').replace('Int32 type; ', 'Int32 date; ').replace('Int32 @@; ', 'Int32 type; '), 'CHANGED'),
            ('4. a broken rename (longTxt renamed in the header only)', lambda s: s.replace('char *longTxt;', 'char *longTxtX;'), 'FAILS')):
        print('-- ' + name)
        g = os.path.join(HC, 'gate_tree'); shutil.rmtree(g, ignore_errors=True); shutil.copytree(t, g)
        p = os.path.join(g, 'include/scanXEntry_p.h'); s = open(p).read(); s2 = edit(s)
        if s2 == s: print('   MISS: the edit did not apply (the header changed since the gate was written)'); continue
        open(p, 'w').write(s2)
        r = run(['scanXEntry_p.h'], base='1dc7721', tree=g, quiet=True)
        v = r.get('program/code/scanXEntry.cpp', '')
        good = v.startswith(want) and (want == 'FAILS' or any(x == 'same' for x in r.values())) and ('longTxt' in v or want != 'FAILS')
        ok += good
        print('   %s: scanXEntry.cpp %s | %d includers: same %d, CHANGED %d, FAILS %d' % ('OK' if good else 'MISS', v[:110], len(r),
              sum(1 for x in r.values() if x == 'same'), sum(1 for x in r.values() if x.startswith('CHANGED')), sum(1 for x in r.values() if x.startswith('FAILS'))))
        shutil.rmtree(g, ignore_errors=True)
    print('gate: %d of 4' % ok)
    return 0 if ok == 4 else 1


def main():
    a = sys.argv[1:]
    if not a or a[0] in ('-h', '--help'): print(__doc__); return 0
    if '--gate' in a: return gate()
    opt = lambda k, d: a[a.index(k) + 1] if k in a else d
    skip = set()
    for k in ('--base', '--tree', '-j'):
        if k in a: skip |= {a.index(k), a.index(k) + 1}
    words = [x for i, x in enumerate(a) if i not in skip and not x.startswith('--')]
    files = words if '--files' in a else None
    res = run([] if files else words, opt('--base', 'HEAD'), opt('--tree', RECON), int(opt('-j', '6')), '--fresh' in a, '--list' in a, files)
    return 1 if any(v.startswith('FAILS') for v in res.values()) else 0


if __name__ == '__main__':
    sys.exit(main())
