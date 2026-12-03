#!/bin/bash
# usage: hv.sh "<flagsGet body>"
cd /home/olli/claude/transfer/linux_kit/starsiege
C=work/wf_volum/code
python3 - "$1" <<'PY'
import sys
s=open('recon/include/simVolumetric_p.h').read()
old="BitSet16 flagsGet ( void )  \n                        {  return flags;                }"
assert old in s
s=s.replace(old,"BitSet16 flagsGet ( void )  \n                        { "+sys.argv[1]+" }")
import os
pre=os.environ.get('PRE','')
s=s.replace("class SimVolumetric : public SimDefaultOpenContainer", pre+"\nclass SimVolumetric : public SimDefaultOpenContainer",1)
open('work/wf_volum/code/simVolumetric_p.h','w').write(s)
PY
for s in "drawCube 0x65e618" "inspectWrite 0x65fce0" "inspectRead 0x6600a0" "write 0x660cd0"; do set -- $s; echo "$1: $(.venv/bin/python -I scripts/try_func.py $C/simVolumetric2.cpp $1 $2 2>&1 | grep -m1 "add esp" | tr '\n' ' ' | cut -c1-100)"; done
