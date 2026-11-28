#!/bin/bash
# usage: fd.sh SYMPART ADDR [-s|-S]   (funcdiff for debriefDelegate.obj, mangled name part after DebriefDelegate@)
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/debrief SS_SWAPS=work/debrief/swaps.txt
(cd work && ../.venv/bin/python -I ../scripts/port_file.py ${PART:-debriefDelegate} 2>&1 | grep -E "COMPILE|Error|DIFF|^debrief" | head -20)
