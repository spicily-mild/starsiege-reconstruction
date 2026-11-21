"""veh3 helper: like scripts/try_variants.py, but scores one function at a fixed retail address with funcdiff (so a function the placer
calls 'next' still gets a similarity). usage: .venv/bin/python -I recon/program/tools_veh3/fv.py FILE VARIANTS SYM ADDR SIZE [-S|-s]
FILE and the @@@ file are relative to the repo root; VARIANTS has the same block format as try_variants.py.  Restores FILE at the end."""
import os, re, subprocess, sys
ROOT = '/home/olli/claude/transfer/linux_kit/starsiege'
path, vfile, sym, addr, size = sys.argv[1:6]
mode = sys.argv[6] if len(sys.argv) > 6 else '-s'
env = dict(os.environ, SS_WORK='work/veh3', SS_SWAPS='work/veh3/swaps.txt')
files = []; cur = None
for line in open(vfile).read().split('\n'):
    if line.startswith('@@@ '): files.append([line[4:].strip(), []]); cur = None
    elif line.startswith('@@ '):
        if not files: files.append([path, []])
        cur = [line[3:].strip(), []]; files[-1][1].append(cur)
    elif cur is not None: cur[1].append(line)
files = [(os.path.join(ROOT, f), [(l, '\n'.join(b).strip('\n')) for l, b in bl]) for f, bl in files]
orig = {f: open(f, encoding='latin-1').read() for f, _ in files}
olds = {f: bl[0][1] for f, bl in files}
for f in orig:
    assert orig[f].count(olds[f]) == 1, (f, orig[f].count(olds[f]))
labels = []
for f, bl in files:
    for l, _ in bl:
        if l not in labels: labels.append(l)
def apply(label):
    for f, bl in files:
        t = dict(bl).get(label)
        open(f, 'w', encoding='latin-1').write(orig[f].replace(olds[f], t) if t is not None else orig[f])
name = os.path.basename(path)[:-4]
try:
    for label in labels:
        apply(label)
        out = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/port_file.py', 'vehicle_p2h'], capture_output=True, text=True, cwd=ROOT + '/work', env=env).stdout
        if 'COMPILE FAILED' in out:
            print('%-20s COMPILE FAILED %s' % (label, [l for l in out.splitlines() if 'Error' in l][:2])); continue
        fd = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/funcdiff.py', 'work/veh3/vehicle_p2h.obj', sym, addr, size, mode], capture_output=True, text=True, cwd=ROOT, env=env).stdout
        m = re.search(r'similarity ([\d.]+)%', fd)
        first = next((l for l in fd.splitlines() if l.startswith('!') or l.startswith('+') or l.startswith('-')), '')
        print('%-20s %s%%  %s' % (label, m.group(1) if m else '?', first[:110]))
finally:
    for f in orig: open(f, 'w', encoding='latin-1').write(orig[f])
    subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/port_file.py', 'vehicle_p2h'], capture_output=True, cwd=ROOT + '/work', env=env)
    print('restored')
