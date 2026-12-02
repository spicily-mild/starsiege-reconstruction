#!/bin/sh
# usage (repo root): sh work/lead_tl/run.sh [SYMBOL ADDR]   one line per variant: verdict, then the loads of +0x204 and the fdiv/fst lines
cd "$(dirname "$0")/.." || exit 1
SYM=${1:-sub_426ca4}; ADDR=${2:-0x426ca4}
for f in lead_tl/code/t*.cpp; do
  n=$(basename $f .cpp); lab=$(grep "^${n#t} " lead_tl/labels.txt | cut -c4-)
  ../.venv/bin/python -I ../scripts/try_func.py $f $SYM $ADDR > lead_tl/$n.out 2>&1
  echo "$n $(head -1 lead_tl/$n.out) | $(sed -n 2p lead_tl/$n.out | grep -o 'compiled [0-9]* B') | $lab"
done
