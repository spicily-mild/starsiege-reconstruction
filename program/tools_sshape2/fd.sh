#!/bin/sh
# sshape2 helper: funcdiff with the agent's work folder. usage: fd.sh SYMBOL ADDR [-s|-S|--slots]   (obj = work/sshape2/staticShape_p2.obj unless OBJ is set)
cd /home/olli/claude/transfer/linux_kit/starsiege && SS_WORK=work/sshape2 SS_SWAPS=work/sshape2/swaps.txt .venv/bin/python -I scripts/funcdiff.py ${OBJ:-work/sshape2/staticShape_p2.obj} "$@"
