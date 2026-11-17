"""Compile a file of the private reconstruction tree (recon/) with the calibrated BC5.02 flags and the Tribes include paths.

usage: .venv/bin/python scripts/recon_build.py recon/sim/WinTools.cpp [outdir=work/m4]   -> <outdir>/<name>.obj (log beside it)
Flags: calibrate.BASE (the Tribes BORLAND.MAK set without -v, plus the powf shim). Includes: calibrate.glob_inc()."""
import sys, os, subprocess
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c
src = os.path.abspath(sys.argv[1]); out = os.path.abspath(sys.argv[2] if len(sys.argv) > 2 else ROOT + '/work/m4')
os.makedirs(out, exist_ok=True)
obj = '%s/%s.obj' % (out, os.path.basename(src).rsplit('.', 1)[0])
if os.path.exists(obj): os.remove(obj)
inc = ';'.join(os.path.relpath(p, out) for p in sorted(c.glob_inc()))
p = subprocess.run([c.BCC] + c.BASE.split() + ['-I' + inc, '-c', '-n.', os.path.relpath(src, out)], cwd=out, capture_output=True, text=True, timeout=300)
open(obj[:-4] + '.log', 'w').write((p.stdout + p.stderr).replace('\r', ''))
print(obj if os.path.exists(obj) else 'FAILED (see %s.log)' % obj[:-4]); sys.exit(0 if os.path.exists(obj) else 1)
