#!/bin/sh
# usage: vtest.sh SRC.cpp SYMBOL ADDR : build a scratch copy recon/program/code/vehicle_m5v.cpp from SRC and print the funcdiff -s head (veh10)
export SS_WORK=work/veh10 SS_SWAPS=work/veh10/swaps.txt
cp $1 recon/program/code/vehicle_m5v.cpp
.venv/bin/python -I scripts/recon_build.py recon/program/code/vehicle_m5v.cpp >/dev/null || { tail -20 work/veh10/vehicle_m5v.log; exit 1; }
.venv/bin/python -I scripts/funcdiff.py work/veh10/vehicle_m5v.obj "$2" $3 -s | head -${4:-40}
