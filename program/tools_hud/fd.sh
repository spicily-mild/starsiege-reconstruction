#!/bin/bash
# usage: fd.sh OBJNAME SYM ADDR [funcdiff flags]  (first-difference helper for the matcher4 work folder)
. /home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_hud/m4env.sh
o=$1; s=$2; a=$3; shift 3
../.venv/bin/python -I ../scripts/funcdiff.py matcher4/$o.obj $s $a "$@" 2>&1
