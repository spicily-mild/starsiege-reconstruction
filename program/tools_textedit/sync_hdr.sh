#!/bin/bash
cd /home/olli/claude/transfer/linux_kit/starsiege
for i in $(seq 1 30); do cp recon/program/tools_textedit/guiTextEdit_p.h.src recon/include/guiTextEdit_p.h 2>/dev/null && exit 0; sleep 10; done; exit 1
