#!/bin/sh
# usage: try_pal.sh  (compiles hudPalModCtrl and prints the setPalMode row)
cd /home/olli/claude/transfer/linux_kit/starsiege/work && ../.venv/bin/python -I ../scripts/port_file.py hudPalModCtrl --all 2>&1 | grep "setPalMode\|rror"
