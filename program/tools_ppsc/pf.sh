#!/bin/sh
cd /home/olli/claude/transfer/linux_kit/starsiege/work
SS_WORK=work/ppsc SS_SWAPS=work/ppsc/swaps.txt ../.venv/bin/python -I ../scripts/port_file.py playerPacketStream --all 2>&1 | cut -c1-200
