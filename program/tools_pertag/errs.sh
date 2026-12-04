#!/bin/sh
# compile guiPersTags.cpp via preflight and print each error with the header line text
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/pertag2 SS_SWAPS=work/pertag2/swaps.txt
python3 -I scripts/swap_preflight.py recon/program/code/guiPersTags.cpp 4c598c 6ced48 > work/pertag2/pf.log 2>&1
head -2 work/pertag2/pf.log
grep Error work/preflight/guiPersTags/guiPersTags.log | grep -v "Too many" | awk '{print $2, $3}' | sort -u | sort -t' ' -k1,1 -n | head -${1:-60} | while read f l rest; do ln=$(echo $l | tr -d ':'); echo "$ln: $(sed -n ${ln}p recon/include/guiPersTags_p.h)"; done | sort -un
