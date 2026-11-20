#!/bin/bash
# usage: fdall.sh OBJ "sym addr" ...  one line per function: funcdiff header (exact/diff, similarity)
o=$1; shift
. /home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_hud/m4env.sh
for pair in "$@"; do set -- $pair
  r=$(../.venv/bin/python -I ../scripts/funcdiff.py matcher4/$o.obj $1 $2 -S 2>&1 | head -2 | tr '\n' ' ')
  echo "$1 $2: ${r:0:200}"
done
