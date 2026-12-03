#!/bin/bash
# cc03 scoring: private snapshot of fearCC (others' .inc files are copied only when git-clean-ish: orders 001-046 as the skeleton wrote them; all others stubbed), mine symlinked.
cd "$(dirname "$0")/../../.."
export SS_WORK=work/cc03
rm -rf $SS_WORK/code; mkdir -p $SS_WORK/code/fearCC
MINE="047 048 049 050 052 053 054 055 057 058 059 060"
for f in recon/program/code/fearCC/*.inc; do b=$(basename $f); n=${b:0:3}
  if [[ " $MINE " == *" $n "* ]]; then ln -s "$PWD/$f" $SS_WORK/code/fearCC/$b
  elif [[ " $STUB " != *" $n "* ]] && [ "$n" -le ${COPYMAX:-0} ]; then cp $f $SS_WORK/code/fearCC/$b
  else printf '// stub\nbreak;\n' > $SS_WORK/code/fearCC/$b; fi
done
sed 's|^#include <time.h>$|&\n#include "actionCoordinator.h"\n#include "gOGLSfc.h"|; s|^   bool flag = false;.*|&\n   if (id == 0x7fffffff) scoreTouch(\&clientManager, \&serverManager, \&pm, \&clientPM, \&serverPM, \&flag);|; s|^const char \*ESBasePlugin::consoleCallback|void scoreTouch(void *, void *, void *, void *, void *, void *);\n&|' recon/program/code/fearPlugin_cc.cpp > $SS_WORK/code/fearPlugin_cc.cpp
.venv/bin/python -I scripts/try_func.py $SS_WORK/code/fearPlugin_cc.cpp consoleCallback 0x4afd38 | head -${HEADN:-6}
.venv/bin/python -I scripts/switch_cases.py $SS_WORK/tf/fearPlugin_cc.obj @ESBasePlugin@consoleCallback 0x4afd38 --frame --regs --ids recon/program/code/fearPlugin.cpp "$@" | grep -v MISSING
