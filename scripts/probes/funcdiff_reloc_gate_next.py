"""[ADOPTED 2026-12-06 (190th): scripts/funcdiff.py IS the corrected tool now and scripts/funcdiff_reloc.py is gone; to run this gate again put the old one beside it: `git show e6ed40ab:scripts/funcdiff.py > scripts/funcdiff_old.py` and point OLD at it.]
Gate for scripts/funcdiff_reloc.py (retail fixups from the .reloc table, no range guess): old funcdiff.py against the new one.
usage: .venv/bin/python -I scripts/probes/funcdiff_reloc_gate.py --flips   (verdict flips: twins, draft_same_shape, functional)
       .venv/bin/python -I scripts/probes/funcdiff_reloc_gate.py [OLD=scripts/funcdiff.py] [NEW=scripts/funcdiff_reloc.py] [N_EXACT=2000] [N_DIFF=all] [--time N=200]
  Truth 1: tu_report.csv EXACT rows (every k-th, objects work/m4/FILE.obj) must print `identical after normalisation` under the new tool: any
           regression is listed. Truth 2: the DIFF rows: similarity old vs new; each row that moves is listed with its cause: `dispimm` (the old tool showed `mov dword ptr [global], imm32` as different: an old false diff, now gone), `value`
           (a hunk row where both sides hold a 6+ digit hex constant that differs: a masked value difference, intended) or `OTHER` (a defect to look at).
  Then the time of both tools on N calls (the new one may be at most 20 percent slower). Truth 3 (the blind spot: a float constant that
  differs) is built by hand under work/t190/funcdiff_reloc/blind/ and run by scripts/probes/funcdiff_reloc_gate.py --blind DIR... (see report).
  Leaves out (counted on the last line): EXACT/DIFF rows without a retail address or size, without an object in work/m4."""
import csv, os, re, subprocess, sys, time
from concurrent.futures import ThreadPoolExecutor
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); PY = ROOT + '/.venv/bin/python'
av = sys.argv[1:]
def run(script, args):
    return subprocess.run([PY, '-I', script] + args, capture_output=True, text=True, cwd=ROOT).stdout
def score(o):
    m = re.search(r'similarity ([\d.]+)%', o); return (float(m.group(1)) if m else None, 'identical' in o)
if '--blind' in av:                      # --blind OBJ SYMBOL ADDR [SIZE] ...: one case per quadruple group of args "OBJ:SYM:ADDR:SIZE"
    for a in av[av.index('--blind') + 1:]:
        o_, s_, ad, sz = a.split(':'); args = [o_, s_, ad, sz]
        old, new = run(ROOT + '/scripts/funcdiff.py', args), run(ROOT + '/scripts/funcdiff_reloc.py', args)
        print('%s old: %s | new: %s' % (s_[:40], 'IDENTICAL' if 'identical' in old else 'shows %s' % score(old)[0], 'IDENTICAL' if 'identical' in new else 'shows row, %s' % score(new)[0]))
        print('\n'.join(l for l in new.splitlines() if l.startswith('!'))[:600])
    sys.exit(0)
# 2026-12-06 (192nd): OLD = the funcdiff of before the 190th adoption (git show e6ed40ab:scripts/funcdiff.py > work/t192/target_sweep/funcdiff_old.py), NEW = the adopted funcdiff.py
OLD, NEW = ROOT + '/work/t192/target_sweep/funcdiff_old.py', ROOT + '/scripts/funcdiff.py'
SYMFIND = '--legacy-names' not in av        # symbols from scripts/symfind.py first; --legacy-names = the 190th's own name guess only (for the old-against-new run)
old, new = OLD, NEW
if '--flips' in av:                      # --flips: which present verdicts flip from identical to different (a: twins SAME-SHAPE in second_tier, b: draft_same_shape, c: functional at -S)
    sys.path.insert(0, ROOT + '/scripts'); import calibrate as c, glob
    SC = ROOT + '/work/t192/target_sweep/flips' + ('' if SYMFIND else '_legacy'); names = {r['addr']: r['best_name'] for r in csv.DictReader(open(ROOT + '/tables/function_names_retail.csv'))}
    last = {r['addr']: r for r in csv.DictReader(open(ROOT + '/recon/twins/results.csv'))}
    T = []                                # (set, addr, size, name, source file, level flags)
    for r in csv.DictReader(open(ROOT + '/tables/second_tier.csv')):
        if r['source'] == 'twin' and last.get(r['addr'], {}).get('verdict') == 'SAME-SHAPE': T.append(('a', r['addr'], r['size'], r['symbol'], 'recon/twins/%s.cpp' % r['file'], []))
    for f in glob.glob(ROOT + '/recon/notes/reports/open_ranges*2026-12-05.csv'):
        for r in csv.DictReader(open(f)):
            if r['state'] == 'draft_same_shape' and r['file'].endswith('.cpp'): T.append(('b', r['addr'], r['size'], r['name'], r['file'], []))
    for r in csv.DictReader(open(ROOT + '/tables/functional.csv')): T.append(('c', r['addr'], '', names.get(r['addr'], ''), r['file'], ['-S']))
    left = {}
    def bump(k): left[k] = left.get(k, 0) + 1
    srcs = sorted({t[4] for t in T}); objs = {}
    def comp(i_s):
        i, sfile = i_s; src = ROOT + '/' + sfile
        if not os.path.exists(src): return sfile, None
        try: return sfile, c.compile_at(src, '%s/%d' % (SC, i), c.SETS['base'] if hasattr(c, 'SETS') else c.BASE)
        except Exception: return sfile, None
    with ThreadPoolExecutor(3) as tp: objs = dict(tp.map(comp, list(enumerate(srcs))))
    def pubs(obj):
        pb, sg, fx, nm = c.parse_omf(obj); return [n for n in pb]
    def mangled(name):
        parts = re.sub(r'\(.*', '', name).strip().split('::'); parts = [x for x in parts if x]
        if not parts: return None
        if parts[-1].startswith('~'): parts[-1] = '$bdtr'
        elif len(parts) > 1 and parts[-1] == parts[-2]: parts[-1] = '$bctr'
        return '@' + '@'.join(parts) + '$'
    nsf = [0]
    def one(t):
        st, ad, sz, nm, sfile, fl = t; obj = objs.get(sfile)
        if not obj: return t, 'no object (missing file or compile error)', None, None
        nm = nm or names.get(ad, ''); pre = mangled(nm) if nm else None
        sf = None
        if SYMFIND:
            import symfind
            try: sf = symfind.find(obj, int(ad, 16), nm or None, int(sz) if sz else None, src=ROOT + '/' + sfile, placement=False)[0]
            except Exception: bump('symfind raised (old way used)')
        if sf: cand = [sf]; nsf[0] += 1
        elif not pre: return t, 'no name', None, None
        else: cand = None
        if cand is None: cand = [n for n in pubs(obj) if n.startswith(pre) or (pre.endswith('$') and ('@' + pre[1:-1].split('@')[-1] + '$') in n and pre.split('@')[1] in n)]
        if not cand: return t, 'no symbol %s' % pre, None, None
        best = None
        for sy in cand[:6]:
            a = [obj, sy, ad] + ([sz] if sz else []) + fl; oo, on = run(old, a), run(new, a)
            if best is None or (score(oo)[0] or 0) > (score(best[0])[0] or 0): best = (oo, on, sy)
        return t, None, best, cand
    cnt = {}
    with ThreadPoolExecutor(6) as tp:
        for t, why, best, cand in tp.map(one, T):
            if why: bump('%s: %s' % (t[0], why.split(' ')[0] + ' ' + why.split(' ')[1] if why.startswith('no ') else why)); print('SKIP', t[0], t[1], t[3][:50], '--', why[:60]); continue
            oo, on, sy = best; a, b = score(oo), score(on); k = (t[0], 'flip' if a[1] and not b[1] else 'same' if a == b else 'moved')
            cnt[k] = cnt.get(k, 0) + 1
            print('ROW', t[0], t[1], sy[:60], k[1], a, b)
            if k[1] != 'same': print('%s %s %s %s: old %s new %s | %s' % (k[1].upper(), t[0], t[1], sy[:50], a, b, ' // '.join(l[:90] for l in on.splitlines() if l.startswith('!'))[:260]))
    print(sorted(cnt.items())); print('symbols by symfind: %d' % nsf[0]); print('left out: ' + ', '.join('%s %d' % kv for kv in sorted(left.items())) + '; rows total %d' % len(T)); sys.exit(0)
tm = 200
if '--time' in av: k = av.index('--time'); tm = int(av[k + 1]); del av[k:k + 2]
old = av[0] if len(av) > 0 else ROOT + '/scripts/funcdiff.py'; new = av[1] if len(av) > 1 else ROOT + '/scripts/funcdiff_reloc.py'
NE = int(av[2]) if len(av) > 2 else 2000; ND = int(av[3]) if len(av) > 3 else 10**9
allr = list(csv.DictReader(open(ROOT + '/tables/tu_report.csv')))
rows = [r for r in allr if r['retail_addr'] and r['retail_size'] and r['verdict'] in ('EXACT', 'DIFF') and os.path.exists('%s/work/m4/%s.obj' % (ROOT, r['file']))]
dropped = {'EXACT/DIFF without addr, size or object': sum(1 for r in allr if r['verdict'] in ('EXACT', 'DIFF')) - len(rows)}
ex = [r for r in rows if r['verdict'] == 'EXACT']; dropped['EXACT not picked (every k-th)'] = len(ex); ex = ex[::max(1, len(ex) // NE)][:NE]; dropped['EXACT not picked (every k-th)'] -= len(ex)
df = [r for r in rows if r['verdict'] == 'DIFF']; dropped['DIFF beyond N'] = max(0, len(df) - ND); df = df[:ND]
def args(r): return ['%s/work/m4/%s.obj' % (ROOT, r['file']), r['symbol'], r['retail_addr'], r['retail_size']]
def cause(o, oo=''):
    """a hunk row (!) with a 6+ digit hex constant on both sides, the constants differing: a masked value difference"""
    if re.search(r'^!.*\[0\], (0x[0-9a-f]+)\s*\|.*\[0x[0-9a-f]+\], \1\s*$', oo, re.M): return 'dispimm'   # old: false diff on `mov [global], imm32`
    for l in o.splitlines():
        if l.startswith('!') and '|' in l:
            a, b = l.split('|', 1); ca, cb_ = re.findall(r'0x[0-9a-f]{6,}', a), re.findall(r'0x[0-9a-f]{6,}', b)
            if ca and cb_ and ca != cb_: return 'value'
    return 'OTHER'
def both(r):
    a = args(r); return r, run(old, a), run(new, a)
cnt = {}
with ThreadPoolExecutor(8) as tp:
    for r, oo, on in tp.map(both, ex + df):
        a, b = score(oo), score(on); k = r['verdict']
        if a == b: cnt[(k, 'same')] = cnt.get((k, 'same'), 0) + 1; continue
        kind = ('fixed' if b[1] else 'REGRESSION') if k == 'EXACT' else ('up' if (b[0] or 0) > (a[0] or 0) else 'down') + '/' + cause(on, oo)
        cnt[(k, kind)] = cnt.get((k, kind), 0) + 1
        print('%s %s %s %s: %s -> %s' % (kind, k, r['file'], r['symbol'][:50], a, b))
print(sorted(cnt.items()))
sample = (ex + df)[:tm]; t = {}
for nm, sc in (('old', old), ('new', new)):
    t0 = time.time()
    for r in sample: run(sc, args(r))
    t[nm] = time.time() - t0
print('time on %d calls: old %.1f s, new %.1f s (%+.1f%%)' % (len(sample), t['old'], t['new'], 100 * (t['new'] / t['old'] - 1)))
print('left out: ' + ', '.join('%s: %d' % kv for kv in dropped.items()))
