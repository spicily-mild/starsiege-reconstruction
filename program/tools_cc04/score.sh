#!/bin/bash
# cc04 scoring copy: like tools_cc_skel/score.sh plus the two includes cc04's cases need (esNavMarker_p.h, staticShape_p.h) added on the work copy only.
set -e
cd "$(dirname "$0")/../../.."
export SS_WORK=${SS_WORK:-work/cc04}
# private snapshot: only cc04's cases (orders 061 064 065 069-073 075-077) are real, every other body is a `break;` stub (the others edit theirs at the same time)
rm -rf $SS_WORK/code/fearCC; mkdir -p $SS_WORK/code/fearCC
for f in recon/program/code/fearCC/*.inc; do b=$(basename $f); case ${b:0:3} in 061|064|065|069|070|071|072|073|075|076|077) cp $f $SS_WORK/code/fearCC/$b;; *) echo "break;" > $SS_WORK/code/fearCC/$b;; esac; done
grep -v "cc0[1-35-9]" recon/program/code/fearPlugin_cc.cpp | sed 's|^   bool flag = false;.*|&\n   if (id == 0x7fffffff) scoreTouch(\&clientManager, \&serverManager, \&pm, \&clientPM, \&serverPM, \&flag);|; s|^const char \*ESBasePlugin::consoleCallback|void scoreTouch(void *, void *, void *, void *, void *, void *);\n&|; s|^#include "navigation.h"$|&\nclass ESNavMarker : public SimObject { public: char pad[0x1f0 - sizeof(SimObject)]; const char *name; };\nclass StaticShape : public SimMovement { public: char pad[0x360 - sizeof(SimMovement)]; char queryId; char pad2[0x3a0 - 0x361]; const char *sub_454a78(int); };|' > $SS_WORK/code/fearPlugin_cc.cpp
.venv/bin/python -I scripts/try_func.py $SS_WORK/code/fearPlugin_cc.cpp consoleCallback 0x4afd38 | head -8
.venv/bin/python -I scripts/switch_cases.py $SS_WORK/tf/fearPlugin_cc.obj @ESBasePlugin@consoleCallback 0x4afd38 --frame --regs --ids recon/program/code/fearPlugin.cpp "$@" | grep -v MISSING
