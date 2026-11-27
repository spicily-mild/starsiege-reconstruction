#!/bin/bash
# usage: fd.sh PARTFILE_BASENAME ADDR [funcdiff flags]  (recompiles via port_file, diffs the sole function at ADDR)
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/beam3 SS_SWAPS=work/beam3/swaps.txt
P=$1; A=$2; shift 2
sym=$(.venv/bin/python -I scripts/port_file.py recon/program/code/$P.cpp 2>&1 | grep -o "^@[^ ]*" | head -${IDX:-1} | tail -1)
.venv/bin/python -I scripts/funcdiff.py work/beam3/$P.obj "$sym" $A "$@"
