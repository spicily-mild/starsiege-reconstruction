#!/bin/sh
# scanx run helper: port_file with the private work folder
cd /home/olli/claude/transfer/linux_kit/starsiege/work || exit 1
export SS_WORK=work/scanx SS_SWAPS=work/scanx/swaps.txt
../.venv/bin/python -I ../scripts/port_file.py guiScanXList "$@" 2>&1
