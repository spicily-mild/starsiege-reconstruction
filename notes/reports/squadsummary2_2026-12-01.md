# squadsummary2 2026-12-01
Bounds: second class of the 1999 file whose first part is simGuiSquadSummaryCtrl.cpp. Part = ctor 0x4db108 (only user of vtable 0x6d6644) to end of onWake 0x4db344; next function 0x4db344 is GuiYNButton ctor. Data: literals "%s\n" "None" 0x6d662f-0x6d6637 (dword end 0x6d6638), vtable 0x6d6644. Written as one swapped part (simGuiSquadSummaryCtrl2.cpp 4db108 6d6620).
Functions (header recon/include/guiSquadSummaryCtrl2_p.h, new):
- 0x4db108 ctor 28 B (27 compiled): EXACT (port_file.py)
- 0x4db124 deleting dtor slot 7, 52 B: EXACT
- 0x4db158 onWake slot 44 (guess name 0.3), 492 B: EXACT (100.0%). Shows logo (tag 0x2345c), squad name (0x2345d), GuiTextWrap list (0x2345e) filled with gSaveGame.inventoryNames (+0x1a8: count 0x74c314, data 0x74c320) except the last, one per line, "None" if empty; list height from TextWrap::getMinYExtent; control height = list y + list height + 5.
Compiler notes: retail frame has 16 B unused below the buffer and 4 B above: reproduced with `Point2I unused1, unused3;` after `char buf[1028]` (an unused int/char[]/StringTableEntry local is dropped, Point2I kept). The buf[1028] is a layout stand-in for the unknown 4 B local (guess). `int i = 0, n = 0;` gives the xor esi/edi order. Slot 5 getClass needs DECLARE_PERSISTENT declared (0x4c5b74), else the vtable slot 5 points elsewhere (3 bytes differ in data).
Gate: ALL CHECKS PASSED (third run; the first two: one was a mis-start by `check_state --help` which runs the check; second failed on slot 5, fixed).
Lab proposals: none
```records
class_run
  file: simGuiSquadSummaryCtrl2.cpp
  retail_range: 0x4db108-0x4db344
  runs: 1 (2026-12-01 wave)
  written: 3
  exact_swapped: 3
  exact_waiting: 0
  functional: 0
  diff: 0
  left: none
  report: recon/notes/reports/squadsummary2_2026-12-01.md
```
