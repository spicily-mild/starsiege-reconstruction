#!/bin/bash
# usage: fd.sh SYM ADDR [funcdiff options]  (run from the repo root; compares work/nav/navigation.obj with retail)
cd /home/olli/claude/transfer/linux_kit/starsiege/work
export SS_WORK=work/nav SS_SWAPS=work/nav/swaps.txt
S=$1; A=$2; shift 2
../.venv/bin/python -I ../scripts/funcdiff.py nav/navigation.obj "$S" "$A" "$@"
