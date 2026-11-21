"""veh5 helper: like scripts/try_variants.py but scores one function by funcdiff (works for UNPLACED functions).
usage: SS_WORK=work/veh5 python3 vtest.py NAME FILE VARIANTS SYM ADDR   (VARIANTS format as try_variants.py; prints the funcdiff similarity line and normalised result per variant)"""
import os, re, subprocess, sys
ROOT = '/home/olli/claude/transfer/linux_kit/starsiege'
name, path, vfile, sym, addr = sys.argv[1:6]
size = sys.argv[6:7]   # optional retail size (use it when the function is not placed: port_file's extent may be wrong)
files = open(vfile, encoding='latin-1').read().split('\n')
blocks = []; cur = None
for line in files:
    if line.startswith('@@ '):
        cur = [line[3:].strip(), []]; blocks.append(cur)
    elif cur is not None: cur[1].append(line)
blocks = [(l, '\n'.join(b).strip('\n')) for l, b in blocks]
old = blocks[0][1]
orig = open(path, encoding='latin-1').read()
assert orig.count(old) == 1, 'old text must occur once'
env = dict(os.environ)
try:
    for label, text in blocks:
        open(path, 'w', encoding='latin-1').write(orig.replace(old, text))
        r = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/port_file.py', name, '--all'], cwd=ROOT + '/work', capture_output=True, text=True, env=env)
        if 'COMPILE FAILED' in r.stdout: print(label, 'COMPILE FAILED', [l for l in r.stdout.split('\n') if 'Error' in l][:2]); continue
        f = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/funcdiff.py', env['SS_WORK'].split('/')[-1] + '/' + name + '.obj', sym, addr] + size + ['-S'], cwd=ROOT + '/work', capture_output=True, text=True, env=env)
        out = f.stdout.split('\n')
        print(label, out[0][-60:] if out else '', '|', next((l for l in out[1:] if l.strip()), ''))
finally:
    open(path, 'w', encoding='latin-1').write(orig)
