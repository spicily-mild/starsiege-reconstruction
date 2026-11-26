#!/bin/bash
# usage: fd.sh OBJ SYM ADDR [lines]
cd /home/olli/claude/transfer/linux_kit/starsiege; export SS_WORK=work/camEasy SS_SWAPS=work/camEasy/swaps.txt
.venv/bin/python -I scripts/funcdiff.py work/camEasy/$1.obj "$2" $3 2>&1 | head -${4:-30}
