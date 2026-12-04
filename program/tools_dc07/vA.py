import sys
s=open(sys.argv[1]).read()
s=s.replace("   float *rot = zone.value;\n   Point3F *spot = zone.spot;\n","").replace("   float x, y;","   float *rot;\n   Point3F *spot;\n   float x, y;").replace("   int i = 2;","   rot = zone.value;\n   spot = zone.spot;\n   int i = 2;")
open(sys.argv[2],'w').write(s)
