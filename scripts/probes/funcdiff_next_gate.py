"""Gate for scripts/funcdiff.py (and try_func.py), 2026-12-06: old = scripts/funcdiff_old.py, new = scripts/funcdiff.py.
[2026-12-06, after the tools were adopted: NEW is scripts/X.py, OLD is scripts/X_old.py, which is not in the repository: `git show ddc9ffab:scripts/X.py > scripts/X_old.py` for X in funcdiff, try_func.]
usage: .venv/bin/python -I scripts/probes/funcdiff_next_gate.py [--quick]      (--quick: 300 EXACT rows, no draft_classes sweep)
One line per check, last lines "left out: ..." and "GATE PASSED" / "GATE FAILED (n)". Scratch: work/t191/funcdiff/ (SS_WORK is honoured).
 (a) regression, the rows of funcdiff_reloc_gate.py (tables/tu_report.csv rows with address and size and an object work/m4/FILE.obj):
     2,000 EXACT rows (every k-th): each must read `identical after normalisation` under the new tool; one that does not is listed with
     its line (a row that was not identical under the old tool either is only counted; a new one passes only when the new tool names bytes that really differ: "same instructions, bytes differ" line printed, listed);
     all DIFF rows: a percentage that moves is listed with its cause (ret = the function ends in `ret N`, defect 1; pad = zero padding
     after a ret/jmp decoded out of step, defect 5; OTHER = a failure).
 (b) the named cases: tbarCallback 0x5a0f18 100% at -S; the three size cases (MissionEditor onCommand, SimPlanet load: byte-equal in
     work/m4, they print identical; GuiPhoneList removeEntry compiled from source: prints the new line and try_func_next the word
     SAME-INSTRUCTIONS); `| head -3` leaves no traceback; the selfrel note appears when the pass is made to fail; polyBSPClip intersect
     decodes in step (the call after `ret 4` is a call row).
 (c) --json of old and new on 50 EXACT rows: equal apart from the added keys (aligned_identical, byte_diffs, size_delta, notes); a row
     that differs through defect 1 or 5 is counted apart.
 (d) time on 200 calls, old and new alternating: new at most 5% slower.
 (f) --batch FILE (defect 6): same JSON as single calls, a bad line is an error object.
 (e) draft_classes.csv (380 rows): strict / -s / -S percentage, old against new tool, each row that changes is printed (needs the
     sources to compile: 3 at a time; compile failures are counted in the last line).
Leaves out (last line, counted): rows without address, size or object; EXACT rows not picked; draft rows without a compile or symbol."""
import csv, json, os, re, subprocess, sys, time
from concurrent.futures import ThreadPoolExecutor
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); PY = ROOT + '/.venv/bin/python'
sys.path.insert(0, ROOT + '/scripts')
OLD, NEW = ROOT + '/scripts/funcdiff_old.py', ROOT + '/scripts/funcdiff.py'
SW = os.path.join(ROOT, os.environ.get('SS_WORK', 'work/t191/funcdiff')); os.makedirs(SW, exist_ok=True)
quick = '--quick' in sys.argv
fails = []; dropped = {}
def run(script, args):
    p = subprocess.run([PY, '-I', script] + args, capture_output=True, text=True, cwd=ROOT); return p.stdout + p.stderr
def sim(o): m = re.search(r'similarity ([\d.]+)%', o); return float(m.group(1)) if m else None
def ident(o): return 'identical after normalisation' in o
def check(name, ok, detail=''):
    print('%-5s %s%s' % ('ok' if ok else 'FAIL', name, (': ' + detail) if detail else ''))
    if not ok: fails.append(name)
def drop(k, n=1): dropped[k] = dropped.get(k, 0) + n

# ---- (a)
allr = list(csv.DictReader(open(ROOT + '/tables/tu_report.csv')))
rows = [r for r in allr if r['retail_addr'] and r['retail_size'] and r['verdict'] in ('EXACT', 'DIFF') and os.path.exists('%s/work/m4/%s.obj' % (ROOT, r['file']))]
drop('EXACT/DIFF rows without address, size or object', sum(1 for r in allr if r['verdict'] in ('EXACT', 'DIFF')) - len(rows))
NE = 300 if quick else 2000
ex = [r for r in rows if r['verdict'] == 'EXACT']; n_all = len(ex); ex = ex[::max(1, len(ex) // NE)][:NE]; drop('EXACT rows not picked (every k-th)', n_all - len(ex))
df = [r for r in rows if r['verdict'] == 'DIFF']
def args(r): return ['%s/work/m4/%s.obj' % (ROOT, r['file']), r['symbol'], r['retail_addr'], r['retail_size']]
def defect(a, b):
    """old json a, new json b -> 'ret' (old read `c2 NN` as (bad) rows or the ret N tail differs: defect 1), 'pad' (the new one has a padding `db 0x0` row on either side: defect 5) or None"""
    if any(len(x['compiled']) > 1 and x['compiled'][-2][1:3] == ['(bad)', 'db 0xc2'] or len(x['retail']) > 1 and x['retail'][-2][1:3] == ['(bad)', 'db 0xc2'] for x in (a,)): return 'ret'
    if any(r[1] == 'db' and r[2] == '0x0' for r in b['compiled'] + b['retail']): return 'pad'
    last = [x[-1] for x in (b['compiled'], b['retail']) if x]
    if any(r[1] == 'ret' and r[2] for r in last): return 'ret'
    return None
def cause(r):
    a = args(r) + ['--json']; o, n = run(OLD, a), run(NEW, a)
    try: return defect(json.loads(o), json.loads(n)) or 'OTHER'
    except ValueError: return 'OTHER'
def both(r): a = args(r); return r, run(OLD, a), run(NEW, a)
cnt = {}; flagged = []; moved = []
with ThreadPoolExecutor(8) as tp:
    for r, oo, on in tp.map(both, ex):
        if ident(on): cnt['EXACT identical'] = cnt.get('EXACT identical', 0) + 1; continue
        bl = [l for l in on.splitlines() if l.startswith('same instructions, bytes differ')]
        flagged.append((r, oo, on, bl))
    for r, oo, on in tp.map(both, df):
        a, b = sim(oo), sim(on)
        if a == b and ident(oo) == ident(on): cnt['DIFF same'] = cnt.get('DIFF same', 0) + 1; continue
        moved.append((r, a, b, cause(r)))
for r, oo, on, bl in flagged:
    print('  EXACT row not identical: %s %s: old %s new %s | %s' % (r['file'], r['symbol'][:50], sim(oo), sim(on), bl[0][:200] if bl else on.splitlines()[-1][:120] if on.strip() else 'no output'))
prev = sum(1 for _, oo, _, _ in flagged if not ident(oo))
check('(a) EXACT rows: %d checked, %d identical, %d not identical (%d of them already not identical under the old tool: tu_report EXACT but the compare shows data decoded as code; the rest must carry a bytes line)' % (len(ex), cnt.get('EXACT identical', 0), len(flagged), prev),
      all(bl or not ident(oo) for _, oo, _, bl in flagged))
for r, a, b, k in moved: print('  DIFF row moved [%s]: %s %s: %s -> %s' % (k, r['file'], r['symbol'][:50], a, b))
kc = {}
for m in moved: kc[m[3]] = kc.get(m[3], 0) + 1
check('(a) DIFF rows: %d checked, %d same, %d moved %s; OTHER must be 0' % (len(df), cnt.get('DIFF same', 0), len(moved), kc),
      not any(k == 'OTHER' for _, a, b, k in moved))

# ---- (b)
o = run(NEW, [ROOT + '/work/m4/toolPlugin.obj', 'tbarCallback', '0x5a0f18', '244', '-S']); old = run(OLD, [ROOT + '/work/m4/toolPlugin.obj', 'tbarCallback', '0x5a0f18', '244', '-S'])
check('(b1) tbarCallback 0x5a0f18 at -S: old %s -> new %s' % (sim(old), sim(o)), sim(o) == 100.0)
for f, s_, ad, sz in (('MissionEditor', 'onCommand', '0x69dbfc', '4615'), ('simPlanet', '@SimPlanet@load', '0x692950', '1298')):
    o = run(NEW, ['%s/work/m4/%s.obj' % (ROOT, f), s_, ad, sz]); b = re.search(r'compiled (\d+) B.*retail \w+, (\d+) B', o)
    check('(b2) %s %s: sizes %s, byte-equal (work/m4 object)' % (f, s_, b.groups() if b else '?'), ident(o) and b and b.group(1) == b.group(2))
os.environ['SS_WORK'] = os.path.relpath(SW, ROOT)
p = subprocess.run([PY, '-I', ROOT + '/scripts/try_func.py', ROOT + '/recon/program/code/simGuiPhoneList.cpp', 'removeEntry', '0x4e6cf4'], capture_output=True, text=True, cwd=ROOT)
l = p.stdout.splitlines()
check('(b3) GuiPhoneList removeEntry via try_func_next: %s' % (' / '.join(x[:150] for x in l[:2]) or p.stderr[-200:]),
      bool(l) and l[0].startswith('SAME-INSTRUCTIONS') and '2 jump(s) near here, short in retail at +0x1e +0x2e' in ' '.join(l) and p.returncode == 4)
p = subprocess.run('%s -I %s %s/work/cov/all/MissionEditor.obj onCommand 0x69dbfc 4615 -C 5000 | (sleep 1; head -3 >/dev/null) 2>&1 | grep -c Traceback' % (PY, NEW, ROOT), shell=True, capture_output=True, text=True)
p0 = subprocess.run('%s -I %s %s/work/cov/all/MissionEditor.obj onCommand 0x69dbfc 4615 -C 5000 | (sleep 1; head -3 >/dev/null) 2>&1 | grep -c Traceback' % (PY, OLD, ROOT), shell=True, capture_output=True, text=True)
check('(b4) piped into a reader that quits: tracebacks old %s, new %s' % (p0.stdout.strip(), p.stdout.strip()), p.stdout.strip() == '0')
stub = ("import sys,types,runpy; m=types.ModuleType('obj_externs'); n=[0]\n"
        "def f(o):\n    n[0]+=1\n    if n[0]==1: raise OSError('stub: pass made to fail')\n    return []\n"
        "m.fixups=f; sys.modules['obj_externs']=m; sys.argv=['x']+sys.argv[1:]; runpy.run_path(%r, run_name='__main__')" % NEW)
p = subprocess.run([PY, '-I', '-c', stub, ROOT + '/work/m4/polyBSPClip.obj', 'intersect', '0x602150', '246'], capture_output=True, text=True, cwd=ROOT)
check('(b5) selfrel pass made to fail prints its line', 'selfrel pass: not run (OSError: stub: pass made to fail)' in p.stdout, (p.stdout.splitlines() or [''])[1][:100] if len(p.stdout.splitlines()) > 1 else p.stderr[-100:])
j = json.loads(run(NEW, [ROOT + '/work/m4/polyBSPClip.obj', 'intersect', '0x602150', '246', '--json']))
check('(b6) polyBSPClip intersect: call row after `ret 4`, old selfrel patch not needed', j['compiled'][-2][1] == 'call' and j['aligned_identical'] and not j['byte_diffs'],
      'rows %s' % [r[1] for r in j['compiled'][-4:]])

# ---- (c)
ADDED = ('aligned_identical', 'byte_diffs', 'size_delta', 'notes')
def jj(r):
    a = args(r) + ['--json']; return r, json.loads(run(OLD, a)), json.loads(run(NEW, a))
same = ret_only = bad = 0
with ThreadPoolExecutor(8) as tp:
    for r, a, b in tp.map(jj, ex[::max(1, len(ex) // 50)][:50]):
        if {k: v for k, v in b.items() if k not in ADDED} == a: same += 1
        elif defect(a, b): ret_only += 1
        else: bad += 1; print('  json differs: %s %s' % (r['file'], r['symbol'][:50]))
check('(c) --json old vs new on 50 EXACT rows: %d equal apart from added keys, %d differ through defect 1 (ret N tail) or 5 (padding row), %d other' % (same, ret_only, bad), bad == 0)

# ---- (d)
sample = ex[:200]; t = [0.0, 0.0]
for r in sample:
    for k, sc in enumerate((OLD, NEW)):
        t0 = time.time(); run(sc, args(r)); t[k] += time.time() - t0
check('(d) time on %d calls (alternating): old %.1f s, new %.1f s (%+.1f%%)' % (len(sample), t[0], t[1], 100 * (t[1] / t[0] - 1)), t[1] <= 1.05 * t[0])

# ---- (f) --batch: the same objects as 40 single --json calls, in order; one bad line is an error object, not a crash
bf = SW + '/batch_gate.txt'; sel = ex[:40]
open(bf, 'w').write('\n'.join(' '.join(args(r)) for r in sel) + '\nnosuch.obj sym 0x400000\n')
t0 = time.time(); bo = run(NEW, ['--batch', bf]); tb = time.time() - t0
t0 = time.time(); one = [json.loads(run(NEW, args(r) + ['--json'])) for r in sel]; ts = time.time() - t0
bl = [l for l in bo.splitlines() if l.startswith('{')]
check('(f) --batch on %d rows + 1 bad line: json equal to single calls %s, error object %s; time batch %.1f s, single %.1f s' % (len(sel), [json.loads(l) for l in bl[:-1]] == one, 'error' in (bl[-1] if bl else ''), tb, ts),
      [json.loads(l) for l in bl[:-1]] == one and bool(bl) and 'error' in bl[-1] and 'batch: %d line(s), 1 error(s)' % (len(sel) + 1) in bo)

# ---- (e)
if not quick:
    import calibrate as c
    dr = list(csv.DictReader(open(ROOT + '/tables/draft_classes.csv'))); srcs = sorted({r['file'] for r in dr}); objs = {}
    def comp(i_s):
        i, s = i_s
        if not os.path.exists(ROOT + '/' + s): return s, None
        for _ in (1, 2):
            try: return s, c.compile_at(ROOT + '/' + s, '%s/dc/%d' % (SW, i), c.SETS['base'] if hasattr(c, 'SETS') else c.BASE)
            except subprocess.TimeoutExpired: pass
        return s, None
    with ThreadPoolExecutor(3) as tp: objs = dict(tp.map(comp, list(enumerate(srcs))))
    def three(r):
        ob = objs.get(r['file'])
        if not ob: return r, None, None
        a = [ob, r['symbol'], r['addr'], r['size']]
        return r, [sim(run(OLD, a + f)) for f in ([], ['-s'], ['-S'])], [sim(run(NEW, a + f)) for f in ([], ['-s'], ['-S'])]
    ch = n = 0
    with ThreadPoolExecutor(8) as tp:
        for r, a, b in tp.map(three, dr):
            if a is None: drop('draft rows without a compiled object'); continue
            if None in a or None in b: drop('draft rows without a percentage (symbol missing or error)'); continue
            n += 1
            if a != b: ch += 1; print('  draft row changed: %s %s strict/-s/-S %s -> %s' % (r['addr'], r['name'][:40], a, b))
    check('(e) draft_classes.csv: %d of %d rows compared, %d change their strict/-s/-S percentage' % (n, len(dr), ch), True)
print('left out: ' + ', '.join('%s %d' % kv for kv in sorted(dropped.items())) + '; compile/timeouts handled: retried once')
print('GATE PASSED' if not fails else 'GATE FAILED (%d)' % len(fails))
