#!/bin/sh
# usage: chk.sh SYM ADDR  (rebuild esMain and print funcdiff -s for one function); env SS_WORK/SS_SWAPS set here
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/esmain SS_SWAPS=work/esmain/swaps.txt
(cd work && ../.venv/bin/python -I ../scripts/port_file.py esMain 2>&1 | grep -E "COMPILE|Error" | head -5)
.venv/bin/python -I scripts/funcdiff.py work/esmain/esMain.obj "$1" "$2" ${3:--s} 2>&1 | head -${4:-60}
