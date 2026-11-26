p='recon/program/code/simCameraEasy_p5.cpp'
s=open(p).read()
s=s.replace("void SimCameraEasy::keepAboveGround(int unused, float z)\n{\n   float h = z;","void SimCameraEasy::keepAboveGround()\n{\n   float h;")
s=s.replace("   aim.obj1 = a;\n   if (a)\n      deleteNotify(a);","   aim.obj1 = a;\n   if (aim.obj1)\n      deleteNotify(aim.obj1);")
s=s.replace("   aim.obj2 = b;\n   if (b)\n      deleteNotify(b);","   aim.obj2 = b;\n   if (aim.obj2)\n      deleteNotify(aim.obj2);")
s=s.replace("SimObject *b, int e4, float e8)","SimObject *b, float e8, int e4)")
open(p,'w').write(s)
