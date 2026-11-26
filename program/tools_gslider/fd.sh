#!/bin/sh
# usage: fd.sh SYM ADDR [flags]   (rebuilds via port_file first when REBUILD=1)
cd /home/olli/claude/transfer/linux_kit/starsiege/work
export SS_WORK=work/gslider SS_SWAPS=work/gslider/swaps.txt
[ -n "$REBUILD" ] && ../.venv/bin/python -I ../scripts/port_file.py guiSlider --all >/dev/null 2>&1
SYM=$1; ADDR=$2; shift; shift
../.venv/bin/python -I ../scripts/funcdiff.py gslider/guiSlider.obj "$SYM" 0x$ADDR "$@"
