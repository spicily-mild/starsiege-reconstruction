#!/bin/bash
# dc03: compact retail case view: no addresses, no pop ecx / push reg, frame reloads merged (usage: compact.sh ORDER)
cd "$(dirname "$0")/../../.."
.venv/bin/python -I recon/program/tools_dc_skel/case.py $1 2>&1 | sed 's/^\([0-9a-f]*\)  /\1 /' | grep -v " pop ecx\| push e[abcd]x$\|mov e[abcd]x, dword ptr \[ebp - 0x[0-9a-f]*\]$" | cut -c1-80
