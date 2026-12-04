import sys
s=open(sys.argv[1]).read()
s=s.replace("   float *rot = zone.value;\n   Point3F *spot = zone.spot;\n","   float *rot = zone.value;\n   Point3F *spot = zone.spot;\n   int dummy_unused = 0;\n").replace("      spot++;\n      rot++;\n","      spot++;\n      rot++;\n")
s=s.replace("   float x, y;","   float x, y;\n   float *rot;\n   Point3F *spot;\n   ManeuverZone *zp;").replace("   ManeuverZone zone;\n","   ManeuverZone zone;\n   zp = &zone;\n").replace("   float *rot = zone.value;\n   Point3F *spot = zone.spot;\n   int dummy_unused = 0;\n","   rot = zp->value;\n   spot = zp->spot;\n")
open(sys.argv[2],'w').write(s)
