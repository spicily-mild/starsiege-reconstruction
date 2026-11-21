#!/bin/sh
# usage: fd.sh FILE(without .cpp) SYMBOL ADDR [funcdiff flags]   (veh7 helper: build and funcdiff one function; run from the repo root)
export SS_WORK=work/veh7 SS_SWAPS=work/veh7/swaps.txt
F=$1; S=$2; A=$3; shift 3
.venv/bin/python -I scripts/recon_build.py recon/program/code/$F.cpp >/dev/null || { tail -20 work/veh7/$F.log; exit 1; }
.venv/bin/python -I scripts/funcdiff.py work/veh7/$F.obj "$S" $A "$@"
