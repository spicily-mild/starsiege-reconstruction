"""Variant tester for functions port_file cannot place (nav run): python3 vt.py SYM ADDR VARIANTS [more funcdiff opts]
VARIANTS: blocks `@@ old` (current text, occurs once in navigation.cpp) then `@@ label` replacements. Prints funcdiff's first line per variant
(size, similarity). The file is restored at the end."""
import subprocess, sys, re
R = '/home/olli/claude/transfer/linux_kit/starsiege'
F = R + '/recon/program/code/navigation.cpp'
sym, addr, vf = sys.argv[1:4]
extra = sys.argv[4:]
blocks = re.split(r'^@@ ?(.*)\n', open(vf).read(), flags=re.M)[1:]
items = [(blocks[i].strip(), blocks[i + 1].rstrip('\n')) for i in range(0, len(blocks), 2)]
orig = open(F).read()
old = items[0][1]
assert orig.count(old) == 1, 'old text occurs %d times' % orig.count(old)
def run(label, text):
    open(F, 'w').write(orig.replace(old, text))
    b = subprocess.run([R + '/recon/program/tools_nav/build.sh'], capture_output=True, text=True)
    if 'COMPILE FAILED' in b.stdout:
        print('%-12s COMPILE FAILED %s' % (label, b.stdout.split('\n')[1][:150])); return
    d = subprocess.run([R + '/recon/program/tools_nav/fd.sh', sym, addr] + extra, capture_output=True, text=True)
    print('%-12s %s' % (label, d.stdout.split('\n')[0][:160]))
try:
    for label, text in items:
        run(label, text)
finally:
    open(F, 'w').write(orig)
