# usage: fdall.py [-n LINES] NAME:ADDR ...   (NAME '' = constructor); runs funcdiff -s (or -S) per function on work/guicomplist/guiCompList.obj
import sys, subprocess, os
R = '/home/olli/claude/transfer/linux_kit/starsiege'
os.chdir(R + '/work'); env = dict(os.environ, SS_WORK='work/guicomplist', SS_SWAPS='work/guicomplist/swaps.txt')
args = sys.argv[1:]; n = 14; flag = '-s'
while args and args[0] in ('-n', '-S'):
    if args[0] == '-n': n = int(args[1]); args = args[2:]
    else: flag = '-S'; args = args[1:]
objn = env.get('OBJ', 'guicomplist/guiCompList.obj')
import re
raw = subprocess.run(['strings', '-a', objn], capture_output=True, text=True).stdout
dummy = subprocess.run([R + '/.venv/bin/python', '-I', R + '/scripts/funcdiff.py', objn, '', '0x400000', '-s'], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, env=env).stdout
names = re.findall(r"'(@[^']+)'", dummy)
for a in args:
    nm, ad = a.split(':'); pre = '@SimGui@GuiCompList@' + nm + '$'
    sym = next((l for l in names if l.startswith(pre)), None)
    print('===', nm or 'ctor', ad)
    if not sym: print('no symbol'); continue
    out = subprocess.run([R + '/.venv/bin/python', '-I', R + '/scripts/funcdiff.py', objn, sym, ad, flag], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, env=env).stdout.split('\n')
    print('\n'.join(out[:n]))
