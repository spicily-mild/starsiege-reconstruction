#!/bin/sh
# usage: tv.sh FILE VARIANTS REGEX   (run from anywhere; TU vehicle_p2h)
cd /home/olli/claude/transfer/linux_kit/starsiege/work && SS_WORK=work/veh3 SS_SWAPS=work/veh3/swaps.txt ../.venv/bin/python -I ../scripts/try_variants.py vehicle_p2h "$1" "$2" --show "$3" 2>&1 | tail -${4:-14}
