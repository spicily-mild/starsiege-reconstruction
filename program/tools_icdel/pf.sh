#!/bin/sh
# icdel: rebuild the cpp from its fragments and run port_file with this agent's work folder
cd /home/olli/claude/transfer/linux_kit/starsiege || exit 1
export SS_WORK=work/icdel SS_SWAPS=work/icdel/swaps.txt
python3 recon/program/tools_icdel/build.py
cd work && ../.venv/bin/python -I ../scripts/port_file.py "${1:-inputConfigDelegate}" ${2:---all}
