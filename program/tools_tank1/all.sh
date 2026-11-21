#!/bin/bash
# tank1 helper: rebuild tank_p1 and print the funcdiff -S verdict line of every function written (symbol, retail address).
# usage (repo root): recon/program/tools_tank1/all.sh
export SS_WORK=work/tank1 SS_SWAPS=work/tank1/swaps.txt
.venv/bin/python -I scripts/recon_build.py recon/program/code/tank_p1.cpp > /dev/null 2>&1 || { grep -E "Error|Fatal" work/tank1/tank_p1.log | head -20; exit 1; }
while read sym addr; do
  [ -z "$sym" ] && continue
  .venv/bin/python -I scripts/funcdiff.py work/tank1/tank_p1.obj "$sym" $addr -S 2>&1 | head -2 | cut -c1-150
done <<'LIST'
@Tank@findDef$qqri 0x42ea54
@Tank@reset$qqrv 0x42ea8c
@Tank@$bctr$qqrv 0x42ed88
@Tank@$bctr$qqrii 0x42edd4
@Tank@$bdtr$qqrv 0x42ee70
@Tank@stepGate$qqrf 0x42eed4
@Tank@onSimTimerEvent$qqrv 0x42ef30
@Tank@stepIfDue$qqrv 0x42ef4c
@Tank@tick$qqrv 0x42ef94
@Tank@aimStep$qqrv 0x42f278
@Tank@processEvent$qqrpx8SimEvent 0x42f510
@Tank@initialize$qqrv 0x42f884
@Tank@soundStart$qqrv 0x42fa44
@Tank@soundStop$qqrv 0x42fadc
@Tank@soundUpdate$qqrp6TMat3Frx7Point3F 0x42fb3c
@Tank@setPowered$qqr4bool 0x42fbb4
@Tank@onAdd$qqrv 0x42fbfc
@Tank@onDeleteNotify$qqrp9SimObject 0x42fccc
@Tank@onRemove$qqrv 0x42fcd4
@Tank@inspectRead$qqrp7Inspect 0x42fce8
@Tank@inspectWrite$qqrp7Inspect 0x42fe64
@Tank@onSimActionEvent$qqrpx14SimActionEvent 0x42ff44
@Tank@onSimMessageEvent$qqrpx15SimMessageEvent 0x430318
@Tank@processQuery$qqrp8SimQuery 0x430674
@Tank@onSimCameraQuery$qqrp14SimCameraQuery 0x430730
@Tank@loadSoundAnimEvents$qqrv 0x43080c
@Tank@onSimObjectTransformQuery$qqrp8SimQuery 0x4308fc
LIST
