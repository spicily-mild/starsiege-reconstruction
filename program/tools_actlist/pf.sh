#!/bin/sh
# port_file for guiActionList with the actlist work folder. usage: pf.sh [file] [args]
cd /home/olli/claude/transfer/linux_kit/starsiege/work
export SS_WORK=work/actlist SS_SWAPS=work/actlist/swaps.txt
f=${1:-guiActionList}; [ $# -gt 0 ] && shift
../.venv/bin/python -I ../scripts/port_file.py $f --all "$@"
