#!/bin/sh
# usage: fd.sh SYM ADDR [funcdiff flags]  (SS_WORK=work/proj, object of recon/program/code/projectile.cpp)
cd /home/olli/claude/transfer/linux_kit/starsiege
.venv/bin/python -I scripts/funcdiff.py work/proj/${OBJ:-projectile}.obj "$@"
