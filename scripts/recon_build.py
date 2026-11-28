"""Compile a file of the private reconstruction tree (recon/) with the calibrated BC5.02 flags and the Tribes include paths.

usage: .venv/bin/python scripts/recon_build.py recon/sim/WinTools.cpp [outdir=work/m4]   -> <outdir>/<name>.obj (log beside it)
Flags: calibrate.BASE (the Tribes BORLAND.MAK set without -v). Includes: calibrate.glob_inc(). Compiled from the library folder as
`code\\<file>.cpp` (calibrate.compile_at), so recon/ mirrors that layout: recon/<library>/code/<file>.cpp.
Exit 1 when the compile fails; the first five `Error`/`Fatal` lines of the log are printed before the FAILED line (2026-11-28)."""
import sys, os, subprocess
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
M4R = os.environ.get('SS_WORK', 'work/m4').rstrip('/'); M4 = os.path.join(ROOT, M4R)   # per-agent work folder (HARNESS: parallel agents)
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c
if len(sys.argv) < 2 or sys.argv[1].startswith('-'): print(__doc__); sys.exit(0 if sys.argv[1:2] in (['-h'], ['--help']) else 2)
src = os.path.abspath(sys.argv[1]); out = os.path.abspath(sys.argv[2] if len(sys.argv) > 2 else M4)
obj = c.compile_at(src, out, c.BASE)
if not obj:        # the compiler's errors on the terminal too (2026-11-28: a loop that grepped this output for "Error" saw nothing,
    log = '%s/%s.log' % (out, os.path.basename(src).rsplit('.', 1)[0])     # because they were only in the log; a full check failed)
    err = [l.rstrip() for l in open(log, errors='replace') if l.startswith(('Error', 'Fatal'))] if os.path.exists(log) else []
    for l in err[:5]: print(l[:220])
    if len(err) > 5: print('... %d more error lines in the log' % (len(err) - 5))
print(obj or 'FAILED (see %s/%s.log)' % (out, os.path.basename(src).rsplit('.', 1)[0])); sys.exit(0 if obj else 1)
