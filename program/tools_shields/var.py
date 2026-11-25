"""Try spellings of one snippet in recon/program/code/simGuiHudShields.cpp for ONE function and print funcdiff similarity (exact and -S) per variant.
usage: python3 -I var.py SYMSUB ADDR VARIANTS     (VARIANTS: blocks `@@ old` / `@@ label`, as scripts/try_variants.py; the file is restored)
Needed because port_file.py reports this class's functions as UNPLACED before the part is swapped."""
import os, re, subprocess, sys
ROOT = __file__.rsplit('/recon/', 1)[0]
F = ROOT + '/recon/program/code/simGuiHudShields.cpp'
sym, addr, vf = sys.argv[1:4]
blocks = []; cur = None
for line in open(vf).read().split('\n'):
    if line.startswith('@@ '):
        cur = [line[3:].strip(), []]; blocks.append(cur)
    elif cur is not None: cur[1].append(line)
blocks = [(l, '\n'.join(b).strip('\n')) for l, b in blocks]
old = blocks[0][1]
orig = open(F).read()
assert orig.count(old) == 1, 'old text must occur once: %d' % orig.count(old)
env = dict(os.environ, SS_WORK='work/shields', SS_SWAPS='work/shields/swaps.txt')
def run(label, text):
    open(F, 'w').write(orig.replace(old, text))
    subprocess.run(['sh', ROOT + '/recon/program/tools_shields/build.sh', '1'], capture_output=True, env=env)
    out = []
    for fl in ([], ['-S']):
        r = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/funcdiff.py', 'work/shields/simGuiHudShields.obj', sym, addr] + fl, capture_output=True, text=True, cwd=ROOT, env=env)
        m = re.search(r'similarity ([0-9.]+)%', r.stdout)
        out.append(m.group(1) if m else '?')
    print('%-20s sim %s  S %s' % (label, out[0], out[1]), flush=True)
try:
    for label, text in blocks:
        run(label if label != 'old' else 'old (current)', text)
finally:
    open(F, 'w').write(orig)
