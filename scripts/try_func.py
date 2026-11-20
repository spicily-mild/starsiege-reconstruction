"""One-command loop for cheap agents: compile SRC with the project flags and compare ONE function with retail.
usage: .venv/bin/python -I scripts/try_func.py SRC SYMBOL-SUBSTRING RETAIL_ADDR [RETAIL_SIZE] [-s|-S]
First line is the verdict: COMPILE-ERROR (first errors follow), NO-SYMBOL (the symbols the object has follow), SAME-SHAPE (identical
after normalising addresses: call/data targets are NOT checked here; the relink checks them later) or DIFF <similarity> (first hunks follow,
capped at 40 lines). The object goes to work/twins/obj/. SRC must live in a folder named `code` (Dynamix built from the library folder)."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); sys.path.insert(0, ROOT + '/scripts')
import calibrate as c
a = [x for x in sys.argv[1:] if not x.startswith('-')]; fl = [x for x in sys.argv[1:] if x in ('-s', '-S')]
if len(a) < 3: sys.exit(__doc__)
src, sym, addr = os.path.abspath(a[0]), a[1], a[2]
obj = c.compile_at(src, ROOT + '/work/twins/obj', c.SETS['base'] if hasattr(c, 'SETS') else c.BASE)
if not obj:
    log = open(ROOT + '/work/twins/obj/%s.log' % os.path.basename(src).rsplit('.', 1)[0], errors='replace').read()
    print('COMPILE-ERROR'); print('\n'.join([l for l in log.splitlines() if re.search(r'Error|Warning W8', l)][:8])); sys.exit(1)
p = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/funcdiff.py', obj, sym, addr] + a[3:4] + fl + ['-C', '1'],
                   capture_output=True, text=True, errors='replace')
out = (p.stdout + p.stderr).strip().splitlines()
if not out or 'no symbol' in ' '.join(out[:2]).lower() or 'not found' in ' '.join(out[:2]).lower():
    print('NO-SYMBOL'); print('\n'.join(out[:3]))
    ls = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/objdis.py', obj, '--head', '0'], capture_output=True, text=True).stdout
    print('symbols in the object:\n' + '\n'.join('  ' + l.split()[3] for l in ls.splitlines() if len(l.split()) > 3)[:1500]); sys.exit(1)
if any('identical after normalisation' in l for l in out): print('SAME-SHAPE  ' + out[0]); sys.exit(0)
m = re.search(r'similarity ([\d.]+)%', out[0]); print('DIFF %s%%' % (m.group(1) if m else '?')); print('\n'.join(out[:40]))
sys.exit(2)
