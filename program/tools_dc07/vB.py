import sys
s=open(sys.argv[1]).read()
s=s.replace("   for (; i < argc; i += 3)\n   {","   for (float *rot = zone.value; i < argc; i += 3, rot++)\n   {\n      Point3F *spot = &zone.spot[n];").replace("      spot++;\n      rot++;\n","").replace("   float *rot = zone.value;\n   Point3F *spot = zone.spot;\n","")
open(sys.argv[2],'w').write(s)
