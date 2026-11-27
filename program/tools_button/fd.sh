#!/bin/sh
# usage: fd.sh SYMBOL ADDR [flags]   (run from the repo root; SS_WORK=work/button)
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/button SS_SWAPS=work/button/swaps.txt
O=$(ls work/button/*.obj work/button/*/simGuiButton.obj 2>/dev/null | head -1)
.venv/bin/python -I scripts/funcdiff.py ${OBJ:-$O} "$@"
