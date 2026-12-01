#!/bin/sh
# usage: fd.sh SYMSUBSTR ADDR [flags]  -- funcdiff of work/guicomplist/guiCompList.obj
cd /home/olli/claude/transfer/linux_kit/starsiege/work
export SS_WORK=work/guicomplist SS_SWAPS=work/guicomplist/swaps.txt
OBJ=${OBJ:-guicomplist/guiCompList.obj}
SYM=$(../.venv/bin/python -I - "$1" <<'PY'
import sys,subprocess,re
o=subprocess.run(['strings','-a','guicomplist/guiCompList.obj'],capture_output=True,text=True).stdout
for l in o.split('\n'):
    if l.startswith('@SimGui@GuiCompList@'+sys.argv[1]+'$'): print(l); break
PY
)
shift
../.venv/bin/python -I ../scripts/funcdiff.py $OBJ "$SYM" "$@" 2>&1 | head -${LINES_MAX:-40}
