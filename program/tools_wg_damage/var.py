# usage: var.py SYMSUBSTR ADDR VARFILE  (blocks: "@@ label" then "old\n=>\nnew" ) ; works on work/wg_damage/code/d.cpp, prints similarity per variant
import sys,subprocess,re,os
sym,addr,vf=sys.argv[1:4]
P='work/wg_damage/code/d.cpp'
orig=open(P).read()
blocks=re.split(r'^@@ ',open(vf).read(),flags=re.M)[1:]
env=dict(os.environ,SS_WORK='work/wg_damage')
try:
  for b in blocks:
    lab,body=b.split('\n',1)
    s=orig
    for pair in body.split('\n##\n'):
        o,n=pair.split('\n=>\n'); o=o.strip('\n'); n=n.rstrip('\n')
        if o not in s: print(lab,'OLD NOT FOUND'); break
        s=s.replace(o,n,1)
    else:
        open(P,'w').write(s)
        r=subprocess.run(['.venv/bin/python','-I','scripts/try_func.py',P,sym,addr],capture_output=True,text=True,env=env).stdout
        m=re.search(r'compiled.*',r); print(lab,m.group(0) if m else r[:200])
finally:
  open(P,'w').write(orig)
