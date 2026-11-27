#!/usr/bin/env python3
"""Names from Dynamix's June 1999 MSVC 5.0 debug build (data/tribes_initial_80988cf) proposed for retail
1.000's unnamed engine functions, by aligning each June object's function order with the retail function order.

usage (repo root):  python3 -I scripts/june_names_retail.py [--gate] [--write] [--obj WORD] [--show]
  (no option)  print the per-object and per-library summary of proposals
  --gate       leave-one-out gate over the anchors (precision / coverage per confidence tier)
  --write      write tables/msvc1999_names_retail.csv (only tiers whose measured precision is >= 90%)
  --obj WORD   restrict to June objects whose path holds WORD;  --show  print every gap of those objects

Order of the June functions: COFF symbol VALUE within the object's one non-COMDAT .text section. Measured on persist.obj (and
every object: the debug build has no /Gy) all out-of-line functions of the source file share one .text section, at increasing
offsets in source order; header inlines and template instances each sit in their own COMDAT .text section (flag 0x1000) and are
left out (Borland places its copies of those elsewhere). .debug$S order was not needed: the section offset IS the emission order.
The debug size of a function is the distance to the next symbol of the section.

Retail side: every function start of tables/function_names_retail.csv in address order (name = best_name, overridden by
tables/function_names_recon.csv), compared on the qualified name without arguments.

Method, per June object: candidate anchor pairs (june index, retail index) with the same name (also the June name without its
leading namespaces: retail 'Base::addField' = June 'Persistent::Base::addField'); the anchor chain is the longest chain increasing
in both (DP; a step may skip at most 3*june_gap+8 retail functions, so a chain stays in one file). Objects with fewer than 2 anchors
are skipped. Retail stand-in names (Class::vfunc_N, func_N, sub_X) count as unnamed; their class must agree with the June class
(`cls-ok`, else dropped). Between two consecutive anchors, J = the June functions, R = the retail functions:
  tier A  len(J) == len(R), every R unnamed, every J name absent from retail                       -> pair in order
  tier B  len(J) == len(R), some R named: the unnamed R paired with the J at the same position     -> pair in order
  tier C  named R of the gap and the J they name taken out, equal rest                              -> pair in order
  tier D  len(J) > len(R) <= 12 (June-only functions), all R unnamed: the ONE in-order choice of len(R) June functions whose every
          pair passes the argument check (none if two or none pass)
'Absent from retail' is checked in the whole exe for a qualified name, and within the object's retail span (+-40 functions) for a
name without '::' (statics and C functions recur in other files). Argument check: Borland __fastcall (this, then the first 3
integer/pointer arguments in eax/edx/ecx, the callee pops the rest with `ret N`) against the June signature: ok / bad / ? (float or
struct arguments, varargs, no ret found at the end). 'bad' is dropped. Confidence: A+ok 85, A+? 75, B+ok 70, C+ok 70, B+? 60,
C+? 60, D 60. MSVC trap measured on console.obj: static functions are emitted after their first caller (CMDConsole::CMDConsole
before the c_* commands it registers, Tribes source has them before it); Borland keeps source order. Only tier C and D are exposed
to that (a static moved across a named function); the gates below include such files.

GATE (2026-11-26, round 2 of 2; `--gate`; every inner anchor of every chain, names hidden, gap re-scored, compared):
  hidden 1 anchor   1988 names: predicted 1677 (84.4%), correct 1674 (99.8%); A 1650/1651, B 8/10, C 16/16
  hidden 2 in a row 3770 names: predicted 3257 (86.4%), correct 3250 (99.8%); A 3027/3030, B 177/181, C 46/46
  hidden 3 in a row 5352 names: predicted 4665 (87.2%), correct 4649 (99.7%); A 4145/4156, B 417/422, C 87/87
  D3/D4 (3 or 4 hidden, the middle one also taken out of retail = a simulated June-only function): D 159/164 (97.0%) and 162/165
  (98.2%); in that situation tier A falls to 18/24 and 29/41 (a June-only and a retail-only function in one gap look like an
  equal count): the real-data gates above are the measure for A, the simulation says why A is not 100%.
  Every tier pooled >= 90% (B pooled 425/434 = 97.9%; B+ok on single hides alone 4/6), so all tiers are written (confidence >= 60).
  Round 1 (tiers A/B only, no namespace suffix, no stand-in names) gave 4 proposals at the same precision.
Result 2026-11-26: 17 proposals (Core 9, Dgfx 8). What blocks the rest of the 659 June functions whose name is not in retail:
  objects with < 2 anchors 521 (glLoader 363: the June debug wrappers; Window proxies 41, Ml C forms of the .asm files 34, Terrain2
  14); more June than retail functions with no unique argument fit 42 (Glide hack* 13 vs 1); before the first / after the last
  anchor 38; retail gap empty 29 (June-only functions: added after 1.000 or inlined, e.g. GridBlock::buildCoverBitmap, a known one);
  12 retail functions named in another spelling (QuatF operators, anonymous namespace).
"""
import sys, os, csv, struct, collections, glob
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'scripts'))
import msvc1999 as M

BASE = os.path.join(ROOT, 'data', 'tribes_initial_80988cf')
EXE = os.path.join(ROOT, 'data', 'builds', 'Starsiege_1000_retail.exe')
OUT = os.path.join(ROOT, 'tables', 'msvc1999_names_retail.csv')

# ------------------------------------------------------------------ June side
def june_objects():
    res = []; seen = set()
    for f in sorted(glob.glob(BASE + '/**/obj/**/*.obj', recursive=True)) + sorted(glob.glob(BASE + '/**/*.obj', recursive=True)):
        rel = os.path.relpath(f, BASE).replace(os.sep, '/')
        if '3DMax' in rel: continue
        b = os.path.basename(rel).lower()
        if b in seen: continue                   # the same object twice (a loose copy beside obj/*/dMobj): first kept
        seen.add(b)
        r = M.parse_coff(open(f, 'rb').read())
        if r is None: continue
        secs, syms, _ = r
        main = {i + 1 for i, s in enumerate(secs) if s[0] == '.text' and not (s[3] & 0x1000)}
        fn = []
        for nm, val, sec, ty, cl in syms:
            if sec in main and cl in (2, 3) and (ty >> 4) == 2 and not nm.startswith(('.', '$')):
                fn.append((sec, val, nm))
        fn.sort()
        out = []
        for k, (sec, val, nm) in enumerate(fn):
            nxt = fn[k + 1][1] if k + 1 < len(fn) and fn[k + 1][0] == sec else secs[sec - 1][2]
            try:
                u = M.undecorate(nm) if nm.startswith('?') else None
            except Exception:
                u = None
            if u:
                q = (u['scope'] + '::' if u['scope'] else '') + u['name']
                params = u['params'] if u['params'] is not None else None
                member = bool(u['scope']) and not u['static'] and u['access'] != ''
                ell = bool(u.get('ellipsis'))
            else:
                q = nm.lstrip('_'); params = None; member = False; ell = False
            q = norm(q)
            if q.startswith('$') or q.startswith('`'): continue      # MSVC $E dynamic initializer / atexit thunks
            out.append(dict(name=q, dec=nm, size=nxt - val, params=params, member=member, ell=ell))
        if out: res.append((rel, out))
    return res

def lib_of(rel):
    p = rel.split('/')
    return p[1] if len(p) > 1 else p[0]

# ------------------------------------------------------------------ retail side
import re
PLACEHOLDER = re.compile(r'vfunc_\w*$|(^|::)func_\w+$|(^|::)sub_[0-9a-fA-F]+$|(^|::)unk\w*$')
def norm(n):
    """compare form of a name: no argument list, no MSVC anonymous namespace ('?%code\\file.cpp123::'), 'operator *=' -> 'operator*='."""
    n = (n or '').strip()
    if '(' in n and not n.endswith('operator()'): n = n[:n.index('(')]
    n = re.sub(r'\?%[^:]*::', '', n)
    n = re.sub(r'operator\s+(?=[^\w\s])', 'operator', n)
    return n

def placeholder_class(n):
    """'Persistent::Base::vfunc_3' -> 'Persistent::Base' (a stand-in name: the function counts as unnamed, its class is a check)."""
    if not n or not PLACEHOLDER.search(n): return None
    c = n.rsplit('::', 1)[0] if '::' in n else ''
    c = re.sub(r'::[A-Za-z_:]*$', '', c) if '::Persistent::' in c else c
    return c

def retail_funcs():
    rows = list(csv.DictReader(open(os.path.join(ROOT, 'tables', 'function_names_retail.csv'))))
    rec = {int(r['addr'], 16): r['name'] for r in csv.DictReader(open(os.path.join(ROOT, 'tables', 'function_names_recon.csv')))}
    F = []
    for r in rows:
        a = int(r['addr'], 16)
        n = norm(rec.get(a, r['best_name'])); pc = placeholder_class(n)
        F.append([a, int(r['size'] or 0), '' if pc is not None else n, n if pc is not None else None])
    F.sort()
    return F

class PE:
    def __init__(s, path):
        b = s.b = open(path, 'rb').read(); pe = struct.unpack_from('<I', b, 0x3c)[0]
        ns = struct.unpack_from('<H', b, pe + 6)[0]; opt = struct.unpack_from('<H', b, pe + 20)[0]
        s.base = struct.unpack_from('<I', b, pe + 52)[0]; s.secs = []
        for i in range(ns):
            o = pe + 24 + opt + i * 40; vs, va, rs, rp = struct.unpack_from('<IIII', b, o + 8)
            s.secs.append((s.base + va, max(vs, rs), rp))
    def read(s, a, n):
        for va, sz, rp in s.secs:
            if va <= a < va + sz: return s.b[rp + a - va: rp + a - va + n]
        return b''

def retail_ret(pe, a, size):
    """stack bytes popped by the last ret of the function, or None."""
    if size <= 0: return None
    b = pe.read(a, size)
    e = len(b)
    while e > 0 and b[e - 1] in (0x00, 0x90, 0xcc): e -= 1   # alignment padding (measured on anchors)
    if e >= 3 and b[e - 3] == 0xc2: return struct.unpack_from('<H', b, e - 2)[0]
    if e >= 1 and b[e - 1] == 0xc3: return 0
    return None

INTLIKE = ('*', '&', 'int', 'long', 'char', 'short', 'bool', 'enum ', 'unsigned', 'signed')
def expected_stack(j):
    """Borland __fastcall stack bytes for the June signature, or None when not computable."""
    if j['params'] is None or j['ell']: return None
    args = (['this*'] if j['member'] else []) + [p for p in j['params'] if p != 'void']
    regs = 3; st = 0
    for p in args:
        p = p.strip()
        if '*' in p or '&' in p or p.split()[-1] in ('int', 'long', 'char', 'short', 'bool') or p.startswith(('enum ', 'unsigned', 'signed')):
            if regs: regs -= 1
            else: st += 4
        elif p in ('float',): st += 4
        elif p in ('double',): st += 8
        else: return None
    return st

# ------------------------------------------------------------------ alignment
def chain(J, F, lo_hi, byname):
    """heaviest increasing chain of (j, i) name pairs."""
    cand = []
    for j, f in enumerate(J):
        for k in keys(f['name']):
            for i in byname.get(k, ()): cand.append((j, i))
    cand = sorted(set(cand))
    cand.sort()
    best = []; prev = []
    for k, (j, i) in enumerate(cand):
        b, p = 1, -1
        for m in range(k):
            jj, ii = cand[m]
            if jj < j and ii < i and i - ii <= 3 * (j - jj) + 8 and best[m] + 1 > b: b, p = best[m] + 1, m
        best.append(b); prev.append(p)
    if not best: return []
    k = max(range(len(best)), key=lambda x: best[x]); out = []
    while k >= 0: out.append(cand[k]); k = prev[k]
    return out[::-1]

def keys(q):
    """the June qualified name and its shorter namespace suffixes ('Persistent::Base::addField' -> also 'Base::addField')."""
    p = q.split('::'); return ['::'.join(p[k:]) for k in range(len(p) - 1)] or [q]

def score_gap(J, F, ja, jb, ia, ib, retname, hidden=(), span=None, pe=None, drop=()):
    """predictions [(retail index, june index, tier)] for the gap strictly between anchors (ja, ia) and (jb, ib).
    hidden: retail indices whose names are hidden (gate). span: (lo, hi) retail index range of the object, where a June name
    without '::' (a static or C function: such names recur in other files) is looked for instead of the whole exe."""
    jg = list(range(ja + 1, jb)); ig = [i for i in range(ia + 1, ib) if i not in drop]
    if not jg or not ig: return []
    hidden = set(hidden)
    nm = lambda i: '' if i in hidden else F[i][2]
    hcount = collections.Counter(F[i][2] for i in hidden)
    lo, hi = span if span else (0, len(F))
    def absent(j):
        q = J[j]['name']
        if '::' not in q:
            return not any(nm(i) == q for i in range(max(0, lo), min(len(F), hi)))
        return all(retname.get(k, 0) - hcount.get(k, 0) <= 0 for k in keys(q))
    if len(jg) == len(ig):
        allun = all(not nm(i) for i in ig) and all(absent(j) for j in jg)
        out = [(i, j, 'A' if allun else 'B') for j, i in zip(jg, ig) if not nm(i) and absent(j)]
        if out: return out
    # tier C: take out the named retail functions of the gap and the June functions they name; equal rest -> pair in order
    named = {nm(i) for i in ig if nm(i)}
    jr = [j for j in jg if not any(k in named for k in keys(J[j]['name']))]
    ir = [i for i in ig if not nm(i)]
    if jr and len(jr) == len(ir) and all(absent(j) for j in jr) and (len(jr) != len(jg) or len(ir) != len(ig)):
        return [(i, j, 'C') for j, i in zip(jr, ir)]
    if pe is not None and all(absent(j) for j in jg):
        return subseq_pairs(J, F, jg, ig, pe, nm)
    return []

def subseq_pairs(J, F, jg, ig, pe, nm):
    """tier D: more June functions than retail ones in a gap (June-only functions: added after 1.000, or inlined by Borland).
    Every way of keeping len(ig) of jg in order is tried; it is proposed only when exactly one of them has every pair 'ok' by the
    stack-argument check (no '?') and every retail function of the gap unnamed."""
    import itertools
    if not ig or len(jg) <= len(ig) or len(jg) > 12 or any(nm(i) for i in ig): return []
    good = []
    for keep in itertools.combinations(jg, len(ig)):
        if all(argcheck(pe, F, J, i, j) == 'ok' for j, i in zip(keep, ig)):
            good.append(keep)
            if len(good) > 1: return []
    return [(i, j, 'D') for j, i in zip(good[0], ig)] if good else []

def clscheck(F, J, i, j):
    """a retail stand-in name (Class::vfunc_N, Derived::Base::Base_vfunc_N) must start with the June function's class."""
    ph = F[i][3]
    if not ph: return ''
    q = J[j]['name']; sc = q.rsplit('::', 1)[0] if '::' in q else ''
    return 'cls-ok' if sc and any(ph.startswith(k[:-3] + '::') for k in keys(sc + '::x')) else 'cls-bad'

def argcheck(pe, F, J, i, j):
    e = expected_stack(J[j]); r = retail_ret(pe, F[i][0], F[i][1])
    if e is None or r is None: return '?'
    return 'ok' if e == r else 'bad'

CONF = {('D', 'ok'): 60, ('A', 'ok'): 85, ('A', '?'): 75, ('B', 'ok'): 70, ('B', '?'): 60, ('C', 'ok'): 70, ('C', '?'): 60}

TU = {}
def run(word=None, show=False, gate=False):
    TU.update({int(r['addr'], 16): r['tu'] for r in csv.DictReader(open(os.path.join(ROOT, 'tables', 'match_status.csv')))})
    objs = june_objects(); F = retail_funcs(); pe = PE(EXE)
    byname = collections.defaultdict(list); retname = collections.Counter()
    for i, (a, s, n, pc) in enumerate(F):
        if n: byname[n].append(i); retname[n] += 1
    props = []; G = collections.Counter(); argstat = collections.Counter(); skipped = collections.Counter()
    for rel, J in objs:
        if word and word.lower() not in rel.lower(): continue
        ch = chain(J, F, None, byname)
        if len(ch) < 2: skipped['<2 anchors'] += 1; continue
        for (j, i) in ch: argstat[argcheck(pe, F, J, i, j)] += 1
        span = (ch[0][1] - 40, ch[-1][1] + 40)
        for k in range(len(ch) - 1):
            (ja, ia), (jb, ib) = ch[k], ch[k + 1]
            for i, j, t in score_gap(J, F, ja, jb, ia, ib, retname, span=span, pe=pe):
                c = argcheck(pe, F, J, i, j); cc = clscheck(F, J, i, j)
                if c == 'bad': G['dropped:bad-args'] += 1; continue
                if cc == 'cls-bad': G['dropped:placeholder-class'] += 1; continue
                props.append(dict(retail_addr='0x%x' % F[i][0], june_name=J[j]['name'], june_obj=rel, lib=lib_of(rel),
                                  retail_tu=TU.get(F[i][0], ''), tier=t, args=c, confidence=CONF[(t, c)],
                                  evidence='%sbetween anchors %s @0x%x and %s @0x%x; gap %d=%d; args %s (June %s B, retail %s)' % (
                                      'tier %s; %s' % (t, (cc + ' (' + F[i][3] + '); ') if cc else ''), J[ja]['name'], F[ia][0], J[jb]['name'], F[ib][0], jb - ja - 1, ib - ia - 1, c,
                                      expected_stack(J[j]), retail_ret(pe, F[i][0], F[i][1]))))
            if show:
                print('  gap J%d..J%d R0x%x..0x%x  %s' % (ja, jb, F[ia][0], F[ib][0],
                      ' | '.join(J[x]['name'] for x in range(ja + 1, jb))), '<->', ' | '.join(F[x][2] or '_' for x in range(ia + 1, ib)))
        if gate:
            for m in (1, 2, 3, 'D3', 'D4'):           # hide m consecutive inner anchors; Dn: hide n, then take the middle one
                n = m if isinstance(m, int) else int(m[1])                 # out of retail (a simulated June-only function)
                for k in range(1, len(ch) - n):
                    (ja, ia), (jb, ib) = ch[k - 1], ch[k + n]
                    hid = {ch[x][1]: ch[x][0] for x in range(k, k + n)}
                    drop = () if isinstance(m, int) else (ch[k + n // 2][1],)
                    if drop and any(F[i][2] for i in range(ia + 1, ib) if i not in hid): continue
                    G[(m, 'hidden')] += n - len(drop)
                    for i, j, t in score_gap(J, F, ja, jb, ia, ib, retname, hidden=hid, span=span, pe=pe, drop=drop):
                        if i not in hid: continue
                        c = argcheck(pe, F, J, i, j)
                        if c == 'bad' or clscheck(F, J, i, j) == 'cls-bad': G[(m, 'dropped')] += 1; continue
                        G[(m, 'pred', t, c)] += 1
                        if F[i][2] in keys(J[j]['name']): G[(m, 'ok', t, c)] += 1
                        else:
                            G[(m, 'wrong', t, c)] += 1
                            if G[(m, 'wrong', t, c)] <= 3: print('  gate miss m=%s %s%s: hidden %s @0x%x, predicted %s' % (m, t, c, F[i][2], F[i][0], J[j]['name']))
    return props, G, argstat, skipped, objs

def main(a):
    word = a[a.index('--obj') + 1] if '--obj' in a else None
    props, G, argstat, skipped, objs = run(word, '--show' in a, '--gate' in a)
    print('June objects %d, skipped %s; anchor arg check %s' % (len(objs), dict(skipped), dict(argstat)))
    if '--gate' in a:
        for m in (1, 2, 3, 'D3', 'D4'):
            print('gate, %s consecutive anchors hidden: %d hidden names, %d predictions dropped by the arg/class check' % (m, G[(m, 'hidden')], G[(m, 'dropped')]))
            P = O = 0
            for t in sorted(CONF):
                p = G[(m, 'pred') + t]; ok = G[(m, 'ok') + t]; P += p; O += ok
                if p: print('  tier %s args %-2s  predicted %4d  correct %4d  precision %5.1f%%  conf %d' % (t[0], t[1], p, ok, 100.0 * ok / p, CONF[t]))
            print('  all: predicted %d of %d (coverage %.1f%%), correct %d (precision %.1f%%)' % (P, G[(m, 'hidden')], 100.0 * P / max(1, G[(m, 'hidden')]), O, 100.0 * O / max(1, P)))
    print('proposals %d (dropped by arg check %d)' % (len(props), G['dropped:bad-args']))
    c = collections.Counter((p['lib'], p['tier'], p['args']) for p in props)
    for k in sorted(c): print('  %-10s tier %s args %-2s %4d' % (k + (c[k],)))
    if '--write' in a:
        keep = [p for p in props if p['confidence'] >= KEEP_MIN]
        with open(OUT, 'w', newline='') as f:
            w = csv.DictWriter(f, ['retail_addr', 'june_name', 'june_obj', 'retail_tu', 'evidence', 'confidence']); w.writeheader()
            for p in sorted(keep, key=lambda p: int(p['retail_addr'], 16)): w.writerow({k: p[k] for k in w.fieldnames})
        print('wrote %s: %d rows (confidence >= %d)' % (OUT, len(keep), KEEP_MIN))

KEEP_MIN = 60

if __name__ == '__main__':
    main(sys.argv[1:])
