#!/bin/sh
# usage: fd.sh SYM ADDR [flag]   (run from anywhere)
cd /home/olli/claude/transfer/linux_kit/starsiege/work
export SS_WORK=work/shield SS_SWAPS=work/shield/swaps.txt
../.venv/bin/python -I ../scripts/funcdiff.py shield/shieldState.obj "$1" "$2" ${3:--s}
