#!/bin/sh
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/aiman2 SS_SWAPS=work/aiman2/swaps.txt
F=$1; S=$2; A=$3; shift 3
.venv/bin/python -I scripts/funcdiff.py work/aiman2/$F.obj "$S" $A "$@"
