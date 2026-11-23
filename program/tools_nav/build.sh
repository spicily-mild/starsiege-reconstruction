#!/bin/bash
# compile navigation.cpp into work/nav (port_file prints the verdict table)
cd /home/olli/claude/transfer/linux_kit/starsiege/work
export SS_WORK=work/nav SS_SWAPS=work/nav/swaps.txt
../.venv/bin/python -I ../scripts/port_file.py ${1:-navigation} --all 2>&1 | grep -v "^hint" | cut -c1-200
