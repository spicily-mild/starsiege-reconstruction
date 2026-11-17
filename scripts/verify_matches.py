#!/usr/bin/env python3
"""Score each named (Class__method) function in the IDA list against the Tribes
source function of the same name, using evidence taken from the binary.

usage: python3 -I verify_matches.py <outdir> <src_root> <listing.asm>
reads  outdir/function_list.csv, functions.csv, calls.csv, strrefs.csv,
       src_functions.csv, src_strings.csv, class_vtables.csv
writes outdir/verified_matches.csv

Evidence per function (each is None when there is nothing to compare):
  calls   : fraction of the source body's calls (to functions that exist out-of-line
            somewhere in the binary list) that the binary function also calls, by method name
  strings : fraction of the source body's string literals (len>=4) found in the binary function
  extra_strings : binary strings with no counterpart in the source body (sign of change)
  consts  : fraction of distinctive integer constants (>=0x100, not addresses) in the source
            body that occur as immediates in the binary function
  vtable  : 'ok' if the function sits in a vtable of the named class or a subclass of it,
            'mismatch' if it only appears in unrelated classes' vtables
  size_ratio : binary bytes per non-blank source line (outliers flag inlining or change)
confidence 0-100 is a weighted mix; 'changed_flags' lists concrete reasons to suspect
Starsiege modified the function. A name match plus evidence is still a hypothesis.
"""
import sys, os, re, csv, collections
od, root, asm = sys.argv[1:4]
R = lambda f: list(csv.DictReader(open(os.path.join(od, f), encoding='latin-1')))

flist = R('function_list.csv')
name_at = {int(r['start'], 16): r['name'] for r in flist}
size_at = {int(r['start'], 16): int(r['length'], 16) for r in flist}
def to_src(n):
    n = re.sub(r'_\d+$', '', n)            # IDA overload suffix
    parts = [p for p in n.split('__') if p]
    if len(parts) < 2: return None
    return '::'.join(parts)
def meth(n): return n.split('::')[-1].split('__')[-1]

# known out-of-line method names in the binary
bin_methods = collections.Counter()
for a, n in name_at.items():
    s = to_src(n)
    if s: bin_methods[meth(s)] += 1

callees = collections.defaultdict(set)
for r in R('calls.csv'):
    callees[int(r['caller'], 16)].add(int(r['callee'], 16))
bstr = collections.defaultdict(set)
for r in R('strrefs.csv'):
    bstr[int(r['func'], 16)].add(' '.join(r['string'].split()))

# binary immediates per function (non-address-looking)
import bisect
starts = sorted(name_at); imms = collections.defaultdict(set)
indirect = collections.Counter()   # call [mem] / call reg sites: virtual or pointer calls
imm_re = re.compile(r'(?<![\w\[+-])0x([0-9a-f]+)\b(?!\])')
for ln in open(asm):
    m = re.match(r'^\s*([0-9a-f]+):\s+(\S+)\s+(.*)$', ln)
    if m and m.group(2) == 'call' and not m.group(3).startswith('0x'):
        i = bisect.bisect_right(starts, int(m.group(1), 16)) - 1; indirect[starts[i]] += 1
    if not m or m.group(2).startswith(('call', 'j')): continue
    for x in imm_re.findall(m.group(3)):
        v = int(x, 16)
        if 0x100 <= v < 0x400000 or (v >= 0xffff0000):
            i = bisect.bisect_right(starts, int(m.group(1), 16)) - 1
            imms[starts[i]].add(v & 0xffffffff)

# source bodies
src_funcs = collections.defaultdict(list)
for r in R('src_functions.csv'):
    if r['file'].startswith(('darkstar/3DMax', 'darkstar/Tools/obsolete')): continue
    src_funcs[r['function']].append(r)
files = {}
def body(r):
    p = os.path.join(root, r['file'])
    if p not in files: files[p] = open(p, encoding='latin-1').read().split('\n')
    return '\n'.join(files[p][int(r['line']) - 1:int(r['end_line'])])
lits = collections.defaultdict(set)
for r in R('src_strings.csv'):
    s = ' '.join(r['string'].split())
    if r.get('assert_macro') and r['assert_macro'] != 'AssertISV': continue  # compiled out of release
    if len(s) >= 4: lits[(r['file'], r['function'])].add(s)
KW = {'if', 'for', 'while', 'switch', 'return', 'sizeof', 'catch', 'new', 'delete'}
def src_facts(r):
    b = re.sub(r'//[^\n]*|/\*.*?\*/', '', body(r), flags=re.S)
    b2 = re.sub(r'"(\\.|[^"\\])*"', '""', b)
    calls = {c for c in re.findall(r'\b([A-Za-z_]\w*)\s*\(', b2) if c not in KW and bin_methods.get(c)}
    calls.discard(meth(r['function']))
    b2 = re.sub(r'\[\s*\w+\s*\]', '[]', b2)   # array sizes become stack offsets, not immediates
    consts = set()
    for h in re.findall(r'\b0[xX]([0-9a-fA-F]+)\b', b2): consts.add(int(h, 16))
    for dd in re.findall(r'(?<![\w.])(\d{3,})(?![\w.])', b2): consts.add(int(dd))
    consts = {c & 0xffffffff for c in consts if c >= 0x100}
    lines = sum(1 for l in b.split('\n') if l.strip() not in ('', '{', '}'))
    return calls, consts, lines

# vtable membership
vt_classes = collections.defaultdict(set)
for r in R('class_vtables.csv'):
    vt_classes[int(r['func'], 16)].add(r['class'])
cls_bases = {}
for r in R('classes.csv'):
    cls_bases[r['name']] = [b.split('@')[0] for b in r['bases'].split(';') if b]
def is_sub(c, anc, depth=0):
    # list names drop namespaces (SimGui::Control -> Control), so compare last components;
    # Persistent::TaggedClass<X> factory vtables count as X
    m = re.match(r'Persistent::TaggedClass<(.+)>$', c)
    if m: c = m.group(1)
    if c == anc or c.split('::')[-1] == anc.split('::')[-1]: return True
    return depth < 20 and any(is_sub(b, anc, depth + 1) for b in cls_bases.get(c, []))

out = []
for a in sorted(name_at):
    n = name_at[a]; s = to_src(n)
    if not s: continue
    cands = src_funcs.get(s, [])
    if not cands:
        out.append([f'{a:#x}', n, s, '', 'no_source_function', '', '', '', '', '', '', '', 0, '']); continue
    bcalls = {meth(to_src(name_at[c]) or '') for c in callees[a] if c in name_at} - {''}
    # callees we cannot name (sub_*, thunks) plus indirect call sites: unmatched source
    # calls up to this count are 'unverifiable', not evidence against the match
    unknown = sum(1 for c in callees[a] if not to_src(name_at.get(c, ''))) + indirect[a]
    best = None
    for r in cands:  # overloads/duplicates: keep the best-scoring candidate
        calls, consts, lines = src_facts(r)
        ls = lits[(r['file'], r['function'])]
        hit = len(calls & bcalls); denom = max(len(calls) - min(unknown, len(calls) - hit), 0)
        cs = hit / denom if denom else None
        ss = len(ls & bstr[a]) / len(ls) if ls else None
        ks = len(consts & imms[a]) / len(consts) if consts else None
        extra = len(bstr[a] - ls) if bstr[a] else 0
        cl = s.rsplit('::', 1)[0]
        vc = vt_classes.get(a)
        vt = None if not vc else ('ok' if any(is_sub(c, cl) or is_sub(cl, c) for c in vc) else 'mismatch')
        ratio = size_at[a] / max(lines, 1)
        ev = [(x, w) for x, w in ((cs, 3), (ss, 3), (ks, 2)) if x is not None]
        if vt: ev.append((1.0 if vt == 'ok' else 0.0, 2))
        base = 50  # exact name match prior
        tw = sum(w for _, w in ev)
        # shrink toward the name-only prior when there is little evidence (weight < 5)
        conf = base + (sum(x * w for x, w in ev) / tw - 0.5) * 90 * min(1.0, tw / 5) if ev else base
        flags = []
        if ss is not None and ss < 0.5: flags.append('source strings missing')
        if extra >= 2: flags.append(f'{extra} binary strings not in source')
        if cs is not None and len(calls) >= 3 and cs < 0.34: flags.append('call set differs')
        if vt == 'mismatch': flags.append('vtable class mismatch')
        if ratio > 60 and lines > 3: flags.append('much larger than source')
        if ratio < 1.5 and lines > 10: flags.append('much smaller than source (inlined/stubbed?)')
        row = [f'{a:#x}', n, s, r['file'] + ':' + r['line'], 'name_match',
               '' if cs is None else round(cs, 2), '' if ss is None else round(ss, 2), extra,
               '' if ks is None else round(ks, 2), vt or '', round(ratio, 1), lines,
               int(max(0, min(100, conf))), '; '.join(flags)]
        if best is None or row[12] > best[12]: best = row
    out.append(best)
with open(os.path.join(od, 'verified_matches.csv'), 'w', newline='') as fh:
    w = csv.writer(fh)
    w.writerow(['addr', 'list_name', 'source_name', 'source_loc', 'status', 'calls', 'strings',
                'extra_strings', 'consts', 'vtable', 'bytes_per_line', 'src_lines', 'confidence', 'changed_flags'])
    w.writerows(out)
st = collections.Counter(r[4] for r in out)
print(st)
m = [r for r in out if r[4] == 'name_match']
bands = collections.Counter('name-only(50)' if r[5] == r[6] == r[8] == r[9] == '' else 'high(>=70)' if r[12] >= 70 else 'medium(50-69)' if r[12] >= 50 else 'low(<50)' for r in m)
print(bands, 'flagged', sum(1 for r in m if r[13]))
print('no evidence (only name):', sum(1 for r in m if r[5] == r[6] == r[8] == r[9] == ''))
