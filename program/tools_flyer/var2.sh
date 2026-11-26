#!/bin/sh
# usage: var.sh FILE SYM ADDR  -- builds, prints similarity line of funcdiff
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/flyer2 SS_SWAPS=work/flyer/swaps.txt
(cd work && ../.venv/bin/python -I ../scripts/port_file.py $1 --all >/dev/null 2>&1)
.venv/bin/python -I scripts/funcdiff.py work/flyer2/$1.obj "$2" $3 -s 2>&1 | head -${4:-1}
