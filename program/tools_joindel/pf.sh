#!/bin/sh
# joindel helper: port_file / funcdiff with the agent's own work folder
cd /home/olli/claude/transfer/linux_kit/starsiege || exit 1
export SS_WORK=work/joindel SS_SWAPS=work/joindel/swaps.txt
mkdir -p work/joindel
cd work
case "$1" in
  pf) shift; ../.venv/bin/python -I ../scripts/port_file.py "$@" ;;
  tv) shift; cd ..; ./.venv/bin/python -I scripts/try_variants.py "$@" ;;
  fd) shift; ../.venv/bin/python -I ../scripts/funcdiff.py "$@" ;;
esac
