# dc04 experiment: private standins copy where HercF/TankF/FlyerF get typed members (tests whether typed access removes the CSE difference)
import sys
p=sys.argv[1]; s=open(p).read()
s=s.replace("struct HercF : VehicleF {","struct HercG { char p0[0x70]; float f70, f74, f78, f7c, f80; char p84[0x19c - 0x84]; float f19c, f1a0; };\nstruct HercF : VehicleF {",1)
s=s.replace("   HercF *curHerc;","   HercG *curHerc;",1)
open(p,'w').write(s)
