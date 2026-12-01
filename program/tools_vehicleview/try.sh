#!/bin/bash
# usage: try.sh 'ctor body'  -- patches the query ctor in the header copy and reports setVehicle
cd /home/olli/claude/transfer/linux_kit/starsiege
python3 -I - "$1" <<'PY'
import sys,re
p='recon/include/guiVehicleView_p.h'
s=open(p).read()
s=re.sub(r'   VehicleShapeQuery\(\).*\n','   VehicleShapeQuery() { %s }\n'%sys.argv[1],s)
open(p,'w').write(s)
PY
cd work && ../.venv/bin/python -I ../scripts/port_file.py simGuiVehicleView --all 2>&1 | grep -E "setVeh|FAIL"
