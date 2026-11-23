#!/bin/sh
# usage: var.sh PART OBJFUNC ADDR SIZE  -> rebuild part and print compact diff of the function (first 30 lines)
cd /home/olli/claude/transfer/linux_kit/starsiege
recon/program/tools_hudmgr/b.sh $1 3 | grep -v "^/home" 
recon/program/tools_hudmgr/fd.sh $1 "$2" $3 $4 $5 | head -${6:-30}
