import os,re
p=os.path.join(os.path.dirname(__file__),'..','..','include','simCameraEasy_p.h')
s=open(p).read()
s=s.replace("   void loadSae();","   SimManager *getMgr() { return manager; }   // GUESS: as the orbit's (the free recording functions read the manager)\n   void loadSae();",1)
open(p,'w').write(s)
