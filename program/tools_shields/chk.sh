#!/bin/sh
# usage: chk.sh SYMSUBSTR ADDR [funcdiff flags]   (SS_WORK=work/shields must be exported; compiles first with port_file quietly)
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/shields SS_SWAPS=work/shields/swaps.txt
.venv/bin/python -I scripts/funcdiff.py work/shields/simGuiHudShields.obj "$@" 2>&1
