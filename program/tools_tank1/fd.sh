#!/bin/bash
# tank1 helper: rebuild a recon file (default tank_p1) and print funcdiff (-s default) of one function.
# usage (repo root): recon/program/tools_tank1/fd.sh 'SYM' 0xADDR [-s|-S|--slots] [file]
export SS_WORK=work/tank1 SS_SWAPS=work/tank1/swaps.txt
F=${4:-tank_p1}
.venv/bin/python -I scripts/recon_build.py recon/program/code/$F.cpp > /dev/null 2>&1 || { grep -E "Error|Fatal" work/tank1/$F.log | head -20; exit 1; }
.venv/bin/python -I scripts/funcdiff.py work/tank1/$F.obj "$1" "$2" ${3:--s}
