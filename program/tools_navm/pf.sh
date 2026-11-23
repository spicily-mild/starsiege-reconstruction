#!/bin/sh
# navm helper: port_file listing for one file (usage: pf.sh esNavMarker)
cd /home/olli/claude/transfer/linux_kit/starsiege/work && SS_WORK=work/navm SS_SWAPS=work/navm/swaps.txt ../.venv/bin/python -I ../scripts/port_file.py "$1" --all 2>&1
