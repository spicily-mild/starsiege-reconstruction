#!/bin/sh
# usage: fd.sh OBJNAME FUNC_SUBSTRING ADDR [funcdiff flags]  (finds the mangled symbol by substring)
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/mainmenudele SS_SWAPS=work/mainmenudele/swaps.txt
O=work/mainmenudele/$1.obj; S=$(strings -a $O | grep -F "$2" | head -1 | sed "s/^[^@]*//"); shift 2
.venv/bin/python -I scripts/funcdiff.py $O "$S" "$@"
