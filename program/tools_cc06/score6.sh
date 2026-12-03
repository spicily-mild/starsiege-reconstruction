#!/bin/bash
# cc06 private scoring: my 12 .inc (working copy) + `break;` stubs for every other case (other agents' edits do not break the compile).
set -e
cd "$(dirname "$0")/../../.."
export SS_WORK=work/cc06
D=$SS_WORK/code; mkdir -p $D; rm -rf $D/fearCC; mkdir -p $D/fearCC
for f in recon/program/code/fearCC/*.inc; do echo 'break;' > $D/fearCC/$(basename $f); done
for n in 092 096 099 102 103 104 105 106 107 108 109 110; do cp recon/program/code/fearCC/${n}_*.inc $D/fearCC/; done
sed 's|^   bool flag = false;.*|&\n   if (id == 0x7fffffff) scoreTouch(\&clientManager, \&serverManager, \&pm, \&clientPM, \&serverPM, \&flag);   // SCORING COPY ONLY|; s|^const char \*ESBasePlugin::consoleCallback|void scoreTouch(void *, void *, void *, void *, void *, void *);\n&|' recon/program/code/fearPlugin_cc.cpp | grep -v 'playDelegate_p.h\|mapViewDelegate_p.h\|simConsoleEvent.h' > $D/fearPlugin_cc.cpp
python3 -I -c 'import sys;p=sys.argv[1];s=open(p).read();d=open(sys.argv[2]).read();k="inline PlayerManager *findPlayerManager";open(p,"w").write(s.replace(k,d+k,1))' $D/fearPlugin_cc.cpp recon/program/tools_cc06/extra_decls.txt
.venv/bin/python -I scripts/try_func.py $D/fearPlugin_cc.cpp consoleCallback 0x4afd38 | head -8
.venv/bin/python -I scripts/switch_cases.py $SS_WORK/tf/fearPlugin_cc.obj @ESBasePlugin@consoleCallback 0x4afd38 --frame --regs --ids recon/program/code/fearPlugin.cpp "$@" | { if [ -n "$1" ]; then cat; else grep -E "^ *(86|93|96|98|90|100|101|102|103|104|105|77) "; fi; }
