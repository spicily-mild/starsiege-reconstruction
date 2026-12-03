#!/bin/bash
# cc05 private scoring: copies fearCC with only MY .inc (orders 78-85, 87-91) real, all others stubs, so other agents' edits do not break the compile.
cd "$(dirname "$0")/../../.."
export SS_WORK=work/cc05
rm -rf $SS_WORK/code/fearCC; mkdir -p $SS_WORK/code/fearCC
for f in recon/program/code/fearCC/*.inc; do b=$(basename $f); n=${b:0:3}
  case $n in 078|079|080|081|082|083|084|085|087|088|089|090|091) cp $f $SS_WORK/code/fearCC/$b;; *) echo "break;" > $SS_WORK/code/fearCC/$b;; esac; done
grep -vE '^namespace SimGui \{ class MapViewDelegate|^#include .*// cc0[0-9]|^#include "(playDelegate_p|mapViewDelegate_p|cdAudio_p|playerPacketStream_p)' recon/program/code/fearPlugin_cc.cpp | sed 's|^#include "fearPlugin_p.h"|&\n#include "staticShape_p.h"\n#include "esNavMarker_p.h"|; s|^#include <time.h>$|&\n#include <simDamageEv.h>\n#include "vehicle_m.h"|; s|^   bool flag = false;.*|&\n   if (id == 0x7fffffff) scoreTouch(\&clientManager, \&serverManager, \&pm, \&clientPM, \&serverPM, \&flag);|; s|^const char \*ESBasePlugin::consoleCallback|void scoreTouch(void *, void *, void *, void *, void *, void *);\n&|' > $SS_WORK/code/fearPlugin_cc.cpp
.venv/bin/python -I scripts/try_func.py $SS_WORK/code/fearPlugin_cc.cpp consoleCallback 0x4afd38 | head -5
.venv/bin/python -I scripts/switch_cases.py $SS_WORK/tf/fearPlugin_cc.obj @ESBasePlugin@consoleCallback 0x4afd38 --frame --regs --ids recon/program/code/fearPlugin.cpp "$@" | grep -v MISSING
