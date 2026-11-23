#!/bin/sh
# usage: fd.sh SYM ADDR [-s|-S|--slots] [LINES]   (funcdiff of the optdel object)
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/optdel SS_SWAPS=work/optdel/swaps.txt
.venv/bin/python -I scripts/funcdiff.py work/optdel/optionsDelegate.obj "$1" "$2" ${3:--s} 2>&1 | head -${4:-40}
