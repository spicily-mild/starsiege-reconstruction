#!/bin/sh
# usage: pf.sh [grep-pattern]  -- build guiActiveList (draft) in work/actarr and print per-function verdicts
cd /home/olli/claude/transfer/linux_kit/starsiege/work
export SS_WORK=work/actarr SS_SWAPS=work/actarr/swaps.txt
../.venv/bin/python -I ../scripts/port_file.py guiActiveList --all 2>&1 | grep -E "${1:-.}"
