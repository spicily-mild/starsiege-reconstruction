# usage: SS_WORK=work/c25_sg .venv/bin/python -I recon/program/tools_c25/sg/run.py  -- variants of SaveGame::loadSlotFile body
import re,subprocess,sys,os
R='recon/program/code/'
src=open(R+'SaveGame.cpp').read()
a=src.index('void SaveGame::loadSlotFile'); b=src.index('// 0x556c94')
orig=src[a:b]
V={}
V['base']=orig
V['namefirst']=orig.replace('slot >= 0 && slot <= 3 && name','name && slot >= 0 && slot <= 3')
V['initEarly']=orig.replace('         initialized = true;\n','').replace('      blobs[slot].size = 0;','      initialized = true;\n      blobs[slot].size = 0;')
V['initAfterSize']=orig.replace('         initialized = true;\n','').replace('         blobs[slot].data = new','         initialized = true;\n         blobs[slot].data = new')
V['thisptr']=orig.replace('blobs[slot].data = new char','this->blobs[slot].data = new char')
V['sizeloc']=orig.replace('         blobs[slot].size = file.getSize();','         int sz = file.getSize();\n         blobs[slot].size = sz;').replace('new char[file.getSize()]','new char[sz]').replace('file.read(file.getSize()','file.read(sz')
V['nameFirstInit']=V['namefirst'].replace('         initialized = true;\n','').replace('      blobs[slot].size = 0;','      initialized = true;\n      blobs[slot].size = 0;')
V['objEarly']=orig.replace('      if (obj)\n      {\n         delete obj;','      if (!obj)\n         return;\n      {\n         delete obj;')
V['nested']=orig.replace('slot >= 0 && slot <= 3 && name','slot >= 0 && slot < 4 && name')
V['nameSep']=orig.replace('if (slot >= 0 && slot <= 3 && name)\n   {','if (name && slot >= 0)\n   {\n      if (slot <= 3)\n      {').replace('      }\n   }\n}','      }\n      }\n   }\n}')
V['ptrdata']=orig.replace('blobs[slot].size = 0;\n      delete [] blobs[slot].data;','char *old = blobs[slot].data;\n      blobs[slot].size = 0;\n      delete [] old;')
V['initFirstStmt']=orig.replace('         initialized = true;\n','').replace('   if (slot >= 0','   initialized = initialized;\n   if (slot >= 0') if False else orig
for k,v in V.items():
    s=src[:a]+v+src[b:]
    open(R+'SaveGame_c25sg.cpp','w').write(s)
    p=subprocess.run(['.venv/bin/python','-I','scripts/try_func.py',R+'SaveGame_c25sg.cpp','loadSlotFile','0x556b4c'],capture_output=True,text=True)
    print(k,p.stdout.splitlines()[0] if p.stdout else p.stderr[:200])
