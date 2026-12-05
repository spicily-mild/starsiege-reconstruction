# usage: tryv.py FILE OBJNAME SYM ADDR variants.txt  (blocks "@@ old" then "@@ label"); prints diff-line count of funcdiff -S per variant
import subprocess,sys,os,re
f,obj,sym,addr,vf=sys.argv[1:6]
orig=open(f).read()
blocks=re.split(r'^@@ (.*)\n',open(vf).read(),flags=re.M)[1:]
items=list(zip(blocks[0::2],blocks[1::2]))
old=items[0][1].rstrip("\n")
assert orig.count(old)==1,"old not unique"
env=dict(os.environ,SS_WORK='work/vehw8',SS_SWAPS='work/vehw8/swaps.txt')
try:
  for label,new in items:
    open(f,'w').write(orig.replace(old,new.rstrip("\n")))
    subprocess.run(['.venv/bin/python','scripts/port_file.py',obj],env=env,capture_output=True)
    r=subprocess.run(['.venv/bin/python','scripts/funcdiff.py','work/vehw8/%s.obj'%obj,sym,addr,'-S'],env=env,capture_output=True,text=True).stdout.splitlines()
    n=sum(1 for l in r if l[:1] in '!+-')
    print(label,n,r[0][:90] if r else '')
finally:
  open(f,'w').write(orig)
