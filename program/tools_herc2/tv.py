#!/usr/bin/env python3
"""tv.py NAME FILE VARIANTS SYM ADDR [--keep LABEL]: like scripts/try_variants.py (same VARIANTS format, one file) but scores with
funcdiff on SYM/ADDR (port_file cannot place functions whose names are not in the tables). Prints similarity and size per variant."""
import os, re, subprocess, sys
ROOT = '/home/olli/claude/transfer/linux_kit/starsiege'
a = [x for x in sys.argv[1:] if not x.startswith('--')]
keep = sys.argv[sys.argv.index('--keep') + 1] if '--keep' in sys.argv else None
if keep: a.remove(keep)
name, path, vf, sym, addr = a
path = os.path.join(ROOT, path)
blocks = []; cur = None
for line in open(os.path.join(ROOT, vf)).read().split('\n'):
    if line.startswith('@@ '): cur = [line[3:].strip(), []]; blocks.append(cur)
    elif cur is not None: cur[1].append(line)
blocks = [(l, '\n'.join(b).strip('\n')) for l, b in blocks]
orig = open(path).read(); old = blocks[0][1]
assert orig.count(old) == 1, 'old text not unique'
env = dict(os.environ, SS_WORK='work/herc2', SS_SWAPS='work/herc2/swaps.txt')
def run():
    subprocess.run(['sh', ROOT + '/recon/program/tools_herc2/fd.sh', name, sym + ' ' + addr], cwd=ROOT, env=env, capture_output=True)
    r = subprocess.run(['sh', ROOT + '/recon/program/tools_herc2/fd.sh', name, sym + ' ' + addr], cwd=ROOT, env=env, capture_output=True, text=True).stdout
    m = re.search(r'compiled (\d+) B.*retail \w+, (\d+) B.*similarity ([\d.]+)%', r)
    return (m.group(0) if m else r[:200])
try:
    for lab, txt in blocks:
        open(path, 'w').write(orig.replace(old, txt) if lab != 'old' else orig)
        print('%-8s %s' % (lab, run()))
        if keep == lab: orig = open(path).read(); break
finally:
    open(path, 'w').write(orig)
