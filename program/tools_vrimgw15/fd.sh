#!/bin/sh
# usage: fd.sh PART SYM ADDR [funcdiff flags]  (SS_WORK=work/vrimgw15)
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/vrimgw15 SS_SWAPS=work/vrimgw15/swaps.txt
.venv/bin/python -I scripts/port_file.py $1 >/dev/null 2>&1
P=$1; S="$2"; A=$3; shift 3
.venv/bin/python -I scripts/funcdiff.py work/vrimgw15/$P.obj "$S" $A "$@"
