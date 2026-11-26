import os
p=os.path.join(os.path.dirname(__file__),'..','..','include','simCameraEasy_p.h')
t=open(p).read()
t=t.replace("   char   pad90[0x9c - 0x90];\n","   Point3F vel;            // +0x90 (given to the listener: listenerSet(fx, tm, &vel); never written by the functions seen so far)\n")
open(p,'w').write(t)
