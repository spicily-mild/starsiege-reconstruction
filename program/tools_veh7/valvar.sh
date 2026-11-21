#!/bin/sh
cp recon/include/vehicle_p.h /tmp/vp_backup.h
python3 -I - "$1" <<'PY'
import sys,re
p='recon/include/vehicle_p.h'
s=open(p).read()
s=re.sub(r"int val\(\) \{.*?\} \};", lambda m: "int val() { "+sys.argv[1]+" } };", s, count=1)
open(p,'w').write(s)
PY
recon/program/tools_veh7/fd.sh vehicle_m2 '@Vehicle@sub_4701c4$qqrv' 0x4701c4 -s 2>&1 | head -1
cp /tmp/vp_backup.h recon/include/vehicle_p.h
