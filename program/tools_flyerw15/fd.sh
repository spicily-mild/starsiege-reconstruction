#!/bin/sh
# usage: fd.sh SYMBOL ADDR [funcdiff flags]
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/flyerw15 SS_SWAPS=work/flyerw15/swaps.txt
S="$1"; A="$2"; shift; shift
python3 -I scripts/port_file.py recon/program/code/flyer_w15.cpp >/dev/null 2>&1
python3 -I scripts/funcdiff.py work/flyerw15/flyer_w15.obj "$S" "$A" "$@" 2>&1
