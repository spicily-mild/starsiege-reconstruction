# wa_tablist 2026-12-03
guiTabCtrl.cpp (20 fns, 19 exact) split around loadTabBitmaps 0x4f3a20 (stop rule, skipped): guiTabCtrl_x1.cpp (9 fns, 0x4f2f58-0x4f3a20, ctor/vtable) and guiTabCtrl_x2.cpp (10 fns, 0x4f3b48-0x4f4564). Both preflight PASS (x2 with the mid-dword data address 6d95ed, tested with the x1 line present). Caveat: x1 data [6d95e0,6d95f0) and x2 data [6d95ec,6d95f8) overlap by one dword; preflight does not flag it, check_state is the judge (not run).
```records
class_run
  file: guiTabCtrl.cpp
  retail_range: 0x4f2f58-0x4f4564
  runs: 1
  written: 19
  exact_swapped: 0
  exact_waiting: 19
  functional: 1
  diff: 0
  left: 0
  report: recon/notes/reports/wa_tablist_2026-12-03.md
```
