#!/bin/sh
# veh7: try spellings of Ref424::ok(): okvar.sh 'BODY'  (replaces the ok() member of vehicle_p.h temporarily, prints the funcdiff head)
cp recon/include/vehicle_p.h /tmp/vp_backup.h
python3 -I - "$1" <<'PY'
import sys,re
p='recon/include/vehicle_p.h'
s=open(p).read()
s=re.sub(r"(struct Ref424 \{ Rec424 \*p; )bool ok\(\) \{.*?\} (int val)", lambda m: m.group(1)+"bool ok() { "+sys.argv[1]+" } "+m.group(2), s, count=1)
open(p,'w').write(s)
PY
recon/program/tools_veh7/fd.sh vehicle_m2 '@Vehicle@sub_4701c4$qqrv' 0x4701c4 -s 2>&1 | head -1
cp /tmp/vp_backup.h recon/include/vehicle_p.h
