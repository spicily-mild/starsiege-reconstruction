#!/bin/sh
# veh7: try spellings of the noObjects inline: nov.sh 'DECL' (replaces the line starting with "inline bool noObjects") then funcdiff head of sub_4721e4
cp recon/program/code/vehicle_m2.cpp /tmp/m2_nov.cpp
python3 -I - "$1" <<'PY'
import sys,re
p='recon/program/code/vehicle_m2.cpp'
s=open(p).read()
s=re.sub(r"inline bool noObjects.*\n", lambda m: sys.argv[1]+"\n", s, count=1)
open(p,'w').write(s)
PY
recon/program/tools_veh7/fd.sh vehicle_m2 '@Vehicle@sub_4721e4$qqrip5Box3F' 0x4721e4 -s 2>&1 | head -1
cp /tmp/m2_nov.cpp recon/program/code/vehicle_m2.cpp
