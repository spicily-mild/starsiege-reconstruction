#!/bin/sh
# usage: fd.sh FILE SYM ADDR [opts]  (SS_WORK=work/aiman)
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/aiman SS_SWAPS=work/aiman/swaps.txt
F=$1; S=$2; A=$3; shift 3
.venv/bin/python -I scripts/funcdiff.py work/aiman/$F.obj "$S" $A "$@"
