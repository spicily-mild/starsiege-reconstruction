#!/bin/sh
# one line per function: similarity vs retail (funcdiff, exact and -S)
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/shields SS_SWAPS=work/shields/swaps.txt
while read sym addr; do
  a=$(.venv/bin/python -I scripts/funcdiff.py work/shields/simGuiHudShields.obj "$sym" $addr 2>&1 | head -1 | sed 's/.*similarity/sim/')
  b=$(.venv/bin/python -I scripts/funcdiff.py work/shields/simGuiHudShields.obj "$sym" $addr -S 2>&1 | head -1 | sed 's/.*similarity/S/')
  printf "%-12s %s  %s  %s\n" "$addr" "$sym" "$a" "$b"
done < ${1:-/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_shields/funcs.txt}
