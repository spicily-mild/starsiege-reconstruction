#!/bin/sh
# navmw14 helper: build recon/ts3/code/esNavMarkerFp_w14_p1.cpp and print the funcdiff summary (usage: try.sh [-S|-s] [lines])
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/navmw14 SS_SWAPS=work/navmw14/swaps.txt
.venv/bin/python -I scripts/port_file.py recon/ts3/code/esNavMarkerFp_w14_p1.cpp --all 2>&1 | grep -i "compile\|error" | head
.venv/bin/python -I scripts/funcdiff.py work/navmw14/esNavMarkerFp_w14_p1.obj '@FootprintsAddQuad@addQuad$qqrp7Point3Ft1p16CollisionSurface' 0x489c84 $1 2>&1 | head -${2:-3}
