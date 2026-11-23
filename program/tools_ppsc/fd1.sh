#!/bin/sh
cd /home/olli/claude/transfer/linux_kit/starsiege
SS_WORK=work/ppsc SS_SWAPS=work/ppsc/swaps.txt .venv/bin/python -I scripts/funcdiff.py work/ppsc/playerPacketStream_p1.obj "$@"
