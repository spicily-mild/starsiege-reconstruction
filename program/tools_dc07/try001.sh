#!/bin/bash
# usage: try001.sh VARIANT.py-expression ; applies python replacement script $1 to 001_cur.inc and scores
cd /home/olli/claude/transfer/linux_kit/starsiege; export SS_WORK=work/dc07
python3 -I "$1" recon/program/tools_dc07/001_cur.inc recon/program/code/datCC/001_newFormation.inc
.venv/bin/python -I scripts/try_func.py recon/program/code/DatPlugin_cc.cpp consoleCallback 0x41092c 2>&1 | sed -n 1p
.venv/bin/python -I scripts/funcdiff.py $SS_WORK/tf/DatPlugin_cc.obj @DatPlugin@consoleCallback 0x41092c --slots 2>&1 | grep -E "similarity|ebp-0x(10|14|18|1c|20) "
