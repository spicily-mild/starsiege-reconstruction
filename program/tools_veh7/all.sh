#!/bin/sh
# veh7: one line per function of a file: all.sh FILE  (uses the ADDR table in addrs.txt: "symbol addr")
export SS_WORK=work/veh7 SS_SWAPS=work/veh7/swaps.txt
F=$1
.venv/bin/python -I scripts/recon_build.py recon/program/code/$F.cpp >/dev/null || { tail -20 work/veh7/$F.log; exit 1; }
while read S A; do
  r=$(.venv/bin/python -I scripts/funcdiff.py work/veh7/$F.obj "$S" $A -s 2>&1 | head -1 | cut -c1-200)
  r2=$(.venv/bin/python -I scripts/funcdiff.py work/veh7/$F.obj "$S" $A -S 2>&1 | head -1 | sed 's/.*similarity/-S/')
  echo "$r  $r2"
done < recon/program/tools_veh7/addrs_$F.txt
