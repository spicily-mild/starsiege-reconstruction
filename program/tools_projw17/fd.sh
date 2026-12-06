#!/bin/bash
# usage: fd.sh [funcdiff flags]: compile projectile_w17.cpp via port_file, then funcdiff readInitialPacket against 0x44e54c
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/projw17 SS_SWAPS=work/projw17/swaps.txt
.venv/bin/python -I scripts/port_file.py recon/program/code/${PART:-projectile_w17}.cpp 2>&1 | grep -v "^$" | tail -4
.venv/bin/python -I scripts/funcdiff.py work/projw17/${PART:-projectile_w17}.obj '@Projectile@readInitialPacket$qqrp16Net@GhostManagerp9BitStream' 0x44e54c "$@" 2>&1 | head -${LINES_MAX:-60}
