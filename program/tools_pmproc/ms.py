import re,subprocess,sys
f='recon/program/code/PlayerManager_e8.cpp'
orig=open(f).read()
a=orig.index('void PlayerManager::missionStart(int id)')
b=orig.index('// reconstruction (retail 1.000, 0x41d86c')
V={}
V['A']='''void PlayerManager::missionStart(int id)
{
   ClientRep *client = findClient(id);
   ClientRep *cl;
   char buf[12];
   if (!client)
      return;
   if (!missionStartRun)
   {
      itoa(id, buf, 10);
      Console->executef(2, "onMissionStart", buf);
      missionStarted = true;
   }
   missionStartRun = true;
   for (int i = 0; i < clients.size(); i++)
   {
      cl = clients[i];
      GameStatusEvent *ev = new GameStatusEvent;
      ev->address.set(0x273, cl->id);
      manager->postCurrentEvent(ev);
   }
'''
V['B']='''void PlayerManager::missionStart(int id)
{
   ClientRep *client = findClient(id);
   if (!client)
      return;
   ClientRep *cl;
   char buf[12];
   if (!missionStartRun)
   {
      itoa(id, buf, 10);
      Console->executef(2, "onMissionStart", buf);
      missionStarted = true;
   }
   missionStartRun = true;
   for (int i = 0; i < clients.size(); i++)
   {
      cl = clients[i];
      GameStatusEvent *ev = new GameStatusEvent;
      ev->address.set(0x273, cl->id);
      manager->postCurrentEvent(ev);
   }
'''
V['C']=V['B'].replace('   ClientRep *cl;\n   char buf[12];\n','   char buf[12];\n   ClientRep *cl;\n')
V['D']='''void PlayerManager::missionStart(int id)
{
   ClientRep *client = findClient(id);
   ClientRep *cl;
   if (!client)
      return;
   {
   char buf[12];
   if (!missionStartRun)
   {
      itoa(id, buf, 10);
      Console->executef(2, "onMissionStart", buf);
      missionStarted = true;
   }
   }
   missionStartRun = true;
   for (int i = 0; i < clients.size(); i++)
   {
      cl = clients[i];
      GameStatusEvent *ev = new GameStatusEvent;
      ev->address.set(0x273, cl->id);
      manager->postCurrentEvent(ev);
   }
'''
V['E']=V['B'].replace('   ClientRep *client = findClient(id);\n','   char buf[12];\n   ClientRep *client = findClient(id);\n',1).replace('   ClientRep *cl;\n   char buf[12];\n','   ClientRep *cl;\n')
V['F']=V['A'].replace('   ClientRep *client = findClient(id);\n','   char buf[12];\n   ClientRep *client = findClient(id);\n',1).replace('   ClientRep *cl;\n   char buf[12];\n','   ClientRep *cl;\n')
V['G']=V['E'].replace('   char buf[12];\n','   int pad[0];\n   char buf[12];\n',1) if 0 else V['E']
V['H']=V['E'].replace('      cl = clients[i];\n','').replace('cl->id','clients[i]->id')
V['I']=V['E'].replace('      cl = clients[i];\n','').replace('cl->id','clients[i]->id').replace('   ClientRep *cl;\n','')
V['J']=V['E'].replace('      cl = clients[i];\n','      ClientRep *c2 = clients[i];\n').replace('cl->id','c2->id').replace('   ClientRep *cl;\n','')
V['K']=V['E'].replace('      itoa(id, buf, 10);\n','      itoa(id, buf, 10);\n      buf[11]=0; buf[10]=0; buf[9]=0;\n')
body=orig[a:b]
tail=body[body.index('   if (client->wantsVehicle)'):]
for k in sys.argv[1:]:
    open(f,'w').write(orig[:a]+V[k]+tail+orig[b:])
    r=subprocess.run(['.venv/bin/python','-I','scripts/try_func.py',f,'missionStart','0x41cac8'],capture_output=True,text=True).stdout
    print(k,[l for l in r.splitlines() if 'DIFF' in l or 'EXACT' in l or 'rror' in l][:2])
pass
