#!/bin/sh
# usage: fd.sh FILE SYM ADDR [funcdiff flags]  (rebuild with port_file, then funcdiff)
cd /home/olli/claude/transfer/linux_kit/starsiege; export SS_WORK=work/hercfw15 SS_SWAPS=work/hercfw15/swaps.txt
f=$1; s=$2; a=$3; shift 3
.venv/bin/python -I scripts/port_file.py recon/program/code/$f.cpp 2>&1 | grep -i "fail\|error" 
.venv/bin/python -I scripts/funcdiff.py work/hercfw15/$f.obj "$s" $a "$@"
