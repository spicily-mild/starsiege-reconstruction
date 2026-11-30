#!/bin/bash
# usage: fd.sh SYM ADDR [funcdiff flags]  (SS_WORK=work/spmain)
cd /home/olli/claude/transfer/linux_kit/starsiege
.venv/bin/python -I scripts/funcdiff.py work/spmain2/spMainDelegate.obj "$1" "$2" $3 2>&1 | head -${LINES_MAX:-30}
