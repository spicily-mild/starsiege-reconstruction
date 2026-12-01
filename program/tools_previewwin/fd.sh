#!/bin/sh
# usage: fd.sh SYMTAIL ADDR [flags]   (funcdiff of work/previewwin/simGuiPreviewWin.obj)
cd /home/olli/claude/transfer/linux_kit/starsiege
S=$1; A=$2; shift 2
.venv/bin/python -I scripts/funcdiff.py work/previewwin/simGuiPreviewWin.obj "@SimGui@GuiPreviewWin@$S" $A "$@"
