#!/bin/sh
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/hudmgr SS_SWAPS=work/hudmgr/swaps.txt
.venv/bin/python -I scripts/recon_build.py recon/program/code/$1.cpp work/hudmgr 2>&1 | tail -${2:-6}
