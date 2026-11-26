import os,re
p=os.path.join(os.path.dirname(__file__),'..','..','include','simCameraEasy_p.h')
s=open(p).read()
s=s.replace("   void clearMode();","   void setAims(SimObject *a, SimObject *b);   // 0x40b2ac (GUESS name 0.3: both with deleteNotify/clearNotify)\n   void clearMode();",1)
open(p,'w').write(s)
