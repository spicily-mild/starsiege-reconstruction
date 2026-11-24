"""usage: try.py SYM ADDR  OLD NEW [OLD NEW ...]   apply the replacements to a COPY of recon/program/code/esMain.cpp (esMainT.cpp, same dir is NOT used:
the copy lives in work/esmain/t/), compile it as esMain and print the funcdiff similarity line of SYM (retail ADDR). Prints similarity only."""
import sys, os, subprocess, re, shutil
ROOT='/home/olli/claude/transfer/linux_kit/starsiege'
sym, addr = sys.argv[1], sys.argv[2]
src=open(ROOT+'/recon/program/code/esMain.cpp').read()
a=sys.argv[3:]
for i in range(0,len(a),2):
    if a[i] not in src: print('NOT FOUND:', a[i][:50]); sys.exit(1)
    src=src.replace(a[i],a[i+1],1)
d=ROOT+'/recon/program/code/esMain.cpp'
bak=open(d).read()
open(d,'w').write(src)
env=dict(os.environ, SS_WORK='work/esmain', SS_SWAPS='work/esmain/swaps.txt')
r=subprocess.run([ROOT+'/.venv/bin/python','-I',ROOT+'/scripts/port_file.py','esMain'],cwd=ROOT+'/work',env=env,capture_output=True,text=True)
if 'COMPILE FAILED' in r.stdout: print(r.stdout[:300])
else:
    o=subprocess.run([ROOT+'/.venv/bin/python','-I',ROOT+'/scripts/funcdiff.py',ROOT+'/work/esmain/esMain.obj',sym,addr,'-s'],cwd=ROOT,env=env,capture_output=True,text=True).stdout
    print(o.splitlines()[0] if o else 'no output')
open(d,'w').write(bak)
