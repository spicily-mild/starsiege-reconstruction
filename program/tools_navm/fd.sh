#!/bin/sh
# navm helper: funcdiff (usage: fd.sh OBJ SYM ADDR [opts])
cd /home/olli/claude/transfer/linux_kit/starsiege && SS_WORK=work/navm SS_SWAPS=work/navm/swaps.txt .venv/bin/python -I scripts/funcdiff.py "$@" 2>&1
