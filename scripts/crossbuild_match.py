"""Match functions between two builds of the same game (here 1.004 <-> 1.003) without symbols.
Evidence, applied in order and iterated:
  vtable   same class name, same slot index in both builds' RTTI vtables
  strings  identical, unique set of referenced strings (>= 1 string)
  callees  for an already-matched pair, the i-th call target in each body (when both bodies
           have the same number of direct calls) is matched
usage: python3 -I crossbuild_match.py <outA> <outB> <out.csv>
outA/outB need classes.csv, class_vtables.csv, strrefs.csv, calls.csv, functions.csv
(analyze_binary.py + extract_rtti.py outputs). Matches are heuristic; see 'method'."""
import sys, csv, collections
A, B, outp = sys.argv[1:4]
R = lambda d, f: list(csv.DictReader(open(f'{d}/{f}', encoding='latin-1')))
def load(d):
    vt = collections.defaultdict(dict)
    for r in R(d, 'class_vtables.csv'):
        vt[r['class']][int(r['slot'])] = int(r['func'], 16)
    strs = collections.defaultdict(list)
    for r in R(d, 'strrefs.csv'):
        strs[int(r['func'], 16)].append(r['string'])
    calls = collections.defaultdict(list)
    for r in R(d, 'calls.csv'):
        calls[int(r['caller'], 16)].append(int(r['callee'], 16))
    funcs = {int(r['start'], 16): int(r['size'], 0) for r in R(d, 'functions.csv')}
    return vt, strs, calls, funcs
va, sa, ca, fa = load(A); vb, sb, cb, fb = load(B)
m = {}; rev = {}; how = {}
def compatible(a, b):
    x, y = sorted(sa.get(a, [])), sorted(sb.get(b, []))
    za, zb = fa.get(a, 0), fb.get(b, 0)
    ratio = min(za, zb) / max(za, zb) if za and zb else 0
    if x and x == y: return 'same-strings'
    if not x and not y and ratio >= 0.75: return 'same-size'
    if x and y and ratio >= 0.75 and len(set(x) & set(y)) >= len(set(x) | set(y)) / 2: return 'changed?'
    return None
def add(a, b, w, check=True):
    if a in m or b in rev: return False
    if check:
        c = compatible(a, b)
        if not c: return False
        w = f'{w} [{c}]'
    m[a] = b; rev[b] = a; how[a] = w; return True
# 1 vtables
for cls in set(va) & set(vb):
    if len(va[cls]) != len(vb[cls]): continue
    for s, fa_ in va[cls].items():
        if s in vb[cls]: add(fa_, vb[cls][s], f'vtable {cls}#{s}')
# 2 unique string sets
def keyed(s):
    k = collections.defaultdict(list)
    for f, L in s.items(): k[tuple(sorted(L))].append(f)
    return {key: v[0] for key, v in k.items() if len(v) == 1}
ka, kb = keyed(sa), keyed(sb)
for key in set(ka) & set(kb):
    add(ka[key], kb[key], 'strings', check=False)
# 3 callee propagation, iterate to a fixed point
changed = True; rounds = 0
while changed and rounds < 20:
    changed = False; rounds += 1
    for a, b in list(m.items()):
        A_ = ca.get(a, []); B_ = cb.get(b, [])
        if len(A_) == len(B_) and A_:
            for x, y in zip(A_, B_):
                if add(x, y, f'callee of {a:#x}'): changed = True
# 4 gap fill: between consecutive matched anchors (ordered in both builds), pair the unmatched
#   functions in order when both gaps hold the same number of functions and sizes agree
for _ in range(3):
    anchors = sorted((a, b) for a, b in m.items())
    SA, SB = sorted(fa), sorted(fb)
    import bisect
    for (a0, b0), (a1, b1) in zip(anchors, anchors[1:]):
        if b1 <= b0: continue
        ga = [x for x in SA[bisect.bisect_right(SA, a0):bisect.bisect_left(SA, a1)] if x not in m]
        gb = [y for y in SB[bisect.bisect_right(SB, b0):bisect.bisect_left(SB, b1)] if y not in rev]
        if ga and len(ga) == len(gb):
            for x, y in zip(ga, gb):
                za, zb = fa[x], fb[y]
                if za and zb and min(za, zb) / max(za, zb) >= 0.7:
                    add(x, y, 'gap', check=False); how[x] = f'gap [size {za}/{zb}]'
with open(outp, 'w', newline='') as fh:
    w = csv.writer(fh); w.writerow(['addr_A', 'addr_B', 'method'])
    for a in sorted(m): w.writerow([f'{a:#x}', f'{m[a]:#x}', how[a]])
c = collections.Counter(h.split()[0] for h in how.values())
print('matched', len(m), dict(c), 'rounds', rounds)
print('A functions', len(fa), 'unmatched', len(set(fa) - set(m)))
print('B functions', len(fb), 'unmatched', len(set(fb) - set(rev)))
