#!/bin/bash
# herc1 helper: rebuild herc_p1 and print the funcdiff -s (or the given flag) of one function.
# usage (repo root): recon/program/tools_herc1/fd.sh '@Herc@findDef$qqri' 0x49aacc [-s|-S|--slots]
export SS_WORK=work/herc1 SS_SWAPS=work/herc1/swaps.txt
.venv/bin/python -I scripts/recon_build.py recon/program/code/herc_p1.cpp > /dev/null 2>&1 || { grep -E "Error|Fatal" work/herc1/herc_p1.log | head -20; exit 1; }
.venv/bin/python -I scripts/funcdiff.py work/herc1/herc_p1.obj "$1" "$2" ${3:--s}
