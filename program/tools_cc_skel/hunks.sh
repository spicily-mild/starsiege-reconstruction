#!/bin/bash
# usage: hunks.sh VALUE...  (after score.sh built $SS_WORK/tf); prints the differing hunks of each case
cd "$(dirname "$0")/../../.."
for c in "$@"; do .venv/bin/python -I scripts/switch_cases.py $SS_WORK/tf/fearPlugin_cc.obj @ESBasePlugin@consoleCallback 0x4afd38 --frame --regs --ids recon/program/code/fearPlugin.cpp --case $c 2>&1 | sed -n '/^case \[/,/^values/p' | head -40; done
