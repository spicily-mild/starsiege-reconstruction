#!/bin/sh
# usage: fd.sh FILE SYM ADDR [opts]  (SS_WORK=work/aiman8)
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/aiman8 SS_SWAPS=work/aiman8/swaps.txt
F=$1; S=$2; A=$3; shift 3
.venv/bin/python -I scripts/funcdiff.py work/aiman8/$F.obj "$S" $A "$@"
