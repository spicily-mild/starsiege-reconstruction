# usage: cmp.py OBJNAME  -> table of (symbol, retail addr) verdict lines using funcdiff; the list of pairs is in recon/program/tools_hudmgr/funcs.txt  (sym-substring addr size)
import subprocess, sys, os
ROOT = '/home/olli/claude/transfer/linux_kit/starsiege'
obj = sys.argv[1]; flag = sys.argv[2] if len(sys.argv) > 2 else ''
only = sys.argv[3] if len(sys.argv) > 3 else ''
env = dict(os.environ, SS_WORK='work/hudmgr', SS_SWAPS='work/hudmgr/swaps.txt')
for line in open(ROOT + '/recon/program/tools_hudmgr/funcs.txt'):
    p = line.split()
    if len(p) < 3 or line.startswith('#') or p[3] != obj: continue
    if only and only not in p[0]: continue
    cmd = [ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/funcdiff.py', ROOT + '/work/hudmgr/%s.obj' % obj, p[0], p[1], p[2]] + ([flag] if flag else [])
    r = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT, env=env).stdout.splitlines()
    head = r[0][:140] if r else '?'
    ok = any('identical' in l for l in r)
    print(('OK   ' if ok else 'DIFF ') + head)
