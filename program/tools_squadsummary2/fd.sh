#!/bin/sh
# compile simGuiSquadSummaryCtrl2.cpp and diff onWake
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/squadsummary2 SS_SWAPS=work/squadsummary2/swaps.txt
.venv/bin/python -I scripts/port_file.py recon/program/code/simGuiSquadSummaryCtrl2.cpp >/dev/null 2>&1
.venv/bin/python -I scripts/funcdiff.py work/squadsummary2/simGuiSquadSummaryCtrl2.obj '@SimGui@GuiSquadMissionHistoryCtrl@onWake$qqrv' 0x4db158 "$@" 2>&1 | head -${N:-30}
