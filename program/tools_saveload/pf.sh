#!/bin/sh
cd /home/olli/claude/transfer/linux_kit/starsiege/work
export SS_WORK=work/saveload SS_SWAPS=work/saveload/swaps.txt
../.venv/bin/python -I ../scripts/port_file.py saveLoadDelegate --all 2>&1 | cut -c1-200
