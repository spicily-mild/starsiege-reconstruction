# multi-replacement variants: VFILE has blocks "@@ label" followed by lines "OLD ==> NEW" (\n escaped as \\n); prints size/sim/-S per label
import sys,subprocess,re,shutil
f,vf=sys.argv[1:3]; addr,size,sym='0x41e00c','6660','@PlayerManager@processEvent$qqrpx8SimEvent'
orig=open(f).read()
blocks=re.split(r'^@@ (.*)\n',open(vf).read(),flags=re.M)[1:]
try:
  for i in range(0,len(blocks),2):
    lab=blocks[i]; s=orig; ok=True
    for line in blocks[i+1].splitlines():
        if '==>' not in line: continue
        a,b=[x.replace('\\n','\n') for x in line.split(' ==> ',1)]
        if s.count(a)!=1: print(lab,'NOT ONCE:',a[:50]); ok=False; break
        s=s.replace(a,b)
    if not ok: continue
    open(f,'w').write(s)
    p=subprocess.run(['.venv/bin/python','-I','scripts/port_file.py',f],capture_output=True,text=True)
    if 'COMPILE FAILED' in p.stdout: print(lab,'COMPILE FAILED'); continue
    d=subprocess.run(['.venv/bin/python','-I','scripts/funcdiff.py','work/m4/PlayerManager.obj',sym,addr,size],capture_output=True,text=True).stdout
    S=subprocess.run(['.venv/bin/python','-I','scripts/funcdiff.py','work/m4/PlayerManager.obj',sym,addr,size,'-S'],capture_output=True,text=True).stdout
    open('work/pe/last_%s.txt'%re.sub(r'\W','_',lab),'w').write(d)
    m=re.search(r'compiled (\d+) B.*similarity ([\d.]+)%',d); m2=re.search(r'similarity ([\d.]+)%',S)
    print('%-28s size %s sim %s%% -S %s%% hunks %d'%(lab,m and m.group(1),m and m.group(2),m2 and m2.group(1),S.count('@@')))
finally:
  open(f,'w').write(orig)
