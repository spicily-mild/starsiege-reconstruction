#!/bin/bash
# cc01 scoring: private copy of fearPlugin_cc.cpp with ONLY cc01's .inc files real, all others stubbed `break;` (other agents' files may not compile).
# usage (repo root): recon/program/tools_cc01/score.sh [switch_cases args, e.g. --case VALUE]
set -e
cd "$(dirname "$0")/../../.."
export SS_WORK=work/cc01
D=$SS_WORK/code; rm -rf $D/fearCC; mkdir -p $D/fearCC
for f in recon/program/code/fearCC/*.inc; do
  n=$(basename $f); o=$(echo $n | cut -c1-3 | sed 's/^0*//')
  case " 2 3 5 6 11 12 13 17 20 21 24 27 28 29 30 32 34 35 " in *" $o "*) cp $f $D/fearCC/$n;; *) printf 'break;\n' > $D/fearCC/$n;; esac
done
sed 's|^   bool flag = false;.*|&\n   if (id == 0x7fffffff) scoreTouch(\&clientManager, \&serverManager, \&pm, \&clientPM, \&serverPM, \&flag);|; s|^const char \*ESBasePlugin::consoleCallback|void scoreTouch(void *, void *, void *, void *, void *, void *);\n&|' recon/program/code/fearPlugin_cc.cpp > $D/fearPlugin_cc.cpp
.venv/bin/python -I scripts/try_func.py $D/fearPlugin_cc.cpp consoleCallback 0x4afd38 | head -6
.venv/bin/python -I scripts/switch_cases.py $SS_WORK/tf/fearPlugin_cc.obj @ESBasePlugin@consoleCallback 0x4afd38 --frame --regs --ids recon/program/code/fearPlugin.cpp "$@" | grep -v MISSING
