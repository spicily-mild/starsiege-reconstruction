#!/usr/bin/env python3
# usage: try.py FILE SYMSUB ADDR 'old' 'new' ['old2' 'new2' ...]   (variants separated by '@@@' inside new strings not supported)
# Applies each replacement pair set as ONE variant given as argv groups separated by '---'; prints similarity of the function per variant, restores the file.
import sys, subprocess, re
f, sym, addr = sys.argv[1:4]
rest = sys.argv[4:]
variants = []
cur = []
for a in rest:
    if a == '---': variants.append(cur); cur = []
    else: cur.append(a)
variants.append(cur)
path = '/home/olli/claude/transfer/linux_kit/starsiege/recon/program/code/%s.cpp' % f
orig = open(path).read()
T = '/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_aiman8'
try:
    for i, v in enumerate(variants):
        s = orig
        for j in range(0, len(v), 2):
            assert v[j] in s, 'missing: ' + v[j]
            s = s.replace(v[j], v[j+1], 1)
        open(path, 'w').write(s)
        out = subprocess.run([T + '/pf.sh', f], capture_output=True, text=True).stdout
        if 'COMPILE FAILED' in out:
            print(i, 'COMPILE FAILED', out.splitlines()[1][:150]); continue
        for mode in ('-s', '-S'):
            o = subprocess.run([T + '/fd.sh', f, sym, addr, mode], capture_output=True, text=True).stdout
            m = re.search(r'similarity ([\d.]+)%', o)
            print(i, mode, m.group(1) if m else o[:100], 'identical' if 'identical after' in o else '')
finally:
    open(path, 'w').write(orig)
