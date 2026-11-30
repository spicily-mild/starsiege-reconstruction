# usage: vt.py FILE VARIANTS SYM ADDR  ; variants file: "@@ old" block then "@@ label" blocks (old must occur once in FILE)
import sys,subprocess,re,os
f,vf,sym,addr=sys.argv[1:5]
orig=open(f).read()
b=re.split(r'^@@ (.*)\n',open(vf).read(),flags=re.M)[1:]
pairs=[(b[i],b[i+1]) for i in range(0,len(b),2)]
old=pairs[0][1]; assert orig.count(old)==1
try:
    for l,n in pairs:
        open(f,'w').write(orig.replace(old,n))
        p=subprocess.run(['python3','-I','../scripts/try_func.py',os.path.abspath(f),sym,addr],capture_output=True,text=True,cwd='work')
        print('%-16s'%l,p.stdout.splitlines()[0] if p.stdout else p.stderr[-200:], flush=True)
finally: open(f,'w').write(orig)
