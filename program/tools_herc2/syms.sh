#!/bin/sh
# list the Herc public symbols of work/herc2/NAME.obj (repo root): recon/program/tools_herc2/syms.sh NAME
cd work && ../.venv/bin/python -I -c "
import sys; sys.path.insert(0,'../scripts')
import calibrate as c
r=c.parse_omf('herc2/$1.obj')
for n in sorted(r[0]): print(n)
" | grep "$2"
