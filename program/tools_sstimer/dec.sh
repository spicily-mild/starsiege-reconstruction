#!/bin/sh
# usage: dec.sh ADDR... : Ghidra decompile (retail 1.000) of each address, comments and blank lines removed
cd /home/olli/claude/transfer/linux_kit/starsiege
for a in "$@"; do .venv/bin/python -I scripts/gfn.py data/ghidra_export_retail $a | grep -v '^\s*$' | grep -v '^/\*\|^// \[' ; done
