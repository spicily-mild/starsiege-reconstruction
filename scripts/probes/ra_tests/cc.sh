#!/bin/sh
# compile $1.cpp and disassemble function f
cd "$(dirname "$0")"; ../../tools/bcc32 -5 -O2 -a4 -f- -ff -k- -x- -pr -Jg -V -P -tWE -c $1.cpp 2>&1 | grep -E "Error|Warn" ; cd ../..; .venv/bin/python -I scripts/objdis.py work/ra/$1.obj "${2:-@f\$qqrpx1E}"
