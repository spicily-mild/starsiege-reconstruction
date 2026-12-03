import itertools,subprocess,sys
s=open('work/we_join/code/vc.cpp').read()
cut=s.index('// 0x536514'); head,tail=s[:cut],s[cut:]
names=[('servers','GuiServerList'),('serversScroll','GuiServerScrollList'),('phones','GuiPhoneList'),('phonesScroll','GuiPhoneScrollList'),('sv','GameInfoVec')]
for n,t in names[:4]:
    head=head.replace('   %s *%s = dynamic_cast'%(t,n),'   %s = dynamic_cast'%n)
head=head.replace('   GameInfoVec *sv;\n','')
for perm in itertools.permutations(names[:4]):
  for svpos in (0,4):
    p=list(perm); p.insert(svpos,names[4])
    decl=''.join('   %s *%s;\n'%(t,n) for n,t in p)
    t=head.replace('   int i;\n','   int i;\n'+decl,1)+tail
    open('work/we_join/code/pm.cpp','w').write(t)
    o=subprocess.run(['.venv/bin/python','-I','scripts/try_func.py','work/we_join/code/pm.cpp','showList','0x536214'],capture_output=True,text=True).stdout.split('\n')[0]
    print(o,[x[0] for x in p],flush=True)
