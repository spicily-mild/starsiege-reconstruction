#!/usr/bin/env python3
"""Probe (2026-11-28): account for EVERY Tribes darkstar source (.cpp/.c/.asm, the obs/Unused folders included; Tools and 3DMax are
separate programs and only counted) against retail 1.000, and print the files nothing accounts for.

Why: m_random.cpp (568 B) sat unstarted under the label class:GFXDeviceManager until a lead found it by hand; ts_color and m_qsort the
same day. tribes_program_sweep.py --darkstar searched only the files that compile, with one file per base name and no obs/Unused.

Per file, three independent kinds of evidence:
  swapped   a tools/swaps.txt line of that base name (partial files _pN merged), or m_matf.asm (assembled by check_state)
  bytes     compiled with the calibrated flags (objects of the sweep reused: work/cov/darkstar; others into work/cov/darkstar_x):
            each function of >= 16 B with >= 12 fixed bytes searched (find_in_retail.search); exact = 100% of the fixed bytes,
            near = 85% and more for >= 48 B; the status of the retail function hit (match_status.csv)
  strings   every string literal of the source of >= 6 characters, searched NUL-terminated in the exe file; for a present one, the
            code that pushes/moves its address (an imm32 in code) and the match_status status of that code
  labels    match_status rows whose tu names the file
Verdicts for a file not swapped: VIA-OTHER (>= 80% of its searched bytes exact in matching code: in the relink through another file),
LEAD (exact/near bytes in unstarted code, or a present string used by unstarted code), MATCHED-STRINGS (its strings are used only by
matching code), ABSENT? (no byte hit and no string present), NO-EVIDENCE (nothing searchable).
usage (repo root): .venv/bin/python -I scripts/probes/darkstar_accounting.py [-j 8] [--all] [--tools]
  --all also prints the accounted files; --tools adds the Tools/3DMax sources, strings only
  rtti      the classes the file defines (`Name::method(` at a line start) against tables/rtti_classes_retail.csv (a type descriptor);
            a bare name inside a namespace block matches by its last component, so `Surface` hits Glide::Surface (false leads, read them)
  best60    for compiled files: the best byte hit of 60% and more in unstarted code (functions of >= 48 B)
  asm       tables/asm_scan_retail.csv (calibrate_asm.py, 2026-11-19) for .asm files; this probe assembles nothing
GATE (2026-11-28, two rounds, stop): every swapped darkstar file is run through the same evidence as if not swapped; a swapped file
must not come out ABSENT? or NO-EVIDENCE. Round 1 (strings needed a NUL before them; #include names counted): 19 of 296 missed.
Round 2 (both fixed, rtti and best60 added): 7 of 296 missed (97.6% found): m_qsort, gOGLFn, glidetx, m_random (2 copies), ts_color
(they fail to compile as Tribes has them and have no strings or type descriptors) and commonPersTags. So ABSENT? / NO-EVIDENCE of a file
that FAILS to compile is weak; for those use makefile_holes.py and the makefiles. Result 2026-11-28: recon/notes/darkstar_accounting_2026-11-28.log;
the one new file: simGuiBulletSimpleText.cpp (tables/tribes_ranges.csv)."""
import csv, os, re, sys, glob, bisect, collections, struct
from concurrent.futures import ThreadPoolExecutor
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
os.chdir(ROOT); sys.path.insert(0, ROOT + '/scripts')
import calibrate as c, find_in_retail as fr
J = int(sys.argv[sys.argv.index('-j') + 1]) if '-j' in sys.argv else 8
ALL = '--all' in sys.argv
c.WORK = ROOT + '/work/cov'
T = c.TRIBES + '/darkstar'

def norm(p):
    b = os.path.basename(p).lower().rsplit('.', 1)[0]
    return re.sub(r'_p\d+[a-z]*$', '', b)

srcs, outside = [], collections.Counter()
for dp, dn, fn in sorted(os.walk(T)):
    rel = os.path.relpath(dp, T).split(os.sep)
    for f in sorted(fn):
        e = f.lower().rsplit('.', 1)[-1]
        if e not in ('cpp', 'c', 'asm'): continue
        if rel[0] in ('Tools', '3DMax'): outside[rel[0]] += 1; continue
        srcs.append(os.path.join(dp, f))
swapped = {norm(l.split()[0]) for l in open('tools/swaps.txt') if l.strip() and not l.startswith('#')} | {'m_matf'}
ms = sorted((int(r['addr'], 16), int(r['size']), r['status'], r['tu']) for r in
            csv.DictReader(open('tables/match_status.csv', newline='', encoding='utf-8', errors='replace')))
starts = [m[0] for m in ms]
def where(a):
    i = bisect.bisect_right(starts, a) - 1
    if i >= 0 and ms[i][0] <= a < ms[i][0] + max(ms[i][1], 1): return ms[i]
    return (a, 0, 'outside', '?')
labels = collections.defaultdict(collections.Counter)
for a, s, st, tu in ms:
    if tu.startswith('darkstar/'): labels[norm(tu)][st] += s

exe = open('data/builds/Starsiege_1000_retail.exe', 'rb').read()
pe = struct.unpack_from('<I', exe, 0x3c)[0]; nsec = struct.unpack_from('<H', exe, pe + 6)[0]
optsz = struct.unpack_from('<H', exe, pe + 20)[0]; base = struct.unpack_from('<I', exe, pe + 52)[0]
secs_raw = []
for i in range(nsec):
    o = pe + 24 + optsz + 40 * i
    name = exe[o:o + 8].rstrip(b'\0'); va, rsz, rptr = struct.unpack_from('<I', exe, o + 12)[0], *struct.unpack_from('<II', exe, o + 16)
    secs_raw.append((name, base + va, rptr, rsz))
def off2va(off):
    for n, va, p, s in secs_raw:
        if p <= off < p + s: return va + off - p
code = fr.code_sections(c.load_exe())

LIT = re.compile(r'"((?:[^"\\\n]|\\.){6,})"')
def literals(path):
    t = open(path, errors='replace').read()
    t = re.sub(r'//[^\n]*', '', t)
    t = re.sub(r'#\s*include[^\n]*', '', t)                                 # header names are not in the exe (round 2: 19 swapped files ABSENT? by them)
    out = set()
    for m in LIT.finditer(t):
        s = m.group(1)
        if '\\' in s and re.search(r'\\[^ntr"\\\\]', s): continue      # keep the simple escapes only
        s = s.replace('\\n', '\n').replace('\\t', '\t').replace('\\r', '\r').replace('\\"', '"').replace('\\\\', '\\')
        out.add(s)
    return out
def string_users(lit):
    """-> (present?, statuses of the code that references the string)"""
    b = lit.encode('latin-1', 'replace') + b'\0'
    sts = collections.Counter(); present = False; start = 0
    while True:
        i = exe.find(b, start)
        if i < 0: break
        start = i + 1
        present = True                                                     # (round 1 required a NUL before it: 19 swapped files fell out)
        va = off2va(i)
        if va is None: continue
        k = struct.pack('<I', va)
        for cb, data in code:
            j = data.find(k)
            while j >= 0:
                sts[where(cb + j)[2]] += 1; j = data.find(k, j + 1)
    return present, sts

def objfor(path):
    n = os.path.basename(path).rsplit('.', 1)[0]
    if path.lower().endswith('.asm'): return None
    o = '%s/darkstar/%s.obj' % (c.WORK, n)
    if os.path.exists(o) and os.path.realpath(path) == os.path.realpath(first_of.get(os.path.basename(path).lower(), path)): return o
    return c.compile_at(path, '%s/darkstar_x/%s' % (c.WORK, norm(path)), c.SETS['base'])
first_of = {}
for dp, dn, fn in sorted(os.walk(T)):                                        # the sweep's choice per base name (its walk order)
    rel = os.path.relpath(dp, T).split(os.sep)
    if rel[0] in ('Tools', '3DMax') or 'obs' in rel or 'Unused' in rel or 'unused' in rel: dn[:] = []; continue
    for f in sorted(fn):
        if f.lower().endswith('.cpp'): first_of.setdefault(f.lower(), os.path.join(dp, f))
with ThreadPoolExecutor(J) as ex: objs = list(ex.map(objfor, srcs))

def bytes_ev(obj):
    ev = collections.Counter(); unst = []
    try: fns = fr.functions(obj)
    except Exception: return ev, unst
    for nm, raw, wild in fns:
        fixed = len(raw) - len([i for i in wild if i < len(raw)])
        if len(raw) < 16 or fixed < 12: continue
        ev['searched'] += len(raw)
        h = fr.search(raw, wild, code, 3)
        if not h: ev['none'] += len(raw); continue
        for ha, hs in h:
            hw = where(ha)
            if hw[2] in ('unstarted', 'outside') and hs >= 60 and len(raw) >= 48 and hs > ev.get('best60', (0,))[0]:
                ev['best60'] = (round(hs, 1), ha, len(raw), hw[3])
        a, s = h[0]; w = where(a)
        k = 'exact' if s >= 99.999 else 'near' if s >= 85 and len(raw) >= 48 else None
        if not k: ev['none'] += len(raw); continue
        ev['%s:%s' % (k, w[2])] += len(raw)
        if w[2] in ('unstarted', 'outside'): unst.append((a, len(raw), k, w[3], nm))
    return ev, unst

rtti = {r['name'] for r in csv.DictReader(open('tables/rtti_classes_retail.csv', newline=''))}
rtti_last = collections.Counter(n.split('::')[-1] for n in rtti)
DEF = re.compile(r'^[\w<>\s\*&:]*?\b((?:\w+::)*\w+)::~?\w+\s*\([^;]*$', re.M)
def classes_of(path):
    t = re.sub(r'//[^\n]*', '', open(path, errors='replace').read())
    out = set()
    for m in DEF.finditer(t):
        q = m.group(1)
        if q.split('::')[-1] in ('std',): continue
        out.add(q)
    return out
def rtti_ev(path):
    cl = classes_of(path)
    hit = sorted(q for q in cl if q in rtti or (q.split('::')[-1] in rtti_last and '::' not in q))
    return len(cl), hit
asmscan = collections.defaultdict(list)
for r in csv.DictReader(open('tables/asm_scan_retail.csv', newline='')):
    asmscan[norm(r['file'])].append('%s %s B %s hits %s' % (r['segment'], r['size'], r['hits'], (r['note'] or '')[:30]))
rows = []
for path, obj in zip(srcs, objs):
    n = norm(path); rel = os.path.relpath(path, T)
    ev, unst = bytes_ev(obj) if obj else (collections.Counter(), [])
    lits = literals(path) if not path.lower().endswith('.asm') else set()
    pres = 0; lsts = collections.Counter()
    for l in lits:
        p, s = string_users(l); pres += p; lsts.update(s)
    if path.lower().endswith('.asm'):
        sc = asmscan.get(n)
        v = ('ASM-SCAN' if sc else 'NO-EVIDENCE')
        rows.append((n in swapped, v, os.path.relpath(path, T), 'asm', 0, 0, 0, 0, 0, {'scan': '; '.join(sc or ['not in asm_scan_retail.csv'])}, dict(labels.get(n, {})), []))
        continue
    srch = ev['searched']; exm = ev['exact:matching'] + ev['exact:functional'] + ev['exact:lib']
    if srch and exm >= 0.8 * srch: v = 'VIA-OTHER'
    elif unst or lsts['unstarted']: v = 'LEAD'
    elif lsts['matching'] or exm: v = 'MATCHED-STRINGS'
    elif srch or lits: v = 'ABSENT?'
    else: v = 'NO-EVIDENCE'
    ncl, rh = rtti_ev(path)
    if v in ('ABSENT?', 'NO-EVIDENCE') and rh: v = 'LEAD'                    # a class of the file has a retail type descriptor
    lsts = dict(lsts); lsts.update({'rtti': '%d/%d %s' % (len(rh), ncl, ','.join(rh)[:60])} if rh else {})
    if ev.get('best60'): lsts['best60'] = '%.1f%% %#x %dB %s' % (ev['best60'][0], ev['best60'][1], ev['best60'][2], ev['best60'][3][:28])
    comp = 'asm' if path.lower().endswith('.asm') else ('ok' if obj else 'FAIL')
    rows.append((n in swapped, v, rel, comp, srch, exm, sum(b for _, b, _, _, _ in unst), len(lits), pres, dict(lsts), dict(labels.get(n, {})), unst[:3]))

print('darkstar sources: %d (.cpp/.c/.asm, obs/Unused included); Tools %d and 3DMax %d files left out (separate programs)'
      % (len(srcs), outside['Tools'], outside['3DMax']))
print('compiled %d, failed %d, asm %d; swapped %d' % (sum(r[3] == 'ok' for r in rows), sum(r[3] == 'FAIL' for r in rows),
      sum(r[3] == 'asm' for r in rows), sum(r[0] for r in rows)))
print('\nNOT SWAPPED, by verdict (bytes searched / exact in matching / in unstarted; literals present of total; users of the strings; '
      'match_status labels of the file by status, bytes)')
order = ['LEAD', 'MATCHED-STRINGS', 'ABSENT?', 'NO-EVIDENCE', 'ASM-SCAN', 'VIA-OTHER']
for v in order:
    sel = [r for r in rows if not r[0] and r[1] == v]
    print('== %s: %d files' % (v, len(sel)))
    if v == 'VIA-OTHER' and not ALL: print('   ' + ', '.join(os.path.basename(r[2]) for r in sel)); continue
    for r in sorted(sel, key=lambda r: -(r[6] + r[4])):
        u = ' '.join('%#x %dB %s %s' % (a, b, k, tu.replace('class:', 'c:')[:32]) for a, b, k, tu, _ in r[11])
        print('  %-44s %-4s bytes %6d/%6d/%5d  str %3d/%-3d users %-34s labels %s%s' % (r[2][-44:], r[3], r[4], r[5], r[6], r[8], r[7],
              str(r[9])[:150], r[10] or '-', ('\n      unstarted hits: ' + u) if u else ''))
if '--tools' in sys.argv:          # Tools and 3DMax: separate programs; strings only, files whose strings unstarted retail code uses
    print('\n== Tools/3DMax sources (strings only): files with a present string that unstarted or matching code uses'); tcount = collections.Counter()
    for dp, dn, fn in sorted(os.walk(T)):
        rel = os.path.relpath(dp, T).split(os.sep)
        if rel[0] not in ('Tools', '3DMax'): continue
        for f in sorted(fn):
            if f.lower().rsplit('.', 1)[-1] not in ('cpp', 'c'): continue
            pth = os.path.join(dp, f); lits = literals(pth); pres = 0; lsts = collections.Counter(); ex = []
            for l in lits:
                pp, st = string_users(l); pres += pp; lsts.update(st)
                if st: ex.append(l[:30])
            tcount['files'] += 1; tcount['with literals'] += bool(lits); tcount['with a present literal'] += bool(pres)
            if lsts: print('  %-56s str %3d/%-3d users %s  e.g. %s' % (os.path.relpath(pth, T)[-56:], pres, len(lits), dict(lsts), ex[:3]))
    print('   Tools/3DMax: %s' % dict(tcount))
g = [r for r in rows if r[0]]
bad = [r for r in g if r[1] in ('ABSENT?', 'NO-EVIDENCE') and r[3] != 'asm']
print('\nGATE: %d swapped files through the same evidence: %s; ABSENT?/NO-EVIDENCE among the compiled-or-failed: %d, of them %d that compile %s'
      % (len(g), dict(collections.Counter(r[1] for r in g)), len(bad), sum(r[3] == 'ok' for r in bad),
         ['%s(%s)' % (os.path.basename(r[2]), r[3]) for r in bad][:25]))
if ALL:
    for r in sorted(g, key=lambda r: r[1]): print('  swapped %-12s %s' % (r[1], r[2]))
