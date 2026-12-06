#!/usr/bin/env python3
"""Gate for cpp_permuter.py's skipped-candidate handling (2026-12-06): plant bcc32 timeouts and see that the run goes on and counts them.

usage (repo root): .venv/bin/python -I scripts/probes/permuter_timeout_gate.py FILE FUNC SYMBOL ADDR
  e.g. work/w67/blip_c.cpp "blipCompare(" blipCompare 0x54d448   (any draft that compiles and still differs)
Case 1: the 2nd and 5th compile raise subprocess.TimeoutExpired -> the run must print its `best:` line and `bcc32 timeout 2`.
Case 2: the 1st compile (the unchanged file) times out once -> one retry, then the run goes on (a `round 1` line).
Both run with --depth 1 --max 6 into work/perm_gate_timeout/ (nothing is kept). Prints PASS/FAIL per case; exit 1 on a FAIL.
Leaves out: a real 300 s timeout is not waited for (the exception is planted at calibrate.compile_at)."""
import io, os, subprocess, sys, contextlib
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); sys.path.insert(0, ROOT + '/scripts')
import cpp_permuter as p
if len(sys.argv) != 5: sys.exit(__doc__)
real = p.c.compile_at
def run(bad):
    n = [0]
    def fake(*a, **k):
        n[0] += 1
        if n[0] in bad: raise subprocess.TimeoutExpired('bcc32', 300)
        return real(*a, **k)
    p.c.compile_at = fake
    for k in p.SKIP: p.SKIP[k] = 0
    sys.argv = ['cpp_permuter.py'] + sys.argv[1:5] + ['--depth', '1', '--max', '6', '--out', ROOT + '/work/perm_gate_timeout']
    buf = io.StringIO()
    try:
        with contextlib.redirect_stdout(buf): p.main()
    except SystemExit as e: buf.write('EXIT %s\n' % e)
    except Exception as e: buf.write('TRACEBACK %r\n' % e)
    return buf.getvalue()
argv = sys.argv[:]
ok = True
o = run({2, 5}); sys.argv = argv[:]
c1 = 'best:' in o and 'bcc32 timeout 2' in o and 'TRACEBACK' not in o
print('case 1 (2nd and 5th compile time out): %s' % ('PASS' if c1 else 'FAIL')); print('   ' + '\n   '.join(o.strip().splitlines()[-4:]))
o = run({1}); sys.argv = argv[:]
c2 = 'one more try' in o and 'round 1' in o and 'TRACEBACK' not in o and 'EXIT' not in o
print('case 2 (the unchanged file times out once): %s' % ('PASS' if c2 else 'FAIL')); print('   ' + '\n   '.join(o.strip().splitlines()[:3]))
sys.exit(0 if c1 and c2 else 1)
