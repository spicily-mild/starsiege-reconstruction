# rank probe: rebuild processEvent with only the chosen cases + filler cases (PlayerRep *v = findClient(K); u uses), compile,
# print which fillers and which probe variables got registers. usage: rank.py "CASE1,CASE2" "u1,u2,..." [reps]
import sys,re,subprocess,shutil
F='recon/program/code/PlayerManager.cpp'; orig=open(F).read()
keep=sys.argv[1].split(',');
repl=[l.split(' ==> ',1) for l in open(sys.argv[4]).read().splitlines() if ' ==> ' in l] if len(sys.argv)>4 else []
for a,b in repl:
  a=a.replace('\\n','\n'); b=b.replace('\\n','\n'); assert orig.count(a)==1,a; orig=orig.replace(a,b)
ORIG0=open(F).read()
us=[int(x) for x in sys.argv[2].split(',')]; reps=int(sys.argv[3]) if len(sys.argv)>3 else 1
h=orig.index('bool PlayerManager::processEvent(const SimEvent *event)\n{\n   switch (event->type)\n   {\n')
body0=h+len('bool PlayerManager::processEvent(const SimEvent *event)\n{\n   switch (event->type)\n   {\n')
end=orig.index('      default:\n         return false;\n   }\n   return true;\n}',body0)
cases=re.split(r'(?m)^(?=      case \w+:\n)',orig[body0:end]); cases=[c for c in cases if c.strip()]
byname={re.match(r'      case (\w+):',c).group(1):c for c in cases}
fl=['kills','deaths','spawns','ping','id','team']
fill=''; k=0; fmap={}
for u in us:
  for r in range(reps):
    K=0x10000*(k+1)+0x55; fmap[K]=u; k+=1
    fill+='      case %d:\n      {\n         PlayerRep *v = findClient(%d);\n         %s\n         break;\n      }\n'%(K,K,' '.join('sendScores(v->%s);'%fl[j%6] for j in range(u)))
new=orig[:body0]+''.join(byname[c] for c in keep)+fill+orig[end:]
try:
  open(F,'w').write(new)
  p=subprocess.run(['.venv/bin/python','-I','scripts/port_file.py',F],capture_output=True,text=True)
  if 'COMPILE FAILED' in p.stdout: print('COMPILE FAILED'); print([l for l in p.stdout.splitlines() if 'Error' in l][:3]); sys.exit()
  d=subprocess.run(['.venv/bin/python','-I','scripts/objdis.py','work/m4/PlayerManager.obj','@PlayerManager@processEvent$qqrpx8SimEvent'],capture_output=True,text=True).stdout
finally:
  open(F,'w').write(ORIG0)
open('work/pe/rank.dis','w').write(d)
L=[re.sub(r'^\s*[0-9a-f]+\s+','',l) for l in d.splitlines()]
res={}
for i,l in enumerate(L):
  m=re.match(r'mov edx, (0x[0-9a-f]+)$',l)
  if m and int(m.group(1),16) in fmap:
    for j in range(i+1,i+5):
      if L[j].startswith('call'): res[int(m.group(1),16)]='S' if 'esp' in L[j+1] else L[j+1].split()[1].rstrip(',');break
out={}
for K,u in fmap.items(): out.setdefault(u,'');r=res.get(K,"?"); out[u]+=(r if r in "S?" else "R")
print('fillers by uses:',' '.join('%d:%s'%(u,out[u]) for u in sorted(out)))
lv=[i for i,l in enumerate(L) if 'loadVehicleFromMemory' in l]
print('after loadVehicle calls:',[L[i+1] for i in lv])
print('ebp uses:',sum(1 for l in L if re.search(r'\bebp\b',l)),' edi:',sum(1 for l in L if re.search(r'\bedi\b',l)))
