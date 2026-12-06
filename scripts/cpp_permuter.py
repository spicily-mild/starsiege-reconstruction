#!/usr/bin/env python3
"""C++ permuter for BCC32 5.02 (2026-11-20): rewrites ONE function of a recon file with source-level passes that decided earlier
matches (BORLAND_QUIRKS C20-C39) and keeps the variants that bring the compiled function closer to retail. Modelled on the idea of
decomp-permuter (github.com/simonlindholm/decomp-permuter: weighted randomization passes, a diff score, keep the best), which itself
only parses C and targets MIPS/PPC/ARM; here the passes are text rewrites that are safe on C++ member functions.

usage (repo root): .venv/bin/python -I scripts/cpp_permuter.py FILE FUNC SYMBOL ADDR [--depth N] [--beam K] [--max M] [--out DIR]
  FILE    recon source, e.g. recon/program/code/Weapon_p1.cpp (never modified: variants are compiled from work/perm/)
  FUNC    text that starts the function's definition line, e.g. "WeaponArray::applyList("
  SYMBOL  mangled-name substring for funcdiff, e.g. "@WeaponArray@applyList$"
  ADDR    retail address, e.g. 0x495794
  --depth N  rounds of the beam search (default 3)      --beam K  variants kept per round (default 3)
  --max M    candidates compiled per round at most (default 120)   --out DIR  where the best variant and the log go
             (default recon/notes/permuter/<SYMBOL-ish>_<addr>/; private, as recon/ is)
Score per variant (higher is better): (exact, same size, funcdiff -S similarity, raw similarity). A variant counts as better only
if the score rises; the log lists every pass that improved, so a human reads WHAT changed (the permuter's own advice: pick out the
sensible changes; random improvements can be accidents).
Passes (decomp-permuter names in brackets; since 2026-11-22 also if_switch/switch_if, name_cond, split_init, ref_local/value_local,
ctor_fields/fields_ctor): split_and / join_if [perm_condition, perm_ins_block], swap_cmp [perm_commutative,
perm_inequalities], not_form, swap_decls [perm_reorder_decls], hoist_decl / sink_decl [perm_var_cond_block], inline_var [perm_remove_var],
reverse_if [perm_reverse_cond], chain_assign / split_chain [perm_chain_assignment], compound [perm_compound_assignment], incr_form,
for_init.
GATE (2026-11-20, two rounds): 4 of 4 planted reversions of known matches recovered to the original score: Tank::tick `&&` -> nested if
(split_and, exact again, 1 round), WeaponArray::applyList branches swapped (reverse_if) and named `server` local (inline_var), Herc::initialize
five-way chain split (chain_assign x4 after the round-2 fix that extends a chain). Plants and logs: work/perm_gate/ (run.sh), HARNESS.md.
GATE 2 (2026-11-22, five new passes, one planted reversion each in a swapped exact function, one round; script and logs
recon/notes/permuter/gate_2026-11-22/): if_switch (Tank::read: `if (v == 1) {}` -> the one-case switch) EXACT by if_switch, -S 98.2 ->
100; name_cond (StaticShape::packUpdate: the bool local animFlag inlined) EXACT by name_cond, 98.9 -> 100; split_init (Tank::getEyeTransform:
`TMat3F node = ...` joined) EXACT, but by hoist_decl (split_init's own output is the original text, checked without compiling);
value_local (Vehicle::aiUpdateAim: by-value TMat3F made a const reference) EXACT by value_local, 78.9 -> 100; fields_ctor (Tank::aimStep:
EulerF ctor written as three field stores) EXACT by fields_ctor, 97.8 -> 100. (Round 1 of those two read 87.7/57.8 even unmodified:
calibrate.retail_sizes() took retail extents from the early analysis, which ran into the next function; fixed the same day.) name_cond never moves an expression with a call (side effects); like every pass, apply
only sensible changes.
Cost: compile time only (no agent); a 3-round search of one function is 50-200 compiles, several minutes.
2026-12-06: a candidate whose bcc32 call times out (300 s; it happened beside a full check) is skipped and counted, no longer a
traceback that ends the run; the last line counts the candidates left out by reason, each round says how many candidates --max cut;
when the unchanged file fails, the message says which of the three it was, with the compiler's first errors. Gate (one round,
scripts/probes/permuter_timeout_gate.py): a planted timeout on the 2nd and the 5th compile: the run ends with its `best:` line and
`bcc32 timeout 2`; a planted timeout on the first compile only: one retry, then the run goes on.
"""
import os, re, sys, subprocess, itertools, shutil, hashlib
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); sys.path.insert(0, ROOT + '/scripts')
import calibrate as c

# ------------------------------------------------------------------ function extraction
def find_body(src, func):
    """The definition of FUNC: an occurrence whose parameter list is followed by `{` (optionally after `const`)."""
    i = src.find(func)
    while i != -1:
        p = src.index('(', i + len(func) - 1) if func.endswith('(') else src.find('(', i)
        q = _close_paren(src, p)
        m = re.match(r'\s*(const\s*)?\{', src[q:]) if q > 0 else None
        if m:
            b = q + m.end() - 1; d = 0
            for k in range(b, len(src)):
                if src[k] == '{': d += 1
                elif src[k] == '}':
                    d -= 1
                    if d == 0: return b, k + 1
        i = src.find(func, i + 1)
    sys.exit('definition of %r not found' % func)

# ------------------------------------------------------------------ passes: each yields (name, new_body)
ID = r'[A-Za-z_]\w*(?:(?:->|\.)[A-Za-z_]\w*|\[[^\[\]]*\]|\(\))*'
def _close_paren(s, k):                      # index after the ')' matching s[k] == '('
    d = 0
    for j in range(k, len(s)):
        if s[j] == '(': d += 1
        elif s[j] == ')':
            d -= 1
            if d == 0: return j + 1
    return -1
def _top_and(cond):                          # split a condition at its top-level && (no || at top level)
    d = 0; parts = []; last = 0
    for j, ch in enumerate(cond):
        if ch == '(': d += 1
        elif ch == ')': d -= 1
        elif d == 0 and cond.startswith('||', j): return None
        elif d == 0 and cond.startswith('&&', j): parts.append(cond[last:j].strip()); last = j + 2
    parts.append(cond[last:].strip())
    return parts if len(parts) > 1 else None
def _stmt_end(s, k):                         # end of the statement starting at k (a {...} block or up to ';' at depth 0)
    while k < len(s) and s[k] in ' \t\r\n': k += 1
    if k < len(s) and s[k] == '{':
        d = 0
        for j in range(k, len(s)):
            if s[j] == '{': d += 1
            elif s[j] == '}':
                d -= 1
                if d == 0: return j + 1
    if s.startswith('if', k) and re.match(r'if\s*\(', s[k:]):
        p = _close_paren(s, s.index('(', k)); e = _stmt_end(s, p)
        m = re.match(r'\s*else\b', s[e:])
        return _stmt_end(s, e + m.end()) if m else e
    d = 0
    for j in range(k, len(s)):
        if s[j] in '([': d += 1
        elif s[j] in ')]': d -= 1
        elif s[j] == ';' and d == 0: return j + 1
    return -1
def p_split_and(b):
    for m in re.finditer(r'\bif\s*\(', b):
        p0 = m.end() - 1; p1 = _close_paren(b, p0)
        parts = _top_and(b[p0 + 1:p1 - 1])
        if not parts: continue
        e = _stmt_end(b, p1)
        if e < 0 or re.match(r'\s*else\b', b[e:]): continue
        for cut in range(1, len(parts)):
            yield 'split_and', b[:m.start()] + 'if (%s) if (%s)' % (' && '.join(parts[:cut]), ' && '.join(parts[cut:])) + b[p1:]
def p_join_if(b):
    for m in re.finditer(r'\bif\s*\(', b):
        p0 = m.end() - 1; p1 = _close_paren(b, p0)
        m2 = re.match(r'\s*if\s*\(', b[p1:])
        if not m2: continue
        q0 = p1 + m2.end() - 1; q1 = _close_paren(b, q0)
        e = _stmt_end(b, q1); e0 = _stmt_end(b, p1)
        if e != e0 or re.match(r'\s*else\b', b[e:]): continue
        yield 'join_if', b[:m.start()] + 'if (%s && %s)' % (b[p0 + 1:p1 - 1], b[q0 + 1:q1 - 1]) + b[q1:]
SWAP = {'==': '==', '!=': '!=', '<': '>', '>': '<', '<=': '>=', '>=': '<='}
def p_swap_cmp(b):
    for m in re.finditer(r'(?<![\w\]\)])(%s)\s*(==|!=|<=|>=|<(?![<=])|>(?![>=]))\s*(%s|-?\d+(?:\.\d*)?f?)(?![\w\(\[.])' % (ID, ID), b):
        if m.group(1) in ('return', 'else'): continue
        yield 'swap_cmp', b[:m.start()] + '%s %s %s' % (m.group(3), SWAP[m.group(2)], m.group(1)) + b[m.end():]
def p_not_form(b):
    for m in re.finditer(r'\(\s*!\s*(%s)\s*\)' % ID, b):
        yield 'not_form', b[:m.start()] + '(%s == 0)' % m.group(1) + b[m.end():]
    for m in re.finditer(r'\(\s*(%s)\s*==\s*(?:0|NULL)\s*\)' % ID, b):
        yield 'not_form', b[:m.start()] + '(!%s)' % m.group(1) + b[m.end():]
    for m in re.finditer(r'\bif\s*\(\s*(%s)\s*\)' % ID, b):
        yield 'not_form', b[:m.start()] + 'if (%s != 0)' % m.group(1) + b[m.end():]
DECL = re.compile(r'^([ \t]+)((?:const\s+|unsigned\s+|struct\s+)*[A-Za-z_][\w:<>]*\s*[\*&]?\s+[\*&]?)([A-Za-z_]\w*)(\s*(?:=\s*([^;]+))?;)[ \t]*$', re.M)
KW = {'return', 'delete', 'goto', 'else', 'case', 'new', 'throw'}
def _decls(b): return [m for m in DECL.finditer(b) if m.group(2).split()[0] not in KW]
def p_swap_decls(b):
    ds = _decls(b)
    for x, y in zip(ds, ds[1:]):
        if b[x.end():y.start()].strip() == '' and x.group(1) == y.group(1):
            yield 'swap_decls', b[:x.start()] + b[y.start():y.end()] + '\n' + b[x.start():x.end()] + b[y.end():]
def p_hoist_sink(b):
    top = re.match(r'\{[ \t]*\n', b)
    if not top: return
    ind = '   '
    for m in _decls(b):
        if m.start() <= top.end() + 2: continue
        typ, name, init = m.group(2).rstrip(), m.group(3), m.group(5)
        rest = b[:m.start()] + (m.group(1) + '%s = %s;' % (name, init.strip()) if init else '') + b[m.end():]
        if not init: rest = b[:m.start()] + b[m.end() + 1:]
        yield 'hoist_decl', rest[:top.end()] + ind + '%s %s;\n' % (typ, name) + rest[top.end():]
    for m in _decls(b):                       # sink: a top-level `T x;` without initialiser to its first plain assignment `x = e;`
        if m.group(5) is not None: continue
        name = m.group(3); a = re.search(r'^([ \t]+)%s\s*=\s*([^;=][^;]*);' % re.escape(name), b[m.end():], re.M)
        if not a: continue
        s0 = m.end() + a.start(); s1 = m.end() + a.end()
        nb = b[:s0] + a.group(1) + '%s %s = %s;' % (m.group(2).rstrip(), name, a.group(2).strip()) + b[s1:]
        yield 'sink_decl', nb[:m.start()] + nb[m.end() + 1:]
def p_inline_var(b):
    for m in _decls(b):
        if not m.group(5): continue
        name = m.group(3); after = b[m.end():]
        uses = list(re.finditer(r'(?<![\w.>])%s(?!\w)' % re.escape(name), after))
        if len(uses) != 1: continue
        u = uses[0]
        if re.match(r'\s*(=|\+\+|--|\+=|-=)', after[u.end():]) or after[u.start() - 1:u.start()] == '&': continue
        yield 'inline_var', b[:m.start()] + after[:u.start()] + '(%s)' % m.group(5).strip() + after[u.end():]
def _negate(cond):
    cond = cond.strip()
    m = re.fullmatch(r'!\s*(%s)' % ID, cond)
    if m: return m.group(1)
    for a, nb in (('==', '!='), ('!=', '=='), ('<=', '>'), ('>=', '<'), ('<', '>='), ('>', '<=')):
        mm = re.fullmatch(r'(%s)\s*%s\s*(%s|-?\d+)' % (ID, re.escape(a), ID), cond)
        if mm: return '%s %s %s' % (mm.group(1), nb, mm.group(2))
    return '!(%s)' % cond
def p_reverse_if(b):
    for m in re.finditer(r'\bif\s*\(', b):
        p0 = m.end() - 1; p1 = _close_paren(b, p0); e1 = _stmt_end(b, p1)
        me = re.match(r'\s*else\b', b[e1:])
        if e1 < 0 or not me: continue
        s2 = e1 + me.end(); e2 = _stmt_end(b, s2)
        if re.match(r'\s*if\b', b[s2:]): continue        # else-if chains: leave
        then, els = b[p1:e1].strip(), b[s2:e2].strip()
        yield 'reverse_if', b[:m.start()] + 'if (%s)\n%s\nelse\n%s' % (_negate(b[p0 + 1:p1 - 1]), els, then) + b[e2:]
def p_chain(b):                              # round 2 (gate, 2026-11-20): also extend an existing chain, at either end
    asg = re.compile(r'^([ \t]+)((?:%s\s*=\s*)+)([^;=]+);' % ID, re.M)
    lines = list(asg.finditer(b))
    for x, y in zip(lines, lines[1:]):
        if b[x.end():y.start()].strip() or x.group(1) != y.group(1) or x.group(3).strip() != y.group(3).strip(): continue
        lx, ly = x.group(2), y.group(2)
        for joined in (lx + ly, ly + lx):
            yield 'chain_assign', b[:x.start()] + x.group(1) + joined + x.group(3).strip() + ';' + b[y.end():]
    for m in re.finditer(r'^([ \t]+)(%s)\s*=\s*((?:%s\s*=\s*)+)([^;=]+);' % (ID, ID), b, re.M):
        yield 'split_chain', b[:m.start()] + '%s%s%s;\n%s%s = %s;' % (m.group(1), m.group(3), m.group(4).strip(), m.group(1), m.group(2), m.group(4).strip()) + b[m.end():]
def p_compound(b):
    for m in re.finditer(r'(%s)\s*=\s*\1\s*([+\-*/|&^])\s*([^;]+);' % ID, b):
        yield 'compound', b[:m.start()] + '%s %s= %s;' % (m.group(1), m.group(2), m.group(3).strip()) + b[m.end():]
    for m in re.finditer(r'(%s)\s*([+\-*/|&^])=\s*([^;]+);' % ID, b):
        yield 'compound', b[:m.start()] + '%s = %s %s %s;' % (m.group(1), m.group(1), m.group(2), m.group(3).strip()) + b[m.end():]
def p_incr(b):
    for m in re.finditer(r'(?<![\w+])(%s)\+\+(?!\+)' % ID, b): yield 'incr_form', b[:m.start()] + '++' + m.group(1) + b[m.end():]
    for m in re.finditer(r'\+\+(%s)' % ID, b): yield 'incr_form', b[:m.start()] + m.group(1) + '++' + b[m.end():]
def p_for_init(b):
    for m in re.finditer(r'^([ \t]+)(int|unsigned int|UInt32|Int32)\s+(\w+)\s*=\s*([^;]+);\s*\n\1for\s*\(\s*;', b, re.M):
        yield 'for_init', b[:m.start()] + '%sfor (%s %s = %s;' % (m.group(1), m.group(2), m.group(3), m.group(4).strip()) + b[m.end():]
    for m in re.finditer(r'^([ \t]+)for\s*\(\s*(int|unsigned int|UInt32|Int32)\s+(\w+)\s*=\s*([^;]+);', b, re.M):
        yield 'for_init', b[:m.start()] + '%s%s %s = %s;\n%sfor (;' % (m.group(1), m.group(2), m.group(3), m.group(4).strip(), m.group(1)) + b[m.end():]
# ---- passes added 2026-11-22 (cheap-list multiplier: the forms that decided matches on 2026-11-20/21, BORLAND_QUIRKS C34-C50)
def _args(s):                                # split at top-level commas
    d = 0; out = []; last = 0
    for j, ch in enumerate(s):
        if ch in '([': d += 1
        elif ch in ')]': d -= 1
        elif ch == ',' and d == 0: out.append(s[last:j].strip()); last = j + 1
    out.append(s[last:].strip()); return out
def p_if_switch(b):                          # `if (v == K) S` <-> `switch (v) { case K: S break; }` (Tank::read, C40: dec al vs cmp al,1)
    for m in re.finditer(r'\bif\s*\(\s*(%s)\s*==\s*(-?\d+|0x[0-9a-fA-F]+)\s*\)' % ID, b):
        e = _stmt_end(b, m.end())
        if e < 0 or re.match(r'\s*else\b', b[e:]): continue
        body = b[m.end():e].strip()
        if body.startswith('{'): body = body[1:-1].strip()
        ind = re.search(r'[^\n]*$', b[:m.start()]).group(0)
        inner = (body + ' ' if body else '')
        yield 'if_switch', b[:m.start()] + 'switch (%s)\n%s{\n%scase %s:\n%s   %sbreak;\n%s}' % (m.group(1), ind, ind, m.group(2), ind, inner, ind) + b[e:]
    for m in re.finditer(r'\bswitch\s*\(\s*(%s)\s*\)\s*\{\s*case\s+(-?\d+|0x[0-9a-fA-F]+)\s*:\s*((?:(?!\bcase\b|\bdefault\b)[^{}])*?)\bbreak\s*;\s*\}' % ID, b):
        body = m.group(3).strip()
        yield 'switch_if', b[:m.start()] + 'if (%s == %s)\n   {\n   %s\n   }' % (m.group(1), m.group(2), body) + b[m.end():]
def p_name_cond(b):                          # a condition or bool argument held in a `bool` local (C34/C36/C41: setne/and/test forms)
    top = re.match(r'\{[ \t]*\n', b)
    if not top: return
    lead = top.end(); k = lead; spots = {lead}
    for dm in _decls(b):                     # the leading declarations: the new local may go before, between or after them
        if dm.start() != k: break
        k = dm.end() + 1; spots.add(k)
    spots = sorted(spots)
    n = 0
    for m in re.finditer(r'\b(if|writeFlag)\s*\(', b):
        p0 = m.end() - 1; p1 = _close_paren(b, p0); e = b[p0 + 1:p1 - 1].strip()
        if not e or re.fullmatch(ID, e) or '=' not in e and '&' not in e and '<' not in e and '>' not in e: continue
        if re.search(r'[A-Za-z_]\w*\s*\(', e): continue        # no calls: moving one would change the order of side effects
        n += 1; v = '_pc%d' % n
        nb = b[:p0 + 1] + v + b[p1 - 1:]
        line0 = b.rfind('\n', 0, m.start()) + 1; ind = re.match(r'[ \t]*', b[line0:]).group(0)
        yield 'name_cond', nb[:line0] + '%sbool %s = %s;\n' % (ind, v, e) + nb[line0:]
        for sp in spots:
            yield 'name_cond', nb[:sp] + '   bool %s = %s;\n' % (v, e) + nb[sp:]
def p_split_init(b):                         # `T a = b;` -> `T a; a = b;` in place (C37; getEyeTransform's TMat3F node)
    for m in _decls(b):
        if not m.group(5): continue
        yield 'split_init', b[:m.start()] + '%s%s%s;\n%s%s = %s;' % (m.group(1), m.group(2), m.group(3), m.group(1), m.group(3), m.group(5).strip()) + b[m.end():]
REFT = r'(?:TMat3F|RMat3F|Point3F|Point2F|Point2I|EulerF|Box3F|Box2I|ColorF|BitSet32)'
def p_ref_local(b):                          # a by-value class local <-> a const reference (C37)
    for m in re.finditer(r'^([ \t]+)(%s)\s+(%s)\s*=\s*([^;]+);' % (REFT, ID), b, re.M):
        yield 'ref_local', b[:m.start()] + '%sconst %s &%s = %s;' % (m.group(1), m.group(2), m.group(3), m.group(4).strip()) + b[m.end():]
    for m in re.finditer(r'^([ \t]+)const\s+(%s)\s*&\s*(%s)\s*=\s*([^;]+);' % (REFT, ID), b, re.M):
        yield 'value_local', b[:m.start()] + '%s%s %s = %s;' % (m.group(1), m.group(2), m.group(3), m.group(4).strip()) + b[m.end():]
FIELDS = {'Point3F': 'xyz', 'EulerF': 'xyz', 'Point3I': 'xyz', 'Point2F': 'xy', 'Point2I': 'xy'}
def p_ctor_fields(b):                        # `T e(x, y, z);` <-> `T e; e.x = x; e.y = y; e.z = z;` (C42/C50)
    for m in re.finditer(r'^([ \t]+)(%s)\s+(%s)\s*\(([^;]*)\);' % ('|'.join(FIELDS), ID), b, re.M):
        a = _args(m.group(4)); f = FIELDS[m.group(2)]
        if len(a) != len(f): continue
        ind = m.group(1)
        yield 'ctor_fields', b[:m.start()] + '%s%s %s;\n' % (ind, m.group(2), m.group(3)) + '\n'.join('%s%s.%s = %s;' % (ind, m.group(3), c, x) for c, x in zip(f, a)) + b[m.end():]
    for m in re.finditer(r'^([ \t]+)(%s)\s+(%s)\s*;[ \t]*\n' % ('|'.join(FIELDS), ID), b, re.M):
        f = FIELDS[m.group(2)]; v = m.group(3)
        rx = ''.join(r'[ \t]*%s\.%s\s*=\s*([^;]+);[ \t]*\n' % (re.escape(v), c) for c in f)
        mm = re.match(rx, b[m.end():])
        if not mm: continue
        yield 'fields_ctor', b[:m.start()] + '%s%s %s(%s);\n' % (m.group(1), m.group(2), v, ', '.join(x.strip() for x in mm.groups())) + b[m.end() + mm.end():]
PASSES = [p_split_and, p_join_if, p_swap_cmp, p_not_form, p_swap_decls, p_hoist_sink, p_inline_var, p_reverse_if, p_chain, p_compound, p_incr, p_for_init,
          p_if_switch, p_name_cond, p_split_init, p_ref_local, p_ctor_fields]

# ------------------------------------------------------------------ compile + score
SKIP = {'bcc32 timeout': 0, 'compile error': 0, 'no symbol': 0}   # candidates left out, by reason (2026-12-06)
def score(src_text, path, sym, addr, scratch):
    lib = os.path.basename(os.path.dirname(os.path.dirname(path)))
    d = os.path.join(scratch, lib, 'code'); os.makedirs(d, exist_ok=True)
    vp = os.path.join(d, os.path.basename(path)); open(vp, 'w', encoding='latin-1').write(src_text)
    inc = os.path.relpath(os.path.dirname(os.path.abspath(path)), os.path.dirname(d))
    try: obj = c.compile_at(vp, os.path.join(scratch, 'out'), c.BASE + ' -I' + inc)
    except subprocess.TimeoutExpired: SKIP['bcc32 timeout'] += 1; return None     # was a traceback that ended the whole run (189th)
    if not obj: SKIP['compile error'] += 1; return None
    out = []
    for f in ([], ['-S']):
        r = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/funcdiff.py', obj, sym, addr] + f, capture_output=True, text=True).stdout
        m = re.search(r'compiled (\d+) B.*?retail \S+, (\d+) B.*?similarity ([\d.]+)%', r)
        if not m: SKIP['no symbol'] += 1; return None
        out.append((int(m.group(1)), int(m.group(2)), float(m.group(3)), 'identical after normalisation' in r))
    (cs, rs, raw, _), (_, _, ss, ident) = out
    exact = raw == 100.0 and cs == rs
    return (exact, cs == rs, ss if not ident else 100.0, raw)

def main():
    a = [x for x in sys.argv[1:]]
    opt = lambda k, dflt: (a.pop(a.index(k) + 1), a.remove(k))[0] if k in a else dflt
    depth, beam, mx = int(opt('--depth', 3)), int(opt('--beam', 3)), int(opt('--max', 120)); outd = opt('--out', None)
    if len(a) != 4: sys.exit(__doc__)
    path, func, sym, addr = a
    src = open(path, encoding='latin-1').read(); b0, b1 = find_body(src, func)
    tag = re.sub(r'\W', '_', sym)[:40] + '_' + addr
    outd = outd or os.path.join(ROOT, 'recon/notes/permuter', tag); os.makedirs(outd, exist_ok=True)
    scratch = os.path.join(ROOT, 'work/perm', tag); shutil.rmtree(scratch, ignore_errors=True)
    log = open(os.path.join(outd, 'log.txt'), 'w')
    def say(s): print(s, flush=True); log.write(s + '\n'); log.flush()
    base = score(src, path, sym, addr, scratch)
    if base is None and SKIP['bcc32 timeout']:
        say('the unchanged file: bcc32 timed out (another build beside this one?); one more try'); SKIP['bcc32 timeout'] = 0
        base = score(src, path, sym, addr, scratch)
    if base is None:                         # say WHICH of the three it was, with the compiler's first errors (2026-12-06)
        why = [k for k, v in SKIP.items() if v] or ['?']
        lg = os.path.join(scratch, 'out', os.path.basename(path).rsplit('.', 1)[0] + '.log')
        err = [l for l in (open(lg, errors='replace').read().splitlines() if os.path.exists(lg) else []) if re.search(r'Error|Fatal', l)][:5]
        sys.exit('the unchanged file: %s (was it edited while this ran? symbol %r)\n%s' % (why[0], sym, '\n'.join(err)))
    say('start %s: exact %s, same size %s, -S %.1f%%, raw %.1f%%' % (tag, *base))
    front = [(base, src[b0:b1], [])]; seen = {hashlib.md5(src[b0:b1].encode('latin-1')).hexdigest()}; best = front[0]
    for rnd in range(depth):
        cands = []
        for sc, body, hist in front:
            for p in PASSES:
                for name, nb in itertools.islice(p(body), 40):
                    h = hashlib.md5(nb.encode('latin-1')).hexdigest()
                    if h in seen: continue
                    seen.add(h); cands.append((name, nb, hist))
        say('round %d: %d candidates' % (rnd + 1, len(cands)))
        scored = []; sk0 = sum(SKIP.values())
        if len(cands) > mx: say('  not compiled this round (over --max %d): %d candidates' % (mx, len(cands) - mx))
        for name, nb, hist in cands[:mx]:
            s = score(src[:b0] + nb + src[b1:], path, sym, addr, scratch)
            if s is None: continue
            scored.append((s, nb, hist + [name]))
            if s > best[0]:
                best = scored[-1]; say('  better: %s  exact %s same size %s -S %.1f raw %.1f' % ('+'.join(hist + [name]), *s))
                open(os.path.join(outd, 'best.cpp.txt'), 'w', encoding='latin-1').write(nb)
            if s[0]: break
        if sum(SKIP.values()) > sk0: say('  left out this round: %d (totals: %s)' % (sum(SKIP.values()) - sk0, ', '.join('%s %d' % kv for kv in SKIP.items() if kv[1])))
        if best[0][0]: say('EXACT after %s' % '+'.join(best[2])); break
        scored.sort(key=lambda x: x[0], reverse=True)
        front = scored[:beam] or front
    say('best: %s -> exact %s same size %s -S %.1f raw %.1f (start -S %.1f raw %.1f); body in %s' % (
        '+'.join(best[2]) or '(none)', *best[0], base[2], base[3], os.path.join(outd, 'best.cpp.txt') if best[2] else '-'))
    say('candidates left out: %s' % (', '.join('%s %d' % kv for kv in SKIP.items()) ))

if __name__ == '__main__': main()
