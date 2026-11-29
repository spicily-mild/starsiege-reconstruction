#!/bin/sh
# usage: pf.sh FILE [SYM ADDR [-s|-S]]   (run from the repo root; per-function verdicts, then funcdiff of one function)
export SS_WORK=work/vehsys40d5 SS_SWAPS=work/vehsys40d5/swaps.txt
cd /home/olli/claude/transfer/linux_kit/starsiege
.venv/bin/python scripts/port_file.py $1 2>&1 | tail -${LINES_OUT:-25}
if [ -n "$2" ]; then .venv/bin/python scripts/funcdiff.py work/vehsys40d5/$1.obj "$2" $3 $4 2>&1 | head -${DIFF_LINES:-50}; fi
