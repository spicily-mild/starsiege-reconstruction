#!/usr/bin/env python3
"""Probe: compile several recon files in ONE bcc32 process, as Dynamix's makefile did, and show the last file's functions.

usage (repo root): .venv/bin/python -I scripts/probes/multi_compile.py [--out DIR] [--flags 'EXTRA'] [--fn NAME ...] SRC1 [SRC2 ...]
  SRC...   recon files of ONE library folder (recon/<lib>/code/x.cpp), in the order they are to be compiled; the last is the target
  --fn     substrings of function names of the target to show (default: every function): size and the first frame instruction
  --flags  extra compiler flags after the calibrated set (calibrate.BASE)
Why: tribes/darkstar/makes/BORLAND.MAK compiles every out-of-date .cpp of a library with one command
(`$(CPPFLAGS) ... -c -H=$(PCH) -Hu $(SRC)`, SRC = all of them, in the order of the library makefile's object list), while our
pipeline starts one compiler per file (calibrate.compile_at). Quirk C10 (phantom stack space) depends on compiler state, so the
files compiled before a file in the same process may decide it. The objects go to DIR (default work/multi); never work/m4.
GATE (2026-11-22): with one SRC it must print what a single compile gives (toolPlugin.cpp: tbarCallback 272 B frame 0x104,
FlistToolButtons 252 B frame 0x14).
"""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c
a = sys.argv[1:]
def opt(k, default=None):
    if k in a:
        i = a.index(k); v = a[i + 1]; del a[i:i + 2]; return v
    return default
out = os.path.abspath(opt('--out', ROOT + '/work/multi')); extra = opt('--flags', '')
fns = []
while '--fn' in a: fns.append(opt('--fn'))
if not a: sys.exit(__doc__)
if out == ROOT + '/work/m4': sys.exit('not into work/m4')
srcs = [os.path.abspath(s) for s in a]
cwd = os.path.dirname(os.path.dirname(srcs[0]))
assert all(os.path.dirname(os.path.dirname(s)) == cwd for s in srcs), 'all sources must lie in one library folder'
os.makedirs(out, exist_ok=True)
args = []
for s in srcs:
    sub = os.path.basename(os.path.dirname(s))
    args.append(('code' if sub.lower() == 'code' else sub) + '\\' + os.path.basename(s))
    o = '%s/%s.obj' % (out, os.path.basename(s).rsplit('.', 1)[0])
    if os.path.exists(o): os.remove(o)
inc = ';'.join(os.path.relpath(p, cwd) for p in c.glob_inc())
cmd = [c.BCC] + (c.BASE + ' ' + extra).split() + ['-I' + inc, '-c', '-n' + os.path.relpath(out, cwd).replace('/', '\\')] + args
p = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True, timeout=1800)
open(out + '/multi.log', 'w').write((p.stdout + p.stderr).replace('\r', ''))
made = [s for s in srcs if os.path.exists('%s/%s.obj' % (out, os.path.basename(s).rsplit('.', 1)[0]))]
print('%d of %d files compiled in one process (log %s)' % (len(made), len(srcs), os.path.relpath(out + '/multi.log', ROOT)))
obj = '%s/%s.obj' % (out, os.path.basename(srcs[-1]).rsplit('.', 1)[0])
if not os.path.exists(obj): sys.exit('the target did not compile')
lst = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/objdis.py', obj, '--head', '6'], capture_output=True, text=True).stdout
for l in lst.split('\n'):
    m = re.match(r'\s*[0-9a-f]+\s+(\d+) B\s+(@\S+)\s+(.*)$', l)
    if not m or (fns and not any(f in m.group(2) for f in fns)): continue
    fr = '-'
    for ins in m.group(3).split('|'):
        k = re.search(r'add esp, (-?0x[0-9a-f]+)', ins)
        if k:
            v = int(k.group(1), 16); fr = '0x%x' % (-v if v < 0 else (1 << 32) - v); break
    print('  %-58s %5s B  frame %s' % (m.group(2)[:58], m.group(1), fr))
