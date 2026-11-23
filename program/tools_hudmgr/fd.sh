#!/bin/sh
# usage: fd.sh OBJ SYM ADDR [opts]  (SS_WORK=work/hudmgr)
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/hudmgr SS_SWAPS=work/hudmgr/swaps.txt
.venv/bin/python -I scripts/funcdiff.py work/hudmgr/$1.obj "$2" $3 $4 $5 $6 2>&1
