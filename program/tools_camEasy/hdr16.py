import os
p=os.path.join(os.path.dirname(__file__),'..','..','include','simCameraEasy_p.h')
t=open(p).read()
t=t.replace("   char   pada8[0xac - 0xa8];\n","   float  fov;             // +0xa8 (the console variable EasyCameraFOV, read by every camera query)\n")
t=t.replace("   void loadSae();","   bool onSimCameraQuery(SimCameraQuery *query);   // 0x4095c8 (GUESS name 0.3)\n   void loadSae();",1)
open(p,'w').write(t)
