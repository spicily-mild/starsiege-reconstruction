#!/usr/bin/env python3
"""Stand-in inline helpers in recon/ against Tribes math/core inlines (quirk C108, WORK_PACKAGES 4a multiplier).

A hand-written `static inline` helper with the same statements as a Tribes inline (TMat3F::set, Point3F::interpolate, ...)
can compile to other registers than the real inline: three simCameraWaypoint functions went from 85.6/90.0/95.2% to exact
(136th session) by calling the Tribes inline instead. This lists every `static inline` helper of recon/ (.cpp and .h), the
functions that call it with their retail status (match_status.csv, from the `// 0xADDR` comment above the caller), and the
Tribes inlines (tribes/darkstar/Ml/Inc, Core/inc) whose body is most alike.

Likeness: the helper's parameter types (Real types folded: RealF->float) and its body features (member names after . or ->,
names called, other names that are not parameters or locals, numeric constants), against a Tribes inline's parameter types
plus its class (as `this`) and its body features, one level of called Tribes inlines added. Score = 0.5 * type overlap +
0.5 * feature overlap (overlap = |A&B| / |A union B|);
score 0 when the feature overlap is under 0.25 (types alone matched noise: m_abs for a bit helper).

Usage (from the project root):
  python3 -I scripts/inline_helpers.py                 all helpers used by a non-exact function, best 3 Tribes inlines each
  python3 -I scripts/inline_helpers.py --all           also helpers whose callers are all exact or unknown
  python3 -I scripts/inline_helpers.py --file PATH     one recon file (also REV:path, read from the recon git, e.g. HEAD~1:program/code/x.cpp)
  python3 -I scripts/inline_helpers.py --min 0.5       score floor for a shown candidate (default 0.45)
Prints what it leaves out (helpers without a candidate above the floor, helpers with only exact callers).

Gate (4a row, 2026-12-01): on HEAD~1:program/code/simCameraWaypoint_p3.cpp it must rank TMat3F::set(QuatF,Point3F) first for
orientationMatrix and Point3F::interpolate first for lerpPoint (the two swaps of the 136th session).
GATE (2026-12-01, 137th): 2 of 2 OK (orientationMatrix -> TMat3F::set(QuatF,Point3F) 0.92; lerpPoint -> Point3F::interpolate 1.00);
the non-match splineAt scores 0.40, under the floor. Whole tree that day: 105 helpers, 8 shown; one strong pair, beamDist
(esBeamRenderImage_p18.cpp, caller already exact) = Tribes m_distf 1.00 (same statements: a name, no bytes); zero3, setOffset,
quatFromMat, beamNormalize pair only with near-misses (neg/lenSq/a ctor). Caller addresses come from `// 0xADDR` comments: a
helper whose callers show `?` has callers without one. Use it on a class run's DRAFT (--file) before variant rounds.
"""
import csv
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
RECON = os.path.join(ROOT, 'recon')
TRIBES_DIRS = [os.path.join(ROOT, 'tribes', 'darkstar', 'Ml', 'Inc'), os.path.join(ROOT, 'tribes', 'darkstar', 'Core', 'inc')]

KEYWORDS = set('''if else for while do return const static inline void int float double char unsigned signed long short bool
true false this sizeof new delete struct class enum switch case default break continue operator typedef virtual friend
public private protected Bool Int32 UInt32 Int16 UInt16 Int8 UInt8 RealF RealD BYTE DWORD WORD'''.split())
TYPEFOLD = {'RealF': 'float', 'RealD': 'double', 'Int32': 'int', 'UInt32': 'unsigned', 'Bool': 'bool', 'F32': 'float'}

ID = re.compile(r'[A-Za-z_]\w*')


def strip_comments(s):
    s = re.sub(r'/\*.*?\*/', ' ', s, flags=re.S)
    s = re.sub(r'//[^\n]*', ' ', s)
    s = re.sub(r'"(\\.|[^"\\])*"', '""', s)
    return s


def match_brace(s, i):
    """s[i] == '{'; index after the matching '}'."""
    d = 0
    for j in range(i, len(s)):
        if s[j] == '{':
            d += 1
        elif s[j] == '}':
            d -= 1
            if d == 0:
                return j + 1
    return len(s)


def parse_params(ps):
    """list of (type, name) from a parameter list text."""
    out = []
    ps = ps.strip()
    if not ps or ps == 'void':
        return out
    for p in ps.split(','):
        p = p.split('=')[0]
        ids = [t for t in ID.findall(p) if t not in ('const', 'volatile', 'struct', 'class', 'unsigned', 'signed')]
        if not ids:
            continue
        name = ids[-1] if len(ids) >= 2 else ''
        typ = ids[0] if len(ids) >= 2 else ids[0]
        out.append((TYPEFOLD.get(typ, typ), name))
    return out


def features(body, params, member_fn=False):
    """feature set of a body: members after . / ->, calls, other names not params/locals, numbers."""
    pnames = {n for _, n in params if n}
    toks = re.findall(r'->|[A-Za-z_]\w*|\d+\.\d*f?|\.\d+f?|\d+f?|\S', body)
    locals_ = set()
    # locals: `Type name =` / `Type name;`
    for m in re.finditer(r'\b([A-Za-z_]\w*)\s+([A-Za-z_]\w*)\s*(=|;|\()', body):
        if m.group(1) not in ('return', 'else', 'delete', 'new'):
            locals_.add(m.group(2))
    feats = set()
    for i, t in enumerate(toks):
        prev = toks[i - 1] if i else ''
        if re.match(r'\d|\.\d', t):
            v = t.rstrip('f')
            try:
                feats.add('#%g' % float(v))
            except ValueError:
                pass
            continue
        if not ID.fullmatch(t) or t in KEYWORDS:
            continue
        if prev in ('.', '->'):
            feats.add(t)
        elif t in pnames or t in locals_:
            continue
        else:
            feats.add(t)
    return feats


def helpers_in(text, path):
    """static inline helpers (free functions) of a recon file: name, params, body, start offset."""
    s = strip_comments(text)
    out = []
    for m in re.finditer(r'\bstatic\s+inline\s+([\w:<>\s\*&]+?)\b([A-Za-z_]\w*)\s*\(([^()]*)\)\s*(const\s*)?\{', s):
        b0 = m.end() - 1
        b1 = match_brace(s, b0)
        out.append({'name': m.group(2), 'params': parse_params(m.group(3)), 'body': s[b0 + 1:b1 - 1], 'file': path,
                    'line': s.count('\n', 0, m.start()) + 1})
    return out


def tribes_inlines():
    """Tribes inlines: qualified name, class, params, body."""
    out = []
    pat = re.compile(r'\binline\s+(?:DLLAPI\s+)?([\w:<>\s\*&]+?)\s*\b(?:([A-Za-z_]\w*)\s*::\s*)?(~?[A-Za-z_]\w*|operator\s*\S+?)\s*\(([^()]*)\)\s*(const\s*)?\{')
    for d in TRIBES_DIRS:
        if not os.path.isdir(d):
            continue
        for fn in sorted(os.listdir(d)):
            if not fn.lower().endswith('.h'):
                continue
            p = os.path.join(d, fn)
            with open(p, encoding='latin-1') as f:
                s = strip_comments(f.read())
            for m in pat.finditer(s):
                b0 = m.end() - 1
                b1 = match_brace(s, b0)
                cls = m.group(2) or ''
                params = parse_params(m.group(4))
                out.append({'cls': cls, 'name': m.group(3), 'params': params, 'body': s[b0 + 1:b1 - 1],
                            'where': '%s:%d' % (os.path.relpath(p, ROOT), s.count('\n', 0, m.start()) + 1)})
    by_name = {}
    for t in out:
        by_name.setdefault(t['name'], []).append(t)
    for t in out:
        f = features(t['body'], t['params'], True)
        # one level of called Tribes inlines (same name; prefer the same class or a base mentioned as Class::name)
        for m in re.finditer(r'(?:([A-Za-z_]\w*)\s*::\s*)?([A-Za-z_]\w*)\s*\(', t['body']):
            q, n = m.group(1), m.group(2)
            for c in by_name.get(n, []):
                if c is t:
                    continue
                if q and c['cls'] != q:
                    continue
                if not q and c['cls'] not in (t['cls'], ''):
                    continue
                f |= features(c['body'], c['params'], True)
        t['feats'] = f
        t['types'] = [ty for ty, _ in t['params']] + ([t['cls']] if t['cls'] else [])
    return out


def overlap(a, b):
    a, b = set(a), set(b)
    if not a and not b:
        return 0.0
    return len(a & b) / len(a | b)


def type_overlap(ha, tb):
    """multiset overlap of parameter types (the helper's out parameter stands for `this`)."""
    a, b = list(ha), list(tb)
    common = 0
    for x in a:
        if x in b:
            b.remove(x)
            common += 1
    n = max(len(ha), len(tb))
    return common / n if n else 0.0


def load_status():
    st = {}
    p = os.path.join(ROOT, 'tables', 'match_status.csv')
    with open(p, newline='') as f:
        for r in csv.DictReader(f):
            try:
                st[int(r['addr'], 16)] = (r['status'], r.get('byte_match') or '')
            except ValueError:
                pass
    return st


def callers(text, name):
    """(retail addr or None, function head) for each use of `name(` in text, by the last `// 0xADDR` comment and the last
    column-0 function head above it."""
    lines = text.split('\n')
    out = []
    head, addr = None, None
    for ln in lines:
        m = re.match(r'//\s*(0x[0-9a-fA-F]{6})\b', ln)
        if m:
            addr = int(m.group(1), 16)
        if re.match(r'[A-Za-z_][\w:<>\*&\s]*\b[\w:~]+\s*\(.*\)\s*(const)?\s*$', ln) and not ln.startswith(('static inline', 'inline', 'extern', '#')):
            head = ln.strip()
        if re.search(r'\b%s\s*\(' % re.escape(name), ln) and not re.match(r'\s*(static\s+)?inline\b', ln):
            out.append((addr, head))
    return out


def read_source(spec):
    if ':' in spec and not os.path.exists(spec):
        r = subprocess.run(['git', '-C', RECON, 'show', spec], capture_output=True, text=True, encoding='latin-1')
        if r.returncode:
            sys.exit('git show %s failed: %s' % (spec, r.stderr.strip()))
        return r.stdout
    with open(spec, encoding='latin-1') as f:
        return f.read()


def main():
    args = sys.argv[1:]
    show_all = '--all' in args
    floor = 0.45
    if '--min' in args:
        floor = float(args[args.index('--min') + 1])
    files = []
    if '--file' in args:
        files = [args[args.index('--file') + 1]]
    else:
        for dp, _, fns in os.walk(RECON):
            if '/.git' in dp or '/twins' in dp:
                continue
            for fn in fns:
                if fn.endswith(('.cpp', '.h')):
                    files.append(os.path.join(dp, fn))
    texts = {f: read_source(f) for f in files}
    # the callers of a header helper live in other files: search every .cpp (or the single file)
    cpp_texts = texts if '--file' in args else {f: t for f, t in texts.items() if f.endswith('.cpp')}
    status = load_status()
    tri = tribes_inlines()
    helpers = []
    for f, t in texts.items():
        helpers.extend(helpers_in(t, f))
    shown = left_exact = left_nocand = left_unused = left_dup = 0
    seen = {}
    gate = {}
    for h in sorted(helpers, key=lambda x: (x['file'], x['line'])):
        uses = []
        for f, t in cpp_texts.items():
            if f.endswith('.h') and f != h['file']:
                continue
            if f != h['file'] and h['file'].endswith('.cpp'):
                continue
            for addr, head in callers(t, h['name']):
                s = status.get(addr, ('?', ''))
                uses.append((addr, s[0], s[1], os.path.basename(f)))
        nonexact = [u for u in uses if u[1] not in ('matching',)]
        hf = features(h['body'], h['params'])
        htypes = [ty for ty, _ in h['params']]
        cands = []
        for c in tri:
            fo = overlap(hf, c['feats'])
            sc = 0.5 * type_overlap(htypes, c['types']) + 0.5 * fo if fo >= 0.25 else 0.0
            cands.append((sc, c))
        cands.sort(key=lambda x: -x[0])
        top = [x for x in cands[:3] if x[0] >= floor]
        gate[h['name']] = cands[0][1] if cands else None
        if not show_all and uses and not nonexact:
            left_exact += 1
            continue
        if not show_all and not uses:
            left_unused += 1
            continue
        key = (h['name'], re.sub(r'\s+', '', h['body']))
        if key in seen:
            seen[key].append(h['file'])
            left_dup += 1
            continue
        seen[key] = [h['file']]
        if not top:
            left_nocand += 1
            continue
        shown += 1
        rel = os.path.relpath(h['file'], ROOT) if os.path.isabs(h['file']) else h['file']
        sig = ', '.join(ty for ty, _ in h['params'])
        print('%s:%d  %s(%s)' % (rel, h['line'], h['name'], sig))
        us = ', '.join('%s %s%s' % ('0x%x' % a if a else '?', st, (' ' + bm) if bm else '') for a, st, bm, _ in uses[:6])
        print('   callers: %s%s' % (us or 'none found', ' ...' if len(uses) > 6 else ''))
        for sc, c in top:
            print('   %.2f  %s%s(%s)  %s' % (sc, c['cls'] + '::' if c['cls'] else '', c['name'],
                                          ', '.join(ty for ty, _ in c['params']), c['where']))
    print('-- %d helpers in %d files; shown %d; left out: %d with only exact callers (--all shows them), %d without a Tribes '
          'inline scoring >= %.2f, %d with no caller found (copies in partial files), %d same body as one shown'
          % (len(helpers), len(files), shown, left_exact, left_nocand, floor, left_unused, left_dup))
    if '--file' in args:
        for n, want in (('orientationMatrix', ('TMat3F', 'set', 'QuatF')), ('lerpPoint', ('Point3F', 'interpolate', None))):
            if n in gate and gate[n]:
                c = gate[n]
                ok = c['cls'] == want[0] and c['name'] == want[1] and (want[2] is None or want[2] in [t for t, _ in c['params']])
                print('GATE %s -> %s::%s(%s): %s' % (n, c['cls'], c['name'], ', '.join(t for t, _ in c['params']), 'OK' if ok else 'MISS'))


if __name__ == '__main__':
    main()
