#!/bin/bash
# usage: score.sh TAG : compile the real file, print whole strict, EXACT count, and non-EXACT rows; saves $SS_WORK/TAG.txt (all rows) and TAG.fr (frame table)
cd "$(dirname "$0")/../../.."
export SS_WORK=${SS_WORK:-work/fearcc6}
.venv/bin/python -I scripts/try_func.py recon/program/code/fearPlugin_cc.cpp consoleCallback 0x4afd38 | head -1
.venv/bin/python -I recon/program/tools_cc_skel/casefmax.py $SS_WORK/tf/fearPlugin_cc.obj 0xae0 > $SS_WORK/$1.fr
.venv/bin/python -I scripts/switch_cases.py $SS_WORK/tf/fearPlugin_cc.obj @ESBasePlugin@consoleCallback 0x4afd38 --frame --regs --ids recon/program/code/fearPlugin.cpp --all > $SS_WORK/$1.txt 2>&1
tail -1 $SS_WORK/$1.txt
grep -v EXACT $SS_WORK/$1.txt | grep "%" | head -12
