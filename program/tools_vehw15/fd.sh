#!/bin/sh
# usage: fd.sh SYM ADDR [opts]: rebuild vehicle_w15.cpp and compare one function
cd /home/olli/claude/transfer/linux_kit/starsiege && export SS_WORK=work/vehw15 SS_SWAPS=work/vehw15/swaps.txt
.venv/bin/python -I scripts/port_file.py recon/program/code/${FILE:-vehicle_w15.cpp} 2>&1 | tail -n +2 | head -8
[ -n "$1" ] && .venv/bin/python -I scripts/funcdiff.py work/vehw15/$(basename ${FILE:-vehicle_w15.cpp} .cpp).obj "$@" 2>&1 | head -${N:-40}
