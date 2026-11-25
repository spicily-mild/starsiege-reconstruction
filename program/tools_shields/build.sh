#!/bin/sh
cd /home/olli/claude/transfer/linux_kit/starsiege/work
export SS_WORK=work/shields SS_SWAPS=work/shields/swaps.txt
../.venv/bin/python -I ../scripts/port_file.py simGuiHudShields 2>&1 | grep -v "^hint" | head -${1:-12}
