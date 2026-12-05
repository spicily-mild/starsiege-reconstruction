#!/bin/sh
# usage: fd.sh PART SYM ADDR [funcdiff flags]  (SS_WORK=work/hercfw10): rebuild the part, then funcdiff one function
part=$1; sym=$2; addr=$3; shift 3
.venv/bin/python -I scripts/port_file.py $part > work/hercfw10/pf_$part.txt 2>&1
grep -i "error" work/hercfw10/pf_$part.txt | head -5
.venv/bin/python -I scripts/funcdiff.py work/hercfw10/$part.obj "$sym" $addr "$@" 2>&1 | head -${LINES_MAX:-45}
