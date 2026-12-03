#!/bin/bash
# usage: tools_vehord1_try.sh SYM ADDR  (try_func on work/vehord1/vehicleOrders.cpp)
cd /home/olli/claude/transfer/linux_kit/starsiege/work
SS_WORK=work/vehord1 SS_SWAPS=work/vehord1/swaps.txt ../.venv/bin/python -I ../scripts/try_func.py ../work/vehord1/vehicleOrders.cpp "$1" "$2" 2>&1 | head -${3:-12}
