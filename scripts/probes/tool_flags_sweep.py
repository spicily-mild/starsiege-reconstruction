#!/usr/bin/env python3
"""Probe: with which compiler options was a Dynamix tool binary built? Compiles one recon file once per flag set and counts how
many of its functions are found whole in each tool binary (tool_compare.py does both steps; the binaries are read, never run).

usage (repo root): .venv/bin/python -I scripts/probes/tool_flags_sweep.py SRC EXE [EXE...] [--set 'FLAGS' ...]
  SRC   a recon file that is byte-exact in retail and that the tools contain (blkstrm.cpp, filrstrm.cpp, volstrm.cpp)
  --set an extra flag set to try (may repeat); the built-in sets are the release flags, the calibrated debug flags
        (tool_compare.DEBUG_FLAGS) and one-option changes of them
Prints one row per flag set: `found/total` (functions with at least 16 fixed bytes) per binary. Objects go to work/dbg_sweep/N.
GATE (2026-11-22): blkstrm.cpp with the calibrated debug flags must print 13/21 for picaTool.exe of the tribes.tools zip
(what tool_compare.py prints by itself). Made for dBshow.exe (1998-09-11), which that flag set does not reproduce (2/21).
"""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
a = sys.argv[1:]
extra = []
while '--set' in a:
    i = a.index('--set'); extra.append(a[i + 1]); del a[i:i + 2]
if len(a) < 2:
    sys.exit(__doc__)
src, exes = a[0], a[1:]
D = '-v -vi- -pc -DDEBUG -x -Od -k -r-'
SETS = [('release (calibrated retail flags)', ' '), ('release -DDEBUG', '-DDEBUG'), ('calibrated debug', D),
        ('debug, -r (register variables)', D.replace(' -r-', '')), ('debug, no -Od', D.replace(' -Od', '')),
        ('debug, -O2', D.replace('-Od', '-O2')), ('debug, -pr', D.replace('-pc', '-pr')), ('debug, no -k', D.replace(' -k', ' -k-')),
        ('debug, -x-', D.replace(' -x ', ' -x- ')), ('debug, no -v', D.replace('-v -vi- ', '')), ('debug, -vi', D.replace('-vi-', '-vi')),
        ('debug, no -DDEBUG', D.replace(' -DDEBUG', ''))] + [('--set %s' % s, s) for s in extra]
tc = [ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/tool_compare.py']
print('%-36s %s' % (os.path.basename(src), '  '.join('%-16s' % os.path.basename(e)[:16] for e in exes)))
for n, (label, flags) in enumerate(SETS):
    out = '%s/work/dbg_sweep/%d' % (ROOT, n)
    os.makedirs(out, exist_ok=True)
    r = subprocess.run(tc + ['--compile', src, '--flags', flags, '--out', out], capture_output=True, text=True, cwd=ROOT)
    obj = r.stdout.strip().split('\n')[-1] if r.stdout.strip() else ''
    cells = []
    for e in exes:
        if not obj.endswith('.obj') or not os.path.exists(obj):
            cells.append('compile failed'); continue
        q = subprocess.run(tc + [obj, e, '--quiet'], capture_output=True, text=True, cwd=ROOT).stdout
        m = re.search(r'at least 16 fixed bytes: (\d+) of (\d+)', q)
        cells.append('%s/%s' % m.groups() if m else '?')
    print('%-36s %s' % (label, '  '.join('%-16s' % c for c in cells)))
