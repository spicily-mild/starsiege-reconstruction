"""vtry.py FILE VARIANTS SYMBOL ADDR : like scripts/try_variants.py but scores one function with funcdiff (works for UNPLACED functions).
Run from the repo root with SS_WORK set. Variants file format as try_variants.py (@@ old, then @@ label blocks). FILE is restored at the end."""
import os, re, subprocess, sys
R = os.getcwd(); f, vf, sym, addr = sys.argv[1:5]
src = open(f, encoding='latin-1').read(); blocks = []
cur = None
for line in open(vf, encoding='latin-1').read().split('\n'):
    if line.startswith('@@ '):
        cur = [line[3:].strip(), []]; blocks.append(cur)
    elif cur is not None:
        cur[1].append(line)
blocks = [(l, '\n'.join(t).rstrip('\n') + '\n') for l, t in blocks]
old = blocks[0][1]
assert src.count(old) == 1, 'old text occurs %d times' % src.count(old)
wk = os.environ['SS_WORK']
try:
    for lab, txt in blocks:
        open(f, 'w', encoding='latin-1').write(src.replace(old, txt))
        r = subprocess.run(['.venv/bin/python', '-I', 'scripts/recon_build.py', f], capture_output=True, text=True)
        if 'FAILED' in r.stdout + r.stderr:
            print(lab, 'COMPILE FAILED'); continue
        obj = wk + '/' + os.path.basename(f)[:-4] + '.obj'
        d = subprocess.run(['.venv/bin/python', '-I', 'scripts/funcdiff.py', obj, sym, addr, '-s'], capture_output=True, text=True).stdout.split('\n')
        print(lab, '|', d[0][:150], '|', next((l for l in d[1:] if l.startswith('!') or l.startswith('+') or l.startswith('-')), d[1] if len(d) > 1 else ''))
finally:
    open(f, 'w', encoding='latin-1').write(src)
