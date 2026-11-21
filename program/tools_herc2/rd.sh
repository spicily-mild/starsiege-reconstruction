#!/bin/bash
# usage: rd.sh START LEN  (retail disassembly)
cd /home/olli/claude/transfer/linux_kit/starsiege && .venv/bin/python -I scripts/retdis.py "$@"
