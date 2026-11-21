#!/bin/sh
# veh1 helper: funcdiff with the agent's work folder. usage: fd.sh SYMBOL ADDR [-s|-S|--slots]   (obj = work/veh1/vehicle_p3.obj unless OBJ is set)
cd /home/olli/claude/transfer/linux_kit/starsiege && SS_WORK=work/veh1 SS_SWAPS=work/veh1/swaps.txt .venv/bin/python -I scripts/funcdiff.py ${OBJ:-work/veh1/vehicle_p3.obj} "$@"
