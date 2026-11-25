#!/bin/sh
# usage: chk.sh SYMSUBSTR ADDR [funcdiff flags]   (SS_WORK=work/aimret must be exported; compiles first with port_file quietly)
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/aimret SS_SWAPS=work/aimret/swaps.txt
.venv/bin/python -I scripts/funcdiff.py work/aimret/simGuiHudAimRet.obj "$@" 2>&1
