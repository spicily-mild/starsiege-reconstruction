#!/bin/sh
# usage: tv.sh VARIANTS-FILE SHOW-REGEX  -- try_variants on guiActiveList.cpp with this agent's work folder
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/actarr SS_SWAPS=work/actarr/swaps.txt
.venv/bin/python -I scripts/try_variants.py guiActiveList recon/program/code/guiActiveList.cpp "$1" --show "$2" $3 $4
