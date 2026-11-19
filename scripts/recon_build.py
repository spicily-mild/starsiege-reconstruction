"""Compile a file of the private reconstruction tree (recon/) with the calibrated BC5.02 flags and the Tribes include paths.

usage: .venv/bin/python scripts/recon_build.py recon/sim/WinTools.cpp [outdir=work/m4]   -> <outdir>/<name>.obj (log beside it)
Flags: calibrate.BASE (the Tribes BORLAND.MAK set without -v). Includes: calibrate.glob_inc(). Compiled from the library folder as
`code\\<file>.cpp` (calibrate.compile_at), so recon/ mirrors that layout: recon/<library>/code/<file>.cpp."""
import sys, os, subprocess
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
M4R = os.environ.get('SS_WORK', 'work/m4').rstrip('/'); M4 = os.path.join(ROOT, M4R)   # per-agent work folder (HARNESS: parallel agents)
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c
src = os.path.abspath(sys.argv[1]); out = os.path.abspath(sys.argv[2] if len(sys.argv) > 2 else M4)
obj = c.compile_at(src, out, c.BASE)
print(obj or 'FAILED (see %s/%s.log)' % (out, os.path.basename(src).rsplit('.', 1)[0])); sys.exit(0 if obj else 1)
