#!/bin/bash
# usage: t.sh  -> strict try_func on p42 (+ -s figure)
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/aiman11 SS_SWAPS=work/aiman11/swaps.txt
.venv/bin/python -I scripts/try_func.py recon/program/code/aiManeuver_p42.cpp sub_4294e8 0x4294e8 2>&1 | head -1
.venv/bin/python -I scripts/funcdiff.py work/twins/obj/aiManeuver_p42.obj '@Navigator@sub_4294e8$qqrf' 0x4294e8 -s 2>&1 | head -${1:-1}
