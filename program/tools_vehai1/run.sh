#!/bin/sh
# vehai1: compile vehicle_p2i and print the funcdiff of aiSetMountInputs (args: extra funcdiff flags)
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/vehai1 SS_SWAPS=work/vehai1/swaps.txt
(cd work && ../.venv/bin/python -I ../scripts/port_file.py vehicle_p2i 2>&1 | grep -i "error\|FAILED")
.venv/bin/python -I scripts/funcdiff.py work/vehai1/vehicle_p2i.obj '@Vehicle@aiSetMountInputs$qqrp6Weaponi' 0x47d2c8 "$@" 2>&1
