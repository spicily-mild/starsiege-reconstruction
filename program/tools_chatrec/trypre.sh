#!/bin/bash
# usage: trypre.sh FILE OLDFILE NEWFILE : replace text, run port_file for p1, show onPreRender row; restores
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/chatrec SS_SWAPS=work/chatrec/swaps.txt
python3 -I recon/program/tools_chatrec/subst.py "$1" "$2" "$3" apply || exit 1
(cd work && timeout 600 ../.venv/bin/python -I ../scripts/port_file.py "$4" --all 2>&1 | grep -E "$5" | cut -c1-200)
python3 -I recon/program/tools_chatrec/subst.py "$1" "$2" "$3" restore
