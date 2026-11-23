#!/bin/sh
# usage: fd.sh SYM ADDR [opts]  (SS_WORK=work/srvinfo)
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/srvinfo SS_SWAPS=work/srvinfo/swaps.txt
.venv/bin/python -I scripts/funcdiff.py work/srvinfo/guiServerInfo.obj "$@"
