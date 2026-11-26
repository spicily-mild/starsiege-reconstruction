#!/bin/sh
# usage: run.sh FILE SYM ADDR  (builds the part and prints funcdiff -s head)
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/flyer SS_SWAPS=work/flyer/swaps.txt
(cd work && ../.venv/bin/python -I ../scripts/port_file.py $1 --all 2>&1 | grep -E "COMPILE|Error|DIFF|EXACT" )
.venv/bin/python -I scripts/funcdiff.py work/flyer/$1.obj "$2" $3 -s 2>&1 | head -${4:-60}
