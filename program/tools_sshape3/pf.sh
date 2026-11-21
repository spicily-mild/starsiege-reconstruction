#!/bin/sh
# sshape3 helper: port_file with the agent's work folder. usage: recon/program/tools_sshape3/pf.sh staticShape_p3 [--all]
cd /home/olli/claude/transfer/linux_kit/starsiege/work && SS_WORK=work/sshape3 SS_SWAPS=work/sshape3/swaps.txt ../.venv/bin/python -I ../scripts/port_file.py "$@"
