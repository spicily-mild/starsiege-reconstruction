#!/bin/sh
# sshape3 helper: funcdiff with the agent's work folder. usage: fd.sh SYMBOL ADDR [-s|-S|--slots]   (obj = work/sshape3/staticShape_p3.obj unless OBJ is set)
cd /home/olli/claude/transfer/linux_kit/starsiege && SS_WORK=work/sshape3 SS_SWAPS=work/sshape3/swaps.txt .venv/bin/python -I scripts/funcdiff.py ${OBJ:-work/sshape3/staticShape_p3.obj} "$@"
