#!/bin/sh
cd /home/olli/claude/transfer/linux_kit/starsiege/work
export SS_WORK=work/aiman2 SS_SWAPS=work/aiman2/swaps.txt
../.venv/bin/python -I ../scripts/port_file.py $1 --all 2>&1
