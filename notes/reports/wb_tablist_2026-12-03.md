# wb_tablist 2026-12-03
No new work: wa_tablist already wrote guiTabCtrl_x1.cpp (0x4f2f58) and guiTabCtrl_x2.cpp (0x4f3b48), all 19 functions exact (port_file.py). loadTabBitmaps 0x4f3a20 skipped (stop rule). Re-ran swap_preflight: both PREFLIGHT PASS. range_state still shows "unstarted" (status table stale). Retail 0x4f453c-0x4f4564 are ActiveCtrl mouse thunks inside x2.
Request: add both lines to tools/swaps.txt (x2 with mid-dword data 6d95ed; x1 data [6d95e0,6d95f0) overlaps x2 by one dword, only check_state judges).
```records
class_run
  file: guiTabCtrl.cpp
  retail_range: 0x4f2f58-0x4f4564
  runs: 2
  written: 0
  exact_swapped: 0
  exact_waiting: 19
  functional: 1
  diff: 0
  left: 0
  report: recon/notes/reports/wb_tablist_2026-12-03.md
```
