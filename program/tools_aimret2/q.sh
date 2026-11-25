#!/bin/sh
# usage: q.sh SYMSUBSTR ADDR [flags]: compile (port_file quiet) then funcdiff
cd /home/olli/claude/transfer/linux_kit/starsiege/work
export SS_WORK=work/aimret2 SS_SWAPS=work/aimret2/swaps.txt
../.venv/bin/python -I ../scripts/port_file.py simGuiHudAimRet 2>&1 | grep -i "COMPILE FAILED\|^Error" | head -20
cd ..
.venv/bin/python -I scripts/funcdiff.py work/aimret2/simGuiHudAimRet.obj "$@" 2>&1
