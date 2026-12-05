# usage: runv.py FILE VARIANTS ADDR SIZE SYM  (variant_sim.py with try_func.py; first block is the text now in FILE)
import sys, re, subprocess
f, vf, addr, size, sym = sys.argv[1:6]
orig = open(f).read()
b = re.split(r'^@@ (.*)\n', open(vf).read(), flags=re.M)[1:]
pairs = [(b[i], b[i+1]) for i in range(0, len(b), 2)]
old = pairs[0][1]; assert orig.count(old) == 1
try:
    for label, new in pairs[1:]:
        open(f, 'w').write(orig.replace(old, new))
        p = subprocess.run(['.venv/bin/python', '-I', 'scripts/try_func.py', f, sym, addr, size], capture_output=True, text=True, timeout=300)
        print('%-12s %s' % (label, p.stdout.splitlines()[0] if p.stdout else p.stderr[:80]), flush=True)
finally:
    open(f, 'w').write(orig)
