#!/bin/sh
# usage: fd.sh SYMBOL ADDR [flags]
cd /home/olli/claude/transfer/linux_kit/starsiege || exit 1
export SS_WORK=work/scanx SS_SWAPS=work/scanx/swaps.txt
.venv/bin/python -I scripts/funcdiff.py work/scanx/guiScanXList.obj "$@" 2>&1
