#!/bin/sh
# usage: run.sh [SYM ADDR [lines]]  (from anywhere)
cd /home/olli/claude/transfer/linux_kit/starsiege/work
export SS_WORK=work/playerinfoctrl SS_SWAPS=work/playerinfoctrl/swaps.txt
if [ -z "$1" ]; then ../.venv/bin/python -I ../scripts/port_file.py simGuiPlayerInfoController --all 2>&1 | tail -25
else ../.venv/bin/python -I ../scripts/funcdiff.py playerinfoctrl/simGuiPlayerInfoController.obj "@SimGui@GuiPlayerInfoController@$1" $2 ${4:--s} 2>&1 | head -${3:-40}; fi
