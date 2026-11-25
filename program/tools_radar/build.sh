#!/bin/sh
cd /home/olli/claude/transfer/linux_kit/starsiege/work
export SS_WORK=work/radar SS_SWAPS=work/radar/swaps.txt
../.venv/bin/python -I ../scripts/port_file.py simGuiHudRadar 2>&1 | grep -v "^hint" | head -${1:-12}
