#!/bin/bash
# Scores the skeleton per case. usage (repo root): recon/program/tools_cc_int/score.sh [--case VALUE] [-n]
# Makes work/cc_int/code/fearPlugin_cc.cpp = recon/program/code/fearPlugin_cc.cpp plus ONE scoring-only line after `bool flag = false;`
# that takes the address of the head locals, so they live in frame slots like retail's (retail's 159 cases give them that anyway; the
# skeleton alone lets Borland keep them in esi/edi). The scoring copy is never swapped and never leaves work/.
set -e
cd "$(dirname "$0")/../../.."
export SS_WORK=${SS_WORK:-work/cc_int}
mkdir -p $SS_WORK/code; ln -sfn "$PWD/recon/program/code/fearCC" $SS_WORK/code/fearCC
sed 's|^   bool flag = false;.*|&\n   if (id == 0x7fffffff) scoreTouch(\&clientManager, \&serverManager, \&pm, \&clientPM, \&serverPM, \&flag, \&id, \&argc, \&argv, \&con);   // SCORING COPY ONLY|; s|^const char \*ESBasePlugin::consoleCallback|void scoreTouch(void *, void *, void *, void *, void *, void *, void *, void *, void *, void *);\n&|' recon/program/code/fearPlugin_cc.cpp > $SS_WORK/code/fearPlugin_cc.cpp
.venv/bin/python -I scripts/try_func.py $SS_WORK/code/fearPlugin_cc.cpp consoleCallback 0x4afd38 | head -3
.venv/bin/python -I scripts/switch_cases.py $SS_WORK/tf/fearPlugin_cc.obj @ESBasePlugin@consoleCallback 0x4afd38 --frame --regs --ids recon/program/code/fearPlugin.cpp "$@" | grep -v MISSING
