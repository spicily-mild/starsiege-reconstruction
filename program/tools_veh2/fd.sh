#!/bin/sh
# usage: fd.sh SYM ADDR [flags]  (run with SS_WORK=work/veh2; funcdiff of work/veh2/vehicle_p2${OBJ:-a}.obj against retail)
cd /home/olli/claude/transfer/linux_kit/starsiege/work && ../.venv/bin/python -I ../scripts/funcdiff.py veh2/vehicle_p2${OBJ:-a}.obj "$1" "$2" ${3:--s}
