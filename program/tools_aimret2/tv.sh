#!/bin/sh
# usage: tv.sh VARIANTFILE : try_variants on simGuiHudAimRet.cpp with aimret2 work folder
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/aimret2 SS_SWAPS=work/aimret2/swaps.txt
.venv/bin/python -I scripts/try_variants.py simGuiHudAimRet recon/program/code/simGuiHudAimRet.cpp "$@" 2>&1 | tail -${N:-15}
