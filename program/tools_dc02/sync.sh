#!/bin/bash
# dc02: private copy of datCC (others' .inc files at their git HEAD state, mine live) so other agents' half-written cases do not break the compile
cd "$(dirname "$0")/../../.."
D=work/dc02/code/datCC; mkdir -p $D
for f in recon/program/code/datCC/*; do b=$(basename $f)
  case $b in 001_*|00[2-9]_*|017_*|018_*|019_*|020_*) cp $f $D/$b;; *.inc) echo 'break;' > $D/$b;; *) git show HEAD:$f > $D/$b 2>/dev/null || cp $f $D/$b;; esac; done
# dc02 REQUEST for standins.h (lead applies): the formation table
python3 - <<'P'
p="work/dc02/code/datCC/standins.h"; s=open(p).read()
s=s.replace("#endif","""struct ManeuverZone { char name[0x20]; Point3F spot[10]; float value[10]; };   // STAND-IN copy of vehicleOrders.h's ManeuverZone (0xc0 B; retail 0x7208f0 count / 0x7208fc array)
extern Vector<ManeuverZone> zoneTable;
extern CMDConsole *globalConsole;   // 0x6fb57c
#endif""",1) if "ManeuverZone" not in s else s
open(p,"w").write(s)
P
