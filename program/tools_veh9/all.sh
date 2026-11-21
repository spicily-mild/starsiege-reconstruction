#!/bin/sh
# veh9: one line per function of a file: all.sh FILE  (uses the ADDR table in addrs.txt: "symbol addr")
export SS_WORK=work/veh9 SS_SWAPS=work/veh9/swaps.txt
F=$1
.venv/bin/python -I scripts/recon_build.py recon/program/code/$F.cpp >/dev/null || { tail -20 work/veh9/$F.log; exit 1; }
while read S A; do
  r=$(.venv/bin/python -I scripts/funcdiff.py work/veh9/$F.obj "$S" $A -s 2>&1 | head -1 | cut -c1-200)
  r2=$(.venv/bin/python -I scripts/funcdiff.py work/veh9/$F.obj "$S" $A -S 2>&1 | head -1 | sed 's/.*similarity/-S/')
  echo "$r  $r2"
done < recon/program/tools_veh9/addrs_$F.txt
