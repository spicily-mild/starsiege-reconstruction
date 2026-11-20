"""Re-verify a twin job's SAME-SHAPE claims (work/twins/results.csv) with try_func.py, and keep the job's source in recon/twins/.
usage: .venv/bin/python -I scripts/twin_verify.py JOB    (e.g. job01) -> one summary line; lists claims that do not hold"""
import csv, os, re, shutil, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(ROOT); J = sys.argv[1]; PY = ROOT + '/.venv/bin/python'
import glob
srcs = sorted(glob.glob('work/twins/%s/code/*.cpp' % J))                    # an agent may split a job over several files
if not srcs: sys.exit('%s: no source in work/twins/%s/code/' % (J, J))
symsrc = {}
for sf in srcs:
    subprocess.run([PY, '-I', 'scripts/try_func.py', sf, 'x', '0x401000'], capture_output=True)   # (re)builds work/twins/obj/<stem>.obj
    out = subprocess.run([PY, '-I', 'scripts/objdis.py', 'work/twins/obj/%s.obj' % os.path.basename(sf)[:-4], '--head', '0'], capture_output=True, text=True).stdout
    for l in out.splitlines():
        if len(l.split()) > 3: symsrc.setdefault(l.split()[3], sf)
syms = list(symsrc)
sizes = {m.group(1): int(m.group(2)) for m in re.finditer(r'^## target (0x[0-9a-f]+) \((\d+) B\)', open('work/twins/jobs/%s.md' % J).read(), re.M)}
rows = [r for r in csv.DictReader(open('work/twins/results.csv')) if r['job'] == J]
ok = 0; bad = []; okb = 0
for r in rows:
    if r['verdict'] != 'SAME-SHAPE': continue
    gn = r['guessed_name']; meth = gn.split('::')[-1].split('(')[0].strip(); cls = gn.split('::')[-2] if '::' in gn else ''
    cand = ([s for s in syms if '$bdtr' in s and cls in s] if meth.startswith('~') else []) or [s for s in syms if '@%s$' % meth in s] or [s for s in syms if meth and meth in s]
    hit = None
    for sym in cand:                                                  # every candidate: method names repeat across classes
        for sz in (sizes.get(r['addr'], 0) + d for d in (0, 4, 8, 12, 16, 20, 24, 28, 32)):
            v = subprocess.run([PY, '-I', 'scripts/try_func.py', symsrc[sym], sym, r['addr'], str(sz)], capture_output=True, text=True).stdout
            if v.startswith('SAME-SHAPE'): hit = sz; break
        if hit: break
    if hit: ok += 1; okb += hit
    else: bad.append('%s %s' % (r['addr'], gn))
os.makedirs('recon/twins', exist_ok=True); same = True
for sf in srcs:
    dst = 'recon/twins/%s%s' % ('' if len(srcs) == 1 else J + '_', os.path.basename(sf)) if os.path.basename(sf) != J + '.cpp' else 'recon/twins/%s.cpp' % J
    shutil.copyfile(sf, dst); same &= open(sf, 'rb').read() == open(dst, 'rb').read()
shutil.copyfile('work/twins/results.csv', 'recon/twins/results.csv')
n = len(rows); c = sum(1 for r in rows if r['verdict'] == 'SAME-SHAPE')
print('%s: %d rows, %d claimed SAME-SHAPE, %d confirmed (%d B), %d not confirmed; tries %d; kept in recon/twins (%s)' % (
    J, n, c, ok, okb, len(bad), sum(int(r['tries'] or 0) for r in rows), 'read back equal' if same else 'COPY DIFFERS'))
for b in bad: print('  not confirmed:', b)
