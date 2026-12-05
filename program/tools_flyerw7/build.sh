#!/bin/sh
# usage: build.sh NAME  (port_file.py on recon/program/code/NAME.cpp with this agent's work folder)
cd /home/olli/claude/transfer/linux_kit/starsiege && export SS_WORK=work/flyerw7 SS_SWAPS=work/flyerw7/swaps.txt
.venv/bin/python -I scripts/port_file.py "$@"
