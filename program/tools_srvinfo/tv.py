"""Try variants (same block format as scripts/try_variants.py) and score one function with funcdiff (placed by address).
usage: tv.py FILE VARIANTS SYM ADDR [-S]   (run from the repo root, SS_WORK=work/srvinfo; FILE restored at the end)
Prints one line per variant: label, funcdiff similarity line, number of '!' lines."""
import os, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
os.environ['SS_WORK'] = 'work/srvinfo'; os.environ['SS_SWAPS'] = 'work/srvinfo/swaps.txt'
fn, vf, sym, addr = sys.argv[1:5]; extra = sys.argv[5:]
blocks = []; cur = None
for line in open(os.path.join(ROOT, vf)).read().split('\n'):
    if line.startswith('@@ '):
        cur = [line[3:].strip(), []]; blocks.append(cur)
    elif cur is not None: cur[1].append(line)
blocks = [(l, '\n'.join(b).strip('\n')) for l, b in blocks]
path = os.path.join(ROOT, fn); orig = open(path).read(); old = blocks[0][1]
assert orig.count(old) == 1, 'old block occurs %d times' % orig.count(old)
try:
    for label, text in blocks:
        open(path, 'w').write(orig.replace(old, text))
        r = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/recon_build.py', path], capture_output=True, text=True, cwd=ROOT)
        if r.returncode: print(label, 'COMPILE FAILED'); continue
        o = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/funcdiff.py', 'work/srvinfo/guiServerInfo.obj', sym, addr] + extra,
                           capture_output=True, text=True, cwd=ROOT).stdout.splitlines()
        print('%-10s %s | diff lines %d' % (label, (o[0] if o else '?')[-60:], sum(1 for l in o if l.startswith('!'))), flush=True)
finally:
    open(path, 'w').write(orig)
