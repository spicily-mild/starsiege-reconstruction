#!/bin/sh
# hercfw13 helper: port_file + funcdiff of one function. usage: fd.sh NAME OBJNAME SYM ADDR [flags]
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/hercfw13 SS_SWAPS=work/hercfw13/swaps.txt
(cd work && ../.venv/bin/python -I ../scripts/port_file.py $1 --all 2>&1 | tail -4)
shift; N=$1
.venv/bin/python -I scripts/funcdiff.py work/hercfw13/$N.obj "$2" $3 $4 2>&1 | head -${LINES_MAX:-60}
