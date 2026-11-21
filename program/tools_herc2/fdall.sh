#!/bin/sh
# fdall.sh NAME: funcdiff summary line per Herc function of the B/C ranges (repo root). Edit the list below.
export SS_WORK=work/herc2 SS_SWAPS=work/herc2/swaps.txt
N=${1:-herc_p2}
cd work && ../.venv/bin/python -I ../scripts/port_file.py $N --all >/dev/null 2>&1
while read sym addr; do
  [ -z "$sym" ] && continue
  printf '%s %s: ' "$sym" "$addr"; ../.venv/bin/python -I ../scripts/funcdiff.py herc2/$N.obj "$sym" $addr ${FDOPT:--s} 2>&1 | grep -m1 "similarity\|not found\|identical"
done < ${LIST:-../recon/program/tools_herc2/list.txt}
