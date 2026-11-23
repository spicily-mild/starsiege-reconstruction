#!/bin/sh
# usage: vs.sh VARIANTS ADDR SIZE SYMBOL   (variant_sim with the scanx work folder)
cd /home/olli/claude/transfer/linux_kit/starsiege || exit 1
.venv/bin/python -I recon/program/tools_scanx/vs.py recon/program/code/guiScanXList.cpp "$@" 2>&1
