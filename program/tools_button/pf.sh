#!/bin/sh
# recompile + verdict table (non-exact lines), then optional funcdiff:  pf.sh [SYMSUFFIX ADDR [flags]]
cd /home/olli/claude/transfer/linux_kit/starsiege/work
export SS_WORK=work/button SS_SWAPS=work/button/swaps.txt
../.venv/bin/python -I ../scripts/port_file.py ${F:-simGuiButton} 2>&1 | grep -v " EXACT" | cut -c1-200 | head -${N:-30}
if [ -n "$1" ]; then cd ..; recon/program/tools_button/fd.sh "@SimGui@$1" "$2" ${3:--s} 2>&1 | head -${M:-60}; fi
