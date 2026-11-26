import os
p=os.path.join(os.path.dirname(__file__),'..','..','include','simCameraEasy_p.h')
t=open(p).read()
t=t.replace("   SimManager *getMgr()","   SimCameraEasy();                        // 0x4089ac\n   ~SimCameraEasy();                       // slot 7, 0x4090ac\n   SimManager *getMgr()",1)
open(p,'w').write(t)
