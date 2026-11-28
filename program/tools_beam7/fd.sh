#!/bin/sh
# usage: fd.sh PART SYM ADDR [opts]: compile via port_file then funcdiff (beam7)
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/beam7 SS_SWAPS=work/beam7/swaps.txt
P=$1; S=$2; A=$3; shift 3
.venv/bin/python -I scripts/port_file.py recon/program/code/$P.cpp 2>&1 | grep -v "^$" | head -${PFL:-12}
.venv/bin/python -I scripts/funcdiff.py work/beam7/$P.obj "$S" $A "$@" 2>&1 | head -${FDL:-40}
