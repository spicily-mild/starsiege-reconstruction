"""Gate for scripts/borland_demangle.py (= the kit's tools/borland_demangle.py): its output against ILINK32 1.0's own.
Two truths, one table each (compared / equal / differ by category, then the first failures):
  A. the linker map of the retail relink (work/retail_relink/x.map): every public of the relinked objects in _TEXT/_DATA/_BSS,
     paired with the map by address (per object and segment the base that makes most publics land on a map address; the vote
     uses only the last plain name element, so it does not depend on the tool).
  B. a relink oracle for every distinct public, communal and external of those objects plus generic probes: a written OMF
     object whose publics are the names (one per dword), linked by ILINK32 with c0w32.obj and the BC5 libraries; the map
     gives the linker's demangling. Names the linker cannot print (cut off with '...', or ILINK32 hangs) are counted apart.
     Results are cached in work/demangle_gate_oracle.json (regenerable; --fresh relinks).
usage: python3 -I scripts/probes/demangle_gate.py [--fresh] [--fail N]
Result 2026-12-03 (round 6, final): A 10,977 of 10,978 equal (135 cut off by the linker, 1,737 not paired); B 24,038 of 24,044
equal (313 cut off by the linker, all returned unchanged as unknown). Rounds: B 21,005 -> 22,868 -> 24,015 -> 24,038 -> 24,038.
"""
import collections, glob, json, os, re, struct, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, ROOT + '/scripts'); sys.path.insert(0, os.path.dirname(ROOT) + '/borland_kit/tools')
import borland_demangle as bd, borland_omf
RL = ROOT + '/work/retail_relink/'; CACHE = ROOT + '/work/demangle_gate_oracle.json'; ILINK = ROOT + '/tools/ilink32'
NFAIL = int(sys.argv[sys.argv.index('--fail') + 1]) if '--fail' in sys.argv else 30
PROBES = '''@f$qv @f$qc @f$qzc @f$quc @f$qs @f$qus @f$qi @f$qui @f$ql @f$qul @f$qj @f$quj @f$qf @f$qd @f$qg @f$qo @f$qb @f$qie
@f$qe @f$qwi @f$qxi @f$qpxc @f$qxpc @f$qxpxc @f$qpxpxc @f$qrxi @f$qpwi @f$qa10$i @f$qpa10$i @f$qra10$i @f$qpqi$v @f$qpqqrpv$i
@f$qpqqsi$v @f$qrqi$v @f$qM3Fooi @f$qM3Fooqqrv$v @f$qpM3Fooi @f$qiit1t2 @f$qiiiiiiiiiiitat9 @f$qx3Foor3Foop3Foo @f$qqsv
@f$qqpv @f$qqvv @f$qqcv @f$qqrv @f$qqtv @Foo@f$xqqrv @Foo@f$wqqrv @Foo@f$wxqqrv @Foo@f$xwqqrv @Foo@f$sqqrv @Foo@f$xqv
@Foo@$badd$qqri @Foo@$badd$qqrv @Foo@$bsub$qqri @Foo@$bsub$qqrv @Foo@$bmul$qqri @Foo@$bmul$qqrv @Foo@$bdiv$qqri
@Foo@$bmod$qqri @Foo@$band$qqri @Foo@$band$qqrv @Foo@$bor$qqri @Foo@$bxor$qqri @Foo@$bnot$qqrv @Foo@$bcmp$qqrv @Foo@$basg$qqri
@Foo@$beql$qqri @Foo@$bneq$qqri @Foo@$blss$qqri @Foo@$bgtr$qqri @Foo@$bleq$qqri @Foo@$bgeq$qqri @Foo@$bland$qqri
@Foo@$blor$qqri @Foo@$brplu$qqri @Foo@$brmin$qqri @Foo@$brmul$qqri @Foo@$brdiv$qqri @Foo@$brmod$qqri @Foo@$brand$qqri
@Foo@$bror$qqri @Foo@$brxor$qqri @Foo@$brlsh$qqri @Foo@$brrsh$qqri @Foo@$blsh$qqri @Foo@$brsh$qqri @Foo@$binc$qqrv
@Foo@$binc$qqri @Foo@$bdec$qqrv @Foo@$bsubs$qqri @Foo@$bcall$qqrii @Foo@$bcall$qqrv @Foo@$barow$qqrv @Foo@$barwm$qqri
@Foo@$bcoma$qqri @Foo@$bnew$qqrui @Foo@$bdele$qqrpv @Foo@$bnwa$qqrui @Foo@$bdla$qqrpv @Foo@$bctr$qqrv @Foo@$bdtr$qqrv
@Foo@$bxyz$qqrv @Foo@$opc$qqrv @Foo@$oxpc$qqrv @Foo@$o3Bar$qqrv @Foo@$or3Bar$qqrv @Foo@$oo$xqqrv @Foo@bar @Foo@Bar@baz
@Foo@0 @Foo@3 @Foo@12 @ns@Foo@3 @$xt$3Foo @$xt$p3Foo @$xt$pxc @$xt$i @$xt$r3Foo @$xt$a4$i @$xt$x3Foo @$xp$3Foo
@%Foo$ti%@f$qqrv @%Foo$ti$tc%@f$qqrv @%Foo$iui$4$tl%@f$qqrv @%Foo$ic$65%@f$qqrv @%Foo$io$1%@f$qqrv
@%Foo$tp3Bar%@$bctr$qqrv @%Foo$tp3Bar%@$bdtr$qqrv @%Foo$t11%Bar$ti$tc%%@f$qqrv @%Foo$t3Bar%@3 @%max$ti%$qii$i
@%max$ti%$qqrii$i @ns@%max$ti%$qii$i @f$qp11%Foo$ti$tc% @ns@Foo@f$qp6ns@Foo @f$qpv @f$qrpc @f$qppc @f$qpqpqi$v$v
@f$qpqi$pqi$v @f$qi$i @f$qa2$a3$i @f$qpxqi$v @Foo@x$qqr3Foo @g @g$ @$g @Foo@$q @f$qt1 _foo foo @B12_3 @Foo@f$qqrpxcxpc
@ns@Foo@Bar@$bctr$qqrrx14ns@Foo@Bar @f$qp7ns@Foopi @f$qpxvt1
@f$qp6ns@Fooi @f$qp10ns@Foo@Barici @f$qp10ns@Foo@Barcci @%Foo$t6ns@Bar%@f$qqrv @%Foo$t6ns@Bar%@Sub@f$qqrv
@%Foo$t6ns@Bar%@Sub@Deep@f$qqrv @%Foo$t6ns@Bar$ti%@f$qqrv @f$qp14%Foo$t6ns@Bar%i @f$qp14%Foo$t6ns@Bar%ci @f$qp14%Foo$t6ns@Bar%cci
@%Foo$ti%@Sub@$bctr$qqrv @f$qp6ns@Foot1 @f$qp6ns@Fooit1 @f$qp6ns@Fooxit1 @f$qp3Foot1 @f$qip3Foot1t2 @f$qp3Fooit2 @Foo@f$qqrp3Foot1
@Foo@f$qqrip3Foot2 @f$qp3Fooit1 @f$qip6ns@Foot1 @%Foo$t6ns@Bar%@$bctr$qqrv @%Foo$t3Bar%@Sub@f$qqrv @%Foo$t3Bar%@Sub@$bctr$qqrv
@ns@Foo@f$qqrv @%Foo$t3Bar%@Sub@Deep@$bdtr$qqrv'''.split()

# ---- oracle ---------------------------------------------------------------------------------------------------------------
def _rec(t, b): return bytes([t]) + struct.pack('<H', len(b) + 1) + bytes(b) + b'\0'
def _cs(s): s = s.encode('latin-1'); return bytes([len(s)]) + s
def _obj(names):
    o = _rec(0x80, _cs('orc.c')) + _rec(0x96, _cs('') + _cs('_TEXT') + _cs('CODE'))
    size = 4 * len(names) + 4
    o += _rec(0x99, bytes([0x69]) + struct.pack('<I', size) + bytes([2, 3, 1]))         # dword aligned public use32 _TEXT
    ch = []
    for i, n in enumerate(names):
        e = _cs(n) + struct.pack('<I', 4 * i) + b'\0'
        if sum(map(len, ch)) + len(e) > 900: o += _rec(0x91, b'\0\x01' + b''.join(ch)); ch = []
        ch.append(e)
    if ch: o += _rec(0x91, b'\0\x01' + b''.join(ch))
    for pos in range(0, size, 1000): o += _rec(0xA1, b'\x01' + struct.pack('<I', pos) + b'\xc3' * min(1000, size - pos))
    return o + _rec(0x8B, b'\0')
def _link(names, tmo, wd=ROOT + '/work/demangle_gate'):
    """-> {name: [names the map prints at its address]} or None when ILINK32 hangs (it loops on some malformed names)"""
    os.makedirs(wd, exist_ok=True)
    for f in os.listdir(wd): os.remove(wd + '/' + f)
    part = list(names) + ['WinMain', '__orc_base__']
    open(wd + '/orc.obj', 'wb').write(_obj(part))
    open(wd + '/orc.rsp', 'w').write('\r\n'.join(['-LC:\\BC5\\LIB -c -w-dup -m -Tpe -aa c0w32.obj+', 'orc.obj', 'orc.exe', 'orc.map',
                                                  'import32.lib cw32mt.lib', '']))
    try: subprocess.run([ILINK, '@orc.rsp'], cwd=wd, capture_output=True, text=True, timeout=tmo)
    except subprocess.TimeoutExpired:
        subprocess.run(['pkill', '-f', '[I]LINK32.EXE']); return None
    m = open(wd + '/orc.map', errors='replace').read().splitlines()
    i = next(j for j, l in enumerate(m) if 'Publics by Value' in l)
    rows = [(int(r.group(1), 16), r.group(2)) for r in (re.match(r' 0001:([0-9A-F]{8})\s{6}(.*)$', l) for l in m[i + 1:]) if r]
    base = [a for a, n in rows if n == '__orc_base__'][0] - 4 * (len(part) - 1)
    res = {}
    for a, n in rows:
        if 0 <= a - base < 4 * len(names) and (a - base) % 4 == 0: res.setdefault(names[(a - base) // 4], []).append(n)
    return res
def oracle(names):
    cache = {} if '--fresh' in sys.argv or not os.path.exists(CACHE) else json.load(open(CACHE))
    todo = [n for n in names if n not in cache]
    for k in range(0, len(todo), 200):
        stack = [(todo[k:k + 200], 60)]
        while stack:
            part, tmo = stack.pop()
            r = _link(part, tmo)
            if r is None:
                if len(part) == 1: cache[part[0]] = ['<HANG>']
                else: stack += [(part[j:j + max(1, len(part) // 10)], 15) for j in range(0, len(part), max(1, len(part) // 10))]
            else:
                for n in part: cache[n] = r.get(n, ['<MISSING>'])
        json.dump(cache, open(CACHE, 'w'))
    return cache

# ---- categories -----------------------------------------------------------------------------------------------------------
def cat(n):
    if not n.startswith('@'): return 'plain/C'
    if n.startswith('@$xt$'): return 'type descriptor'
    if re.search(r'@\d+$', n): return 'vtable/numbered'
    if '$bctr' in n or '$bdtr' in n: return 'ctor/dtor'
    if '$b' in n.split('%')[-1]: return 'operator'
    if re.search(r'@\$o', n): return 'conversion'
    if '$q' not in n: return 'data/other'
    if '%' in n: return 'template func'
    if re.search(r'\$q(?!q)|\$[xw]+q(?!q)|\$qq[^r]', n): return 'func non-fastcall'
    return 'function'

def table(title, rows, extra=''):
    """rows: [(mangled, ours, expected_list)]"""
    t = collections.defaultdict(lambda: [0, 0]); fails = []
    for n, d, exp in rows:
        c = cat(n); t[c][0] += 1
        if d in exp: t[c][1] += 1
        else: fails.append((c, n, d, exp[0]))
    print('\n%s%s' % (title, extra))
    print('  %-20s %8s %8s %8s' % ('category', 'compared', 'equal', 'differ'))
    for c in sorted(t): print('  %-20s %8d %8d %8d' % (c, t[c][0], t[c][1], t[c][0] - t[c][1]))
    s = [sum(v[0] for v in t.values()), sum(v[1] for v in t.values())]
    print('  %-20s %8d %8d %8d' % ('TOTAL', s[0], s[1], s[0] - s[1]))
    for c, n, d, e in sorted(fails)[:NFAIL]: print('  FAIL %-16s %s\n       ours: %s\n       want: %s' % (c, n, d, e))
    return fails

# ---- A: the relink's map, paired by address ------------------------------------------------------------------------------
objs = sorted(glob.glob(RL + '*.obj'))
mp = open(RL + 'x.map', errors='replace').read().splitlines()
i0 = next(j for j, l in enumerate(mp) if 'Publics by Name' in l); i1 = next(j for j, l in enumerate(mp) if 'Publics by Value' in l)
at = collections.defaultdict(list); bylast = collections.defaultdict(list)
for l in mp[i0 + 1:i1]:
    r = re.match(r' (\d{4}):([0-9A-F]{8})\s{6}(.*)$', l)
    if not r: continue
    key = (int(r.group(1)), int(r.group(2), 16)); at[key].append(r.group(3))
    m = re.search(r'(\w+)\(', r.group(3)); bylast[(key[0], m.group(1) if m else r.group(3).split('::')[-1])].append(key[1])
CUT = re.compile(r'\.\.\.(?!\))')     # the linker's cut-off mark ('...' not closing a varargs list)
LABEL = re.compile(r'@[A-Z]\d+_\d+$')
SEGNO = {'_TEXT': 1, '_DATA': 2, '_BSS': 3}
corpus = set(); rowsA = []; unpaired = 0; cutA = []
for f in objs:
    o = borland_omf.Obj(f)
    corpus |= set(o.publics) | set(o.communals) | set(x for x in o.externs if x)
    byseg = collections.defaultdict(list)
    for n, (s, off) in o.publics.items():
        if s.split('#')[0] in SEGNO: byseg[s].append((n, off))       # each SEGDEF has its own base
    for sk, pubs in byseg.items():
        sn = SEGNO[sk.split('#')[0]]
        votes = collections.Counter()
        for n, off in pubs:
            q = n[1:].split('$')[0].split('@')
            last = n if not n.startswith('@') else q[-2] if len(q) > 1 and q[-1] == '' else q[-1]
            if not last or last.isdigit() or '%' in last: continue
            for a in bylast.get((sn, last), [])[:200]: votes[a - off] += 1
        top = votes.most_common(2)
        if not top or (len(pubs) > 1 and top[0][1] < 2) or (len(top) > 1 and top[1][1] == top[0][1]):
            unpaired += len(pubs); continue                      # no clear base: not paired
        base = top[0][0]
        for n, off in pubs:
            exp = [e for e in at.get((sn, base + off), []) if not LABEL.match(e) or e == n]
            if not exp: unpaired += 1; continue
            d = bd.demangle(n)
            if d not in exp and any(CUT.search(e) for e in exp): cutA.append(n); continue
            rowsA.append((n, d, exp))
table('A. linker map of the relink (%d objects), publics paired by address' % len(objs), rowsA,
      '  [%d publics not paired (no clear base or no map name at the address); %d left out: the map prints them cut off]' % (unpaired, len(cutA)))

# ---- B: relink oracle ------------------------------------------------------------------------------------------------------
names = sorted(corpus) + [p for p in PROBES if p not in corpus]
orc = oracle(names)
cant = [n for n in names if any(CUT.search(e) or e in ('<HANG>', '<MISSING>') for e in orc[n][:1])]
rowsB = [(n, bd.demangle(n), orc[n]) for n in names if n not in cant]
table('B. relink oracle: %d distinct names (%d from the objects, %d generic probes)' % (len(names), len(corpus), len(names) - len(corpus)),
      rowsB, '  [%d left out: ILINK32 prints them cut off or hangs]' % len(cant))
print('\nleft out (the linker cannot print them):')
for n in cant: print('  %-28s linker: %-34s ours: %s%s' % (n, orc[n][0], bd.demangle_ex(n)[0], '' if bd.demangle_ex(n)[1] else '  (unknown)'))
