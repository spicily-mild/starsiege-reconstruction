"""veh6 helper: like scripts/try_variants.py but scores a function by funcdiff at an address (port_file cannot place it).
usage: .venv/bin/python -I recon/program/tools_veh6/tv.py NAME FILE VARIANTS OBJSYM 0xADDR [-S|-s]
Prints, per variant, the first line of funcdiff (compiled size, retail size, similarity). Restores FILE afterwards (unless --keep LABEL)."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
a = sys.argv[1:]
keep = None
if '--keep' in a:
    i = a.index('--keep'); keep = a[i + 1]; del a[i:i + 2]
name, path, vfile, sym, addr = a[:5]
flag = a[5] if len(a) > 5 else '-S'
path = os.path.join(ROOT, path)
orig = open(path, encoding='latin-1').read()
blocks = []; cur = None
for line in open(os.path.join(ROOT, vfile), encoding='latin-1').read().split('\n'):
    if line.startswith('@@ '):
        cur = [line[3:].strip(), []]; blocks.append(cur)
    elif cur is not None: cur[1].append(line)
blocks = [(l, '\n'.join(t).rstrip('\n') + '\n') for l, t in blocks]
old = blocks[0][1]
assert orig.count(old) == 1, 'old snippet occurs %d times' % orig.count(old)
env = dict(os.environ)
def run(label, text):
    open(path, 'w', encoding='latin-1').write(text)
    subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/port_file.py', name, '--all'], cwd=ROOT + '/work', env=env, capture_output=True)
    obj = os.environ.get('SS_WORK', 'work/m4').split('/')[-1] + '/' + name + '.obj'
    r = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/funcdiff.py', obj, sym] + addr.split() + [flag], cwd=ROOT + '/work', env=env, capture_output=True, text=True)
    first = (r.stdout.split('\n') or [''])[0]
    print('%-10s %s' % (label, first[:150] if first else r.stderr[:150]), flush=True)
try:
    for label, new in blocks:
        run(label, orig if label == 'old' else orig.replace(old, new))
    if keep:
        new = [n for l, n in blocks if l == keep][0]
        open(path, 'w', encoding='latin-1').write(orig.replace(old, new)); keep = 'kept'
finally:
    if not keep: open(path, 'w', encoding='latin-1').write(orig)
