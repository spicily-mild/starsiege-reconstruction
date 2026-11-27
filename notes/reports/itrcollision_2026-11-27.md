# itrcollision 2026-11-27
Back-port of Tribes itrcollision.cpp. Changes vs Tribes: removed hitSolidNode (retail class 156 B; collide(Box3F) returns size()!=0 after setting stepVector; ITRPolyBSPClip::collide sets no flag). Header recon/include/itrcollision.h already had the retail form (used as is).
Written: 16 functions 0x5fe430-0x6004f6, all EXACT, gate ALL CHECKS PASSED (805 files). 
NOT WORKED: static ctor 0x6004f8, static dtor 0x600510, Vector<> template instances 0x600558/0x600588/0x6005a4/0x60063c/0x600700 (6 functions); they would be a tail part with the polyBSP static (0x75d950, vtable 0x700194).
Lab proposals: none
```records
class_run:
  file: ITRCollision (itrcollision.cpp)
  retail_range: 0x5fe430-0x6004f6
  runs: itrcollision 2026-11-27
  written: 16
  exact_swapped: 16 in 1 part
  exact_waiting: 0
  functional: 0
  diff: 0
  left: static ctor/dtor of polyBSP 0x6004f8/0x600510 and Vector instances 0x600558-0x600954
  report: recon/notes/reports/itrcollision_2026-11-27.md
```
