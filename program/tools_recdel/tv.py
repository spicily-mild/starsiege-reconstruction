"""recdel: my own lock-free variant runner (try_variants.py refuses while another agent's check_state runs; port_file/funcdiff do not).
usage: python3 recon/program/tools_recdel/tv.py FILE VARIANTS OBJBASE SYM ADDR   (variants file as for try_variants.py; prints funcdiff similarity per variant)"""
import subprocess, sys, re, os
f, vf, base, sym, addr = sys.argv[1:6]
src = open(f).read()
blocks = re.split(r'^@@ ?(.*)$', open(vf).read(), flags=re.M)
labels = blocks[1::2]; texts = [t.strip('\n') + '\n' for t in blocks[2::2]]
old = texts[0]
assert src.count(old) == 1, 'old block must occur once'
try:
    for lab, txt in zip(labels, texts):
        open(f, 'w').write(src.replace(old, txt))
        r = subprocess.run(['../.venv/bin/python', '-I', '../scripts/port_file.py', base], cwd='work', capture_output=True, text=True, env=dict(os.environ, SS_WORK='work/recdel'))
        if 'COMPILE FAILED' in r.stdout: print(lab, 'COMPILE FAILED', r.stdout[-200:]); continue
        r = subprocess.run(['.venv/bin/python', '-I', 'scripts/funcdiff.py', 'work/recdel/%s.obj' % base, sym, addr, '-s'], capture_output=True, text=True)
        out = r.stdout.strip().splitlines()
        print('%-12s %s %s' % (lab, out[0][-60:] if out else '?', 'IDENT' if len(out) > 1 and 'identical' in out[1] else ''))
finally:
    open(f, 'w').write(src)
