#!/bin/sh
# herc2 helper: rebuild herc_p2 (or $1) and funcdiff the listed pairs. usage (repo root): recon/program/tools_herc2/fd.sh NAME 'SYM ADDR' ...
export SS_WORK=work/herc2 SS_SWAPS=work/herc2/swaps.txt
N=$1; shift
cd work && ../.venv/bin/python -I ../scripts/port_file.py $N --all 2>&1 | grep -i "error\|COMPILE" | head -20
for pair in "$@"; do
  set -- $pair
  ../.venv/bin/python -I ../scripts/funcdiff.py herc2/$N.obj "$1" $2 ${FDOPT:--s} 2>&1 | head -${FDLINES:-40}
done
