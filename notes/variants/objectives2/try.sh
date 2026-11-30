#!/bin/bash
# usage: tools_objectives2_try.sh : compile and print slot65 similarity + first mismatch lines
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/objectives2 SS_SWAPS=work/objectives2/swaps.txt
python3 -I scripts/port_file.py recon/program/code/simGuiHudDlgObjectives.cpp 2>&1 | grep -E "hudSlot65|FAILED|Error" 
python3 -I scripts/funcdiff.py work/objectives2/simGuiHudDlgObjectives.obj '@SimGui@HudDlgObjectives@hudSlot65$qqri' 0x529eb8 -S 2>&1 | sed -n 1p
