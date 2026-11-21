#!/bin/sh
# sshape2 helper: port_file with the agent's work folder. usage: recon/program/tools_sshape2/pf.sh staticShape_p2 [--all]
cd /home/olli/claude/transfer/linux_kit/starsiege/work && SS_WORK=work/sshape2 SS_SWAPS=work/sshape2/swaps.txt ../.venv/bin/python -I ../scripts/port_file.py "$@"
