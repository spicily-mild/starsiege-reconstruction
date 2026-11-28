#!/bin/sh
# usage: fd.sh PARTNAME SYM ADDR [opts]  (compile part with port_file, then funcdiff)
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/aiman4 SS_SWAPS=work/aiman4/swaps.txt
P=$1; S=$2; A=$3; shift 3
.venv/bin/python -I scripts/port_file.py recon/program/code/$P.cpp --all 2>&1 | grep -i "error\|warning" | head
.venv/bin/python -I scripts/funcdiff.py work/aiman4/$P.obj "$S" $A "$@" 2>&1 | head -${LINES_MAX:-40}
