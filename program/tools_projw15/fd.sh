#!/bin/bash
# usage: fd.sh PART ADDR [funcdiff flags]: compile part via port_file, then funcdiff its first symbol matching SYMPAT env
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/projw15 SS_SWAPS=work/projw15/swaps.txt
.venv/bin/python -I scripts/port_file.py recon/program/code/$1.cpp 2>&1 | grep -v "^$" | tail -8
S=$(strings -n 6 work/projw15/$1.obj | grep -o "@[A-Za-z_0-9@$%]*$SYMPAT[^ ]*" | head -1)
echo SYM=$S
.venv/bin/python -I scripts/funcdiff.py work/projw15/$1.obj "$S" $2 ${@:3} 2>&1 | head -${LINES_MAX:-60}
