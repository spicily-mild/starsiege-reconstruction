#!/bin/sh
# usage: dis.sh START END  (hex)  -> retail disassembly of the range
cd /home/olli/claude/transfer/linux_kit/starsiege
.venv/bin/python -I scripts/retdis.py $1 $(( $2 - $1 ))
