#!/bin/sh
# usage: fd.sh OBJ SYM ADDR [funcdiff options]  (waitdel helper: funcdiff with the work folder prefix)
cd /home/olli/claude/transfer/linux_kit/starsiege
o=$1; s=$2; a=$3; shift 3
.venv/bin/python -I scripts/funcdiff.py work/waitdel/$o.obj "$s" $a "$@" 2>&1
