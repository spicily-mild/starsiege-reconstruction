#!/bin/sh
# usage: fd.sh OBJNAME MANGLED ADDR [funcdiff flags]  (rebuilds with port_file first)
cd /home/olli/claude/transfer/linux_kit/starsiege && export SS_WORK=work/flyerw7 SS_SWAPS=work/flyerw7/swaps.txt
O=$1; M=$2; A=$3; shift 3
.venv/bin/python -I scripts/port_file.py $O >/dev/null 2>&1
.venv/bin/python -I scripts/funcdiff.py work/flyerw7/$O.obj "$M" $A "$@" 2>&1 | grep -v "^ " | head -${LINES_MAX:-40}
