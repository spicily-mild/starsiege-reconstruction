#!/bin/bash
# cc08 scoring: like score.sh but every .inc is a stub except the ones in MINE (so other agents' unfinished files cannot break the compile)
cd "$(dirname "$0")/../../.."
export SS_WORK=${SS_WORK:-work/cc08}
MINE="137 138 139 140 141 142 143 144 146 147 149 151 152 155 156 157 159"
rm -rf $SS_WORK/code; mkdir -p $SS_WORK/code/fearCC
for f in recon/program/code/fearCC/*.inc; do b=$(basename $f); echo "break;" > $SS_WORK/code/fearCC/$b; done
for n in $MINE; do for f in recon/program/code/fearCC/${n}_*.inc; do cp $f $SS_WORK/code/fearCC/; done; done
cp $SS_WORK/esNavMarker_p.h $SS_WORK/code/esNavMarker_p.h; cat $SS_WORK/base_cc.cpp | sed 's|^   bool flag = false;.*|&\n   if (id == 0x7fffffff) scoreTouch(\&clientManager, \&serverManager, \&pm, \&clientPM, \&serverPM, \&flag);|; s|^const char \*ESBasePlugin::consoleCallback|void scoreTouch(void *, void *, void *, void *, void *, void *);\n&|' > $SS_WORK/code/fearPlugin_cc.cpp
.venv/bin/python -I scripts/try_func.py $SS_WORK/code/fearPlugin_cc.cpp consoleCallback 0x4afd38 | head -8
.venv/bin/python -I scripts/switch_cases.py $SS_WORK/tf/fearPlugin_cc.obj @ESBasePlugin@consoleCallback 0x4afd38 --frame --regs --ids recon/program/code/fearPlugin.cpp "$@" | grep -v MISSING
