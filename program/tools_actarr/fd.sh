#!/bin/sh
# usage: fd.sh SYMSUBSTR ADDR [funcdiff flags]   (run from anywhere; compares work/actarr obj to retail)
cd /home/olli/claude/transfer/linux_kit/starsiege/work
export SS_WORK=work/actarr SS_SWAPS=work/actarr/swaps.txt
../.venv/bin/python -I ../scripts/funcdiff.py actarr/guiActiveList.obj "$@"
