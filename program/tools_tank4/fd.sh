#!/bin/bash
# usage: fd.sh FILE SYM ADDR [funcdiff flags]   (tank4 helper; run from repo root; SS_WORK=work/tank4)
export SS_WORK=work/tank4 SS_SWAPS=work/tank4/swaps.txt
f=$1; s=$2; a=$3; shift 3
(cd work && ../.venv/bin/python -I ../scripts/port_file.py $f >/dev/null 2>&1)
.venv/bin/python -I scripts/funcdiff.py work/tank4/$f.obj "$s" $a "$@"
