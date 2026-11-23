#!/bin/sh
# usage: tv.sh VARIANTS.txt REGEX  (runs try_variants on guiScoreList.cpp)
cd /home/olli/claude/transfer/linux_kit/starsiege
SS_WORK=work/score SS_SWAPS=work/score/swaps.txt .venv/bin/python -I scripts/try_variants.py guiScoreList recon/program/code/guiScoreList.cpp "$1" --show "$2" 2>&1 | tail -${3:-14}
