#!/usr/bin/env python3
"""navm helper: try function-body variants. usage: vtry.py CPP START_MARK END_MARK SYM ADDR VARIANTS_FILE
Replaces the text between START_MARK (line start, kept) and END_MARK (next function's comment) with each variant
(variants separated by a line '=====', each starting with the function text), compiles via port_file + funcdiff, prints similarity.
Restores the original file at the end (the best variant is NOT applied; apply by hand)."""
import sys, subprocess, re, os
cpp, sm, em, sym, addr, vf = sys.argv[1:7]
ROOT = '/home/olli/claude/transfer/linux_kit/starsiege'
env = dict(os.environ, SS_WORK='work/navm', SS_SWAPS='work/navm/swaps.txt')
orig = open(ROOT + '/' + cpp).read()
a = orig.index(sm); b = orig.index(em, a)
res = []
for i, v in enumerate(open(vf).read().split('\n=====\n')):
    txt = orig[:a] + v.strip('\n') + '\n\n' + orig[b:]
    open(ROOT + '/' + cpp, 'w').write(txt)
    r = subprocess.run(['.venv/bin/python', '-I', 'scripts/recon_build.py', cpp], cwd=ROOT, env=env, capture_output=True, text=True)
    if r.returncode:
        print(i, 'COMPILE FAIL'); continue
    o = subprocess.run(['.venv/bin/python', '-I', 'scripts/funcdiff.py', 'work/navm/' + os.path.basename(cpp)[:-4] + '.obj', sym, addr, '-s'], cwd=ROOT, env=env, capture_output=True, text=True).stdout
    m = re.search(r'compiled (\d+) B.*?similarity ([\d.]+)%', o)
    print(i, m.group(2) if m else '?', m.group(1) if m else '', 'IDENTICAL' if 'identical after' in o else '')
open(ROOT + '/' + cpp, 'w').write(orig)
