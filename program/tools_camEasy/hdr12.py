import os
p=os.path.join(os.path.dirname(__file__),'..','..','include','simCameraEasy_p.h')
t=open(p).read()
t=t.replace("   void loadSae();","   bool isLive() { return !playback || recordOnly; }   // 0x40898c (GUESS name 0.3: inline in the 1999 source; an out-of-line copy exists at 0x40898c)\n   void loadSae();",1)
open(p,'w').write(t)
