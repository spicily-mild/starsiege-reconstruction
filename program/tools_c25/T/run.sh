#!/bin/sh
# usage: run.sh file.cpp [mangled-symbol ...]  compiles into work/c25_T, lists functions, disassembles named ones
R=/home/olli/claude/transfer/linux_kit/starsiege; cd $R
b=$(basename $1 .cpp); mkdir -p work/c25_T
cp recon/program/tools_c25/T/*.h recon/program/tools_c25/T/$b.cpp work/c25_T/ 2>/dev/null
(cd work/c25_T && ../../tools/bcc32 -5 -O2 -a4 -f- -ff -k- -x- -pr -Jg -V -P -tWE -c $b.cpp 2>&1 | grep -E "Error")
shift
if [ $# -eq 0 ]; then .venv/bin/python -I scripts/objdis.py work/c25_T/$b.obj | head -40; else for s in "$@"; do .venv/bin/python -I scripts/objdis.py work/c25_T/$b.obj "$s"; done; fi
