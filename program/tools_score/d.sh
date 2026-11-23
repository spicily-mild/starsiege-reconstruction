#!/bin/sh
# usage: d.sh SYMSUBSTR ADDR [flags]   (SS_WORK=work/score) : build the file and funcdiff one function
cd /home/olli/claude/transfer/linux_kit/starsiege/work
export SS_WORK=work/score SS_SWAPS=work/score/swaps.txt
../.venv/bin/python -I ../scripts/port_file.py guiScoreList --all > score/pf.txt 2>&1
grep -E "error|Error" score/pf.txt | head
sym=$1; addr=$2; shift; shift
../.venv/bin/python -I ../scripts/funcdiff.py score/guiScoreList.obj "$sym" $addr "$@" 2>&1
