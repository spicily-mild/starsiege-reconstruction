# full processEvent + one filler variable with U uses; prints the register choice at five anchors. usage: probe_all.py U [REPLFILE]
import sys,subprocess,re
F='recon/program/code/PlayerManager.cpp'; ORIG0=open(F).read(); s=ORIG0
if len(sys.argv)>2:
  for l in open(sys.argv[2]).read().splitlines():
    if ' ==> ' in l:
      a,b=[x.replace('\\n','\n') for x in l.split(' ==> ',1)]; assert s.count(a)==1; s=s.replace(a,b)
u=int(sys.argv[1]); fl=['kills','deaths','spawns','ping','id','team']
if u:
  a='      default:\n         return false;\n   }\n   return true;\n}'
  s=s.replace(a,'      case 0x123455:\n      {\n         PlayerRep *v = findClient(0x123455);\n         %s\n         break;\n      }\n'%' '.join('sendScores(v->%s);'%fl[j%6] for j in range(u))+a,1)
try:
  open(F,'w').write(s)
  p=subprocess.run(['.venv/bin/python','-I','scripts/port_file.py',F],capture_output=True,text=True)
  d=subprocess.run(['.venv/bin/python','-I','scripts/objdis.py','work/m4/PlayerManager.obj','@PlayerManager@processEvent$qqrpx8SimEvent'],capture_output=True,text=True).stdout
finally: open(F,'w').write(ORIG0)
L=[re.sub(r'^\s*[0-9a-f]+\s+','',l) for l in d.splitlines()]
def after(pred,k=1,n=0):
  hits=[i for i,l in enumerate(L) if pred(l)]
  return L[hits[n]+k] if len(hits)>n else '-'
r=[('PAev',after(lambda l:l=='push 0xe4',-1)),('veh',after(lambda l:'loadVehicleFromMemory' in l,1,0)),('mate',after(lambda l:'loadVehicleFromMemory' in l,1,1)),
   ('sq_i',after(lambda l:l=='mov dx, 5',2)),('PL_i',after(lambda l:'getPreLoadedList' in l,1)),('CD_i',after(lambda l:l=='mov dword ptr [ebx + 0x458], eax',1))]
fx=[i for i,l in enumerate(L) if l=='mov edx, 0x123455']
r.append(('fill',L[fx[0]+3] if fx else '-'))
print('U=%-3d '%u+' | '.join('%s %s'%(k,re.sub(r'dword ptr ','',v)[:22]) for k,v in r))
