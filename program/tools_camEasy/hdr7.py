import os,re
p=os.path.join(os.path.dirname(__file__),'..','..','include','simCameraEasy_p.h')
s=open(p).read()
a=s.index("   SimObject *obj1;");b=s.index("   CamAxis ax[6];")
s=s[:a]+"   EasyAim aim;            // +0xdc .. +0x104 (0x28 B, copied/cleared as a whole)\n"+s[b:]
s=s.replace("class SimCameraEasy : public SimObject\n","""// the 0x28 B block at +0xdc of the camera: the two objects (0x40b2ac sets both with deleteNotify; onDeleteNotify tests them), 0xe4 int, 0xe8 float, two points
// (the 0x40b30c..0x40b4c4 starters; 0x409fdc reads one into a local and copies it with rep movsd of 10 dwords; the unmount event clears it with memset 0x28)
struct EasyAim { SimObject *obj1; SimObject *obj2; int unke4; float unke8; Point3F pa; Point3F pb; };

class SimCameraEasy : public SimObject
""",1)
open(p,'w').write(s)
