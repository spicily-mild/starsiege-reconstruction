#!/usr/bin/env python3
"""pv.py FILE VARIANTS GREP -- like scripts/try_variants.py but every old text may occur many times (replace all).
VARIANTS: blocks starting '@@ label'; inside a block pairs of text separated by a line '=====' (old, new), pairs separated by a line '-----'.
With env FD="SYMBOL 0xADDR" prints the funcdiff header line of that function instead of grep rows. Prints, per variant, the port_file rows matching the regex GREP. Restores FILE at the end. Run from the repo root with SS_WORK set."""
import sys, re, subprocess, os
f, vf, grep = sys.argv[1:4]
orig = open(f).read()
blocks = re.split(r'^@@ ?(.*)$', open(vf).read(), flags=re.M)[1:]
try:
    for label, body in zip(blocks[0::2], blocks[1::2]):
        s = orig
        for pair in body.strip('\n').split('\n-----\n'):
            if '=====' not in pair: continue
            old, new = pair.split('\n=====\n') if '\n=====\n' in pair else (pair.split('\n=====')[0], '')
            old = old.strip('\n'); new = new.strip('\n')
            if old not in s: print('  [warn] old text not found in', label); 
            s = s.replace(old, new)
        open(f, 'w').write(s)
        r = subprocess.run(['../.venv/bin/python', '-I', '../scripts/port_file.py', os.path.basename(f)[:-4], '--all'], cwd='work', capture_output=True, text=True)
        print('##', label)
        for l in (r.stdout + r.stderr).splitlines():
            if (not os.environ.get('FD') and re.search(grep, l)) or 'FAIL' in l or 'rror' in l: print('  ', l[:200])
        if os.environ.get('FD'):
            sym, addr = os.environ['FD'].split()
            r2 = subprocess.run(['../.venv/bin/python', '-I', '../scripts/funcdiff.py', 'camwp/' + os.path.basename(f)[:-4] + '.obj', sym, addr, '-s'], cwd='work', capture_output=True, text=True)
            print('  ', (r2.stdout.splitlines() or [r2.stderr[:150]])[0][:200])
finally:
    open(f, 'w').write(orig)
