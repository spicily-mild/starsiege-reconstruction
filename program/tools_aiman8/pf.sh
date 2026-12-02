#!/bin/sh
# usage: pf.sh FILE  (compile + verdicts)
cd /home/olli/claude/transfer/linux_kit/starsiege/work
export SS_WORK=work/aiman8 SS_SWAPS=work/aiman8/swaps.txt
../.venv/bin/python -I ../scripts/port_file.py $1 --all 2>&1
