#!/bin/sh
# usage: fd.sh SYM ADDR [funcdiff flags]   (vehcust helper; objects in work/vehcust)
cd /home/olli/claude/transfer/linux_kit/starsiege
OBJ=${OBJ:-work/vehcust/vehCustController.obj}
SYM=$1; ADDR=$2; shift 2
SS_WORK=work/vehcust SS_SWAPS=work/vehcust/swaps.txt .venv/bin/python -I scripts/funcdiff.py $OBJ "$SYM" $ADDR "$@"
