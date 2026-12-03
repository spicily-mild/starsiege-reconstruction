#!/bin/sh
cd /home/olli/claude/transfer/linux_kit/starsiege/work
export SS_WORK=work/vehdef1
for k in "$@"; do f=vehdef1/code/t$k.cpp;
  n=$(basename $f .cpp); lab=$(grep "^${n#t} " vehdef1/labels.txt | cut -c4-)
  ../.venv/bin/python -I ../scripts/try_func.py $f sub_426ca4 0x426ca4 > vehdef1/$n.out 2>&1
  echo "$n $(head -1 vehdef1/$n.out) | $(sed -n 2p vehdef1/$n.out | grep -o 'compiled [0-9]* B') | $lab"
done
