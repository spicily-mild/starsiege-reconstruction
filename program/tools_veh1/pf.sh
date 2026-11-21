#!/bin/sh
# veh1 helper: port_file with the agent's work folder. usage: recon/program/tools_veh1/pf.sh vehicle_p3 [--all]
cd /home/olli/claude/transfer/linux_kit/starsiege/work && SS_WORK=work/veh1 SS_SWAPS=work/veh1/swaps.txt ../.venv/bin/python -I ../scripts/port_file.py "$@"
