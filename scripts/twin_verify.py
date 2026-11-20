"""Re-verify a twin job's SAME-SHAPE claims (work/twins/results.csv) with try_func.py, and keep the job's source in recon/twins/.
usage: .venv/bin/python -I scripts/twin_verify.py JOB    (e.g. job01) -> one summary line; lists claims that do not hold"""
import csv, os, re, shutil, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(ROOT); J = sys.argv[1]; PY = ROOT + '/.venv/bin/python'
src = 'work/twins/%s/code/%s.cpp' % (J, J)
if not os.path.exists(src): sys.exit('%s: no source %s' % (J, src))
subprocess.run([PY, '-I', 'scripts/try_func.py', src, 'x', '0x401000'], capture_output=True)      # (re)builds work/twins/obj/J.obj
out = subprocess.run([PY, '-I', 'scripts/objdis.py', 'work/twins/obj/%s.obj' % J, '--head', '0'], capture_output=True, text=True).stdout
syms = [l.split()[3] for l in out.splitlines() if len(l.split()) > 3]
sizes = {m.group(1): int(m.group(2)) for m in re.finditer(r'^## target (0x[0-9a-f]+) \((\d+) B\)', open('work/twins/jobs/%s.md' % J).read(), re.M)}
rows = [r for r in csv.DictReader(open('work/twins/results.csv')) if r['job'] == J]
ok = 0; bad = []; okb = 0
for r in rows:
    if r['verdict'] != 'SAME-SHAPE': continue
    gn = r['guessed_name']; meth = gn.split('::')[-1].split('(')[0].strip(); cls = gn.split('::')[-2] if '::' in gn else ''
    cand = ([s for s in syms if '$bdtr' in s and cls in s] if meth.startswith('~') else []) or [s for s in syms if '@%s$' % meth in s] or [s for s in syms if meth and meth in s]
    hit = None
    for sym in cand[:4]:
        for sz in (sizes.get(r['addr'], 0) + d for d in (0, 4, 8, 12)):
            v = subprocess.run([PY, '-I', 'scripts/try_func.py', src, sym, r['addr'], str(sz)], capture_output=True, text=True).stdout
            if v.startswith('SAME-SHAPE'): hit = sz; break
        if hit: break
    if hit: ok += 1; okb += hit
    else: bad.append('%s %s' % (r['addr'], gn))
os.makedirs('recon/twins', exist_ok=True); shutil.copyfile(src, 'recon/twins/%s.cpp' % J); shutil.copyfile('work/twins/results.csv', 'recon/twins/results.csv')
same = open(src, 'rb').read() == open('recon/twins/%s.cpp' % J, 'rb').read()
n = len(rows); c = sum(1 for r in rows if r['verdict'] == 'SAME-SHAPE')
print('%s: %d rows, %d claimed SAME-SHAPE, %d confirmed (%d B), %d not confirmed; tries %d; kept in recon/twins (%s)' % (
    J, n, c, ok, okb, len(bad), sum(int(r['tries'] or 0) for r in rows), 'read back equal' if same else 'COPY DIFFERS'))
for b in bad: print('  not confirmed:', b)
