#!/bin/sh
# usage: fd.sh SYMSUBSTR ADDR [flags]  -- funcdiff of the esDamage object (sstimer run)
cd /home/olli/claude/transfer/linux_kit/starsiege
.venv/bin/python -I scripts/funcdiff.py work/sstimer/esDamage.obj "$1" "$2" ${3:--s} 2>&1 | head -${LINES_MAX:-45}
