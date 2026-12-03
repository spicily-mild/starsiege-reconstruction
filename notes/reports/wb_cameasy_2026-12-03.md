# wb_cameasy 2026-12-03 (SimCameraEasy 0x4088ec-0x40b74c; short run)
x1/x2/x4 already in the relink list (not re-touched).
- 0x40a1cc | SimCameraEasy::onDeleteNotify | 43 B | EXACT (try_func strict 100%), swappable. Why x3 failed: the preflight of the line without a data address fails (literal "focusCamera(\"player\");" starts at 0x6b53b3, mid-dword). The mid-dword device works: line `recon/program/code/simCameraEasy_x3.cpp 40a1cc 6b53c2` -> PREFLIGHT PASS (placement data 0x6b53c0-0x6b53dc, equal to retail).
- 0x4090ac | ~SimCameraEasy | 76 B | not swappable alone (vtable 0x6b54c8, C30); not retried.
- 0x40a1f8 | tickMode4 | 796 B | DIFF 65% (earlier funcdiff). Two rounds this run: retail frame 0x94 with q at esp+0x20 (mine 0x8c, q at 0xc): 0x14 bytes of temporaries below q, and retail copies world->fwd component by component via eax (three mov pairs). Component-wise assignment and an extra Point3F local do not change this (33% worse). Probably by-value Point3F inline helpers; left at stop rule.
Requests: none (use the line above as given, with the 6b53c2 argument).
Lab proposals: none
```records
class_run
  file: recon/program/code/simCameraEasy.cpp
  retail_range: 0x4088ec-0x40b74c
  runs: 2
  written: 5
  exact_swapped: 0
  exact_waiting: 4
  functional: 0
  diff: 2
  left: 11
  report: recon/notes/reports/wb_cameasy_2026-12-03.md
```
