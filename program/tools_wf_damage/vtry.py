"""vtry.py SRC VARIANTS SYM ADDR : VARIANTS = blocks '@@ old' (text in SRC once), '@@ label' new text...; prints try_func strict first line per variant.
Uses $SS_WORK/tf (own folder). Writes variant copies work/<agent>/code/v.cpp only."""
import sys, re, os, subprocess
src, vf, sym, addr = sys.argv[1:5]
orig = open(src).read()
b = re.split(r'^@@ (.*)\n', open(vf).read(), flags=re.M)[1:]
pairs = [(b[i], b[i+1]) for i in range(0, len(b), 2)]
old = pairs[0][1]; assert orig.count(old) == 1, 'old not once'
d = os.path.dirname(os.path.abspath(src)); out = d + '/v.cpp'
for lab, new in pairs:
    open(out, 'w').write(orig.replace(old, new))
    r = subprocess.run(['.venv/bin/python', '-I', 'scripts/try_func.py', out, sym, addr], capture_output=True, text=True)
    print('%-20s %s' % (lab, (r.stdout.splitlines() or ['?'])[0][:110]))
