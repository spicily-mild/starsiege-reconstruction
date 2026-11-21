#!/bin/bash
# herc1 helper: rebuild herc_p1 and print the funcdiff -S verdict line of every function written (symbol, retail address).
# usage (repo root): recon/program/tools_herc1/all.sh
export SS_WORK=work/herc1 SS_SWAPS=work/herc1/swaps.txt
.venv/bin/python -I scripts/recon_build.py recon/program/code/herc_p1.cpp > /dev/null 2>&1 || { grep -E "Error|Fatal" work/herc1/herc_p1.log | head -20; exit 1; }
while read sym addr; do
  [ -z "$sym" ] && continue
  .venv/bin/python -I scripts/funcdiff.py work/herc1/herc_p1.obj "$sym" $addr -S 2>&1 | head -2 | cut -c1-150
done <<'LIST'
@Herc@findDef$qqri 0x49aacc
@Herc@stepGate$qqrf 0x49aefc
@Herc@onSimTimerEvent$qqrv 0x49af58
@Herc@stepIfDue$qqrv 0x49af74
@Herc@tick$qqrv 0x49afbc
@Herc@initialize$qqrv 0x49b5ec
@Herc@onRemove$qqrv 0x49b774
@Herc@onAdd$qqrv 0x49b79c
@Herc@onDeleteNotify$qqrp9SimObject 0x49b86c
@Herc@inspectRead$qqrp7Inspect 0x49b884
@Herc@inspectWrite$qqrp7Inspect 0x49ba00
@Herc@onSimMessageEvent$qqrpx15SimMessageEvent 0x49be10
@Herc@processQuery$qqrp8SimQuery 0x49c148
@Herc@onSimCameraQuery$qqrp14SimCameraQuery 0x49c204
@Herc@loadSoundAnimEvents$qqrv 0x49c2e0
@Herc@onSimObjectTransformQuery$qqrp8SimQuery 0x49c3d0
LIST
