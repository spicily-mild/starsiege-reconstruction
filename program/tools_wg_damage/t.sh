#!/bin/bash
# usage: t.sh SYMSUBSTR ADDR [flag]
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/wg_damage
.venv/bin/python -I scripts/try_func.py work/wg_damage/code/${F:-d.cpp} "$1" $2 $3 2>&1 | tail -${N:-12}
