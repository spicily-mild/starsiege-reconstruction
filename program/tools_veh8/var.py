"""veh8: try spellings of one snippet and print funcdiff for one function. usage (repo root): python3 -I recon/program/tools_veh8/var.py CPPNAME SYMBOL ADDR VARIANTS
VARIANTS: blocks as for scripts/try_variants.py ('@@ old' first, then '@@ label' blocks). Restores the file at the end."""
import os, subprocess, sys
name, sym, addr, vf = sys.argv[1:5]
path = f'recon/program/code/{name}.cpp'
orig = open(path).read()
blocks = []; cur = None
for l in open(vf).read().split('\n'):
    if l.startswith('@@ '):
        cur = [l[3:].strip(), []]; blocks.append(cur)
    elif cur is not None: cur[1].append(l)
blocks = [(a, '\n'.join(b).strip('\n')) for a, b in blocks]
old = blocks[0][1]; assert orig.count(old) == 1, 'old text not unique/found'
env = dict(os.environ, SS_WORK='work/veh8', SS_SWAPS='work/veh8/swaps.txt')
try:
    for lab, txt in blocks[1:]:
        open(path, 'w').write(orig.replace(old, txt))
        r = subprocess.run(['.venv/bin/python', '-I', 'scripts/recon_build.py', path], env=env, capture_output=True, text=True)
        if r.returncode: print(lab, 'BUILD FAIL', (r.stdout + r.stderr)[-300:]); continue
        o = subprocess.run(['.venv/bin/python', '-I', 'scripts/funcdiff.py', f'work/veh8/{name}.obj', sym, addr, '-s'], env=env, capture_output=True, text=True).stdout.split('\n')[0]
        o2 = subprocess.run(['.venv/bin/python', '-I', 'scripts/funcdiff.py', f'work/veh8/{name}.obj', sym, addr, '-S'], env=env, capture_output=True, text=True).stdout.split('\n')[0]
        print(lab, '|', o[o.find('compiled'):][:120], '|', o2[o2.find('similarity'):])
finally:
    open(path, 'w').write(orig)
