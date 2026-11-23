#!/bin/sh
# usage: pf.sh [N]   rebuild and print the first N lines of port_file output
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/optdel SS_SWAPS=work/optdel/swaps.txt
.venv/bin/python -I scripts/port_file.py optionsDelegate 2>&1 | head -${1:-30}
