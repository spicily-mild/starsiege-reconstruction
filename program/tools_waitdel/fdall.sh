#!/bin/sh
# usage: fdall.sh OBJ "SYM:ADDR SYM:ADDR ..."  prints the header line (similarity) of each
for x in $2; do
  s=${x%%:*}; a=${x##*:}
  /home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_waitdel/fd.sh $1 $s $a | head -1 | cut -c1-200
done
