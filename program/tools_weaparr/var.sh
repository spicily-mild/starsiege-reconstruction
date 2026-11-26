#!/bin/bash
# usage: var.sh PARTFILE SYMBOL ADDR  (reads variant bodies from stdin files listed)  -- helper: compile file and print funcdiff -S line
f=$1; sym=$2; addr=$3
.venv/bin/python -I scripts/port_file.py $f 2>&1 | grep -F "$sym" | cut -c1-200
