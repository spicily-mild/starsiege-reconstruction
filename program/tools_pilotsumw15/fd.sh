#!/bin/sh
# usage: fd.sh [-S|-s]  : rebuild and funcdiff showPilot
cd /home/olli/claude/transfer/linux_kit/starsiege; export SS_WORK=work/pilotsumw15 SS_SWAPS=work/pilotsumw15/swaps.txt
.venv/bin/python scripts/port_file.py recon/program/code/simGuiPilotSummaryCtrl_w15.cpp 2>&1 | grep -i "error\|warn" | head
.venv/bin/python scripts/funcdiff.py work/pilotsumw15/simGuiPilotSummaryCtrl_w15.obj '@SimGui@GuiPilotSummaryCtrl@showPilot$qqrpxc' 0x4d9cd0 "$@" 2>&1
