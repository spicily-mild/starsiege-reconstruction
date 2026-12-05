#!/bin/bash
# usage: tryinc.sh INCFILE VARIANTFILE  : copies variant over inc, compiles real file, prints whole strict and first casefmax rows with diff != 0; restores original on 'restore' arg elsewhere
cd "$(dirname "$0")/../../.."
export SS_WORK=${SS_WORK:-work/fearcc6}
cp "$2" "$1"
.venv/bin/python -I scripts/try_func.py recon/program/code/fearPlugin_cc.cpp consoleCallback 0x4afd38 | head -1
.venv/bin/python -I recon/program/tools_cc_skel/casefmax.py $SS_WORK/tf/fearPlugin_cc.obj 0xae0 | awk 'NR>1 && $NF!="+0"' | head -${3:-3}
