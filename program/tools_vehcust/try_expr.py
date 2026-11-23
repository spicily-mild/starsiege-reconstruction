"""vehcust helper: try textual variants of ONE source fragment, compile, report funcdiff -s similarity of one function.
usage: try_expr.py FILE 'old text' ADDR SYM 'variant1' 'variant2' ...   (restores FILE afterwards)"""
import sys, subprocess, re, os
f, old, addr, sym = sys.argv[1:5]; vars_ = sys.argv[5:]
src = open(f).read()
assert old in src, 'old text not found'
env = dict(os.environ, SS_WORK='work/vehcust', SS_SWAPS='work/vehcust/swaps.txt')
name = os.path.basename(f)[:-4]
try:
    for v in [old] + vars_:
        open(f, 'w').write(src.replace(old, v))
        r = subprocess.run(['.venv/bin/python', '-I', 'scripts/port_file.py', name], capture_output=True, text=True, env=env)
        if 'rror' in r.stdout and 'E2' in r.stdout:
            print('COMPILE ERROR', v[:60]); continue
        d = subprocess.run(['.venv/bin/python', '-I', 'scripts/funcdiff.py', 'work/vehcust/%s.obj' % name, sym, addr, '-s'], capture_output=True, text=True, env=env).stdout
        m = re.search(r'similarity ([\d.]+)%', d)
        print('%-8s %s' % (m.group(1) if m else '?', v.replace('\n', ' ')[:90]), '(identical)' if 'identical' in d else '')
finally:
    open(f, 'w').write(src)
