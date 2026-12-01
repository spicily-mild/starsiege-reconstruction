#!/bin/bash
# usage: t.sh  -> compile and print diff summaries for all five
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/camerawaypoi SS_SWAPS=work/camerawaypoi/swaps.txt
python3 -I scripts/port_file.py recon/program/code/simCameraWaypoint2.cpp >/dev/null 2>&1
O=work/camerawaypoi/simCameraWaypoint2.obj
for x in 'bctr 0x490884 40' 'PosCodeH 0x4908ac 88' 'sub_49045c 0x49045c 264' 'sub_490564 0x490564 184' 'sub_49061c 0x49061c 616'; do set -- $x; python3 -I scripts/funcdiff.py $O $1 $2 $3 ${ARGS} 2>&1 | head -${N:-1}; done
