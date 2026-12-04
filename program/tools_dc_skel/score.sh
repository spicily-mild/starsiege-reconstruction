#!/bin/bash
# Scores the DatPlugin::consoleCallback skeleton per case. usage (repo root): recon/program/tools_dc_skel/score.sh [--case VALUE] [-n] [--real]
# Makes $SS_WORK/code/DatPlugin_cc.cpp = recon/program/code/DatPlugin_cc.cpp plus ONE scoring-only line before `switch (id)` that uses argv/this
# many times, so that argv lives in ebx and this in esi as in retail (a skeleton with a few bodies keeps argv in its stack slot: every body then
# reads "insert mov R,[ebp+F]"; retail's 98 bodies give argv the register). --real scores the unchanged file. The copy never leaves work/.
set -e
cd "$(dirname "$0")/../../.."
export SS_WORK=${SS_WORK:-work/dc_skel}
mkdir -p $SS_WORK/code; ln -sfn "$PWD/recon/program/code/datCC" $SS_WORK/code/datCC
if [ "$1" = "--real" ]; then shift; cp recon/program/code/DatPlugin_cc.cpp $SS_WORK/code/DatPlugin_cc.cpp
else sed 's|^   switch (id)|   if (id == 0x7fffffff) con->printf(argv[1], argv[2], argv[3], argv[4], argv[5], argv[6], argv[7], argv[8]);   // SCORING COPY ONLY\n&|' recon/program/code/DatPlugin_cc.cpp > $SS_WORK/code/DatPlugin_cc.cpp; fi
.venv/bin/python -I scripts/try_func.py $SS_WORK/code/DatPlugin_cc.cpp consoleCallback 0x41092c | head -3
.venv/bin/python -I scripts/switch_cases.py $SS_WORK/tf/DatPlugin_cc.obj @DatPlugin@consoleCallback 0x41092c --frame --regs --ids recon/program/code/DatPlugin_p1.cpp "$@" | grep -v MISSING
