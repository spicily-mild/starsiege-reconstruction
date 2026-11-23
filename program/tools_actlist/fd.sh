#!/bin/sh
# funcdiff: fd.sh SYMBOL-SUBSTRING [ADDR] [flags]; object guiActionList (part name via OBJ env)
cd /home/olli/claude/transfer/linux_kit/starsiege/work
export SS_WORK=work/actlist SS_SWAPS=work/actlist/swaps.txt
O=${OBJ:-actlist/guiActionList.obj}
../.venv/bin/python -I ../scripts/funcdiff.py $O "$@"
