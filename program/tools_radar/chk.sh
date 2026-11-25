#!/bin/sh
# usage: chk.sh SYMSUBSTR ADDR [funcdiff flags]   (SS_WORK=work/radar must be exported; compiles first with port_file quietly)
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/radar SS_SWAPS=work/radar/swaps.txt
.venv/bin/python -I scripts/funcdiff.py work/radar/simGuiHudRadar.obj "$@" 2>&1
