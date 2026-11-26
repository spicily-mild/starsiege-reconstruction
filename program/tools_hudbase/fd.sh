#!/bin/sh
# usage: fd.sh SYMSUBSTR ADDR [-s|-S]   funcdiff of one function of the work draft against retail
cd /home/olli/claude/transfer/linux_kit/starsiege
.venv/bin/python -I scripts/funcdiff.py work/hudbase/simGuiHudBase.obj "$1" $2 ${3:--s} 2>&1
