import os
p=os.path.join(os.path.dirname(__file__),'..','..','include','simCameraEasy_p.h')
t=open(p).read()
t=t.replace("void keepAboveGround(int unused, float z);","void keepAboveGround();").replace("SimObject *b, int e4, float e8);","SimObject *b, float e8, int e4);")
open(p,'w').write(t)
