#!/bin/sh
# usage: fd.sh SYMSUB ADDR [flags]   (funcdiff against the saveload object)
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/saveload SS_SWAPS=work/saveload/swaps.txt
.venv/bin/python -I scripts/funcdiff.py work/saveload/saveLoadDelegate.obj "$@" 2>&1 | head -${N:-60}
