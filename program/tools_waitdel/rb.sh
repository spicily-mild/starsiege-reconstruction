#!/bin/sh
# usage: rb.sh NAME "SYM:ADDR ..."   rebuild the file with port_file (quiet) and print the similarity line of each function
export SS_WORK=work/waitdel SS_SWAPS=work/waitdel/swaps.txt
cd /home/olli/claude/transfer/linux_kit/starsiege/work
../.venv/bin/python -I ../scripts/port_file.py $1 --all 2>&1 | grep -E "COMPILE|^Error" | head -8
cd ..
recon/program/tools_waitdel/fdall.sh $1 "$2" | sed -e 's/compiled //' -e 's/^@[^ ]*@\([A-Za-z0-9_]*\)\$[^ ]*/\1/'
