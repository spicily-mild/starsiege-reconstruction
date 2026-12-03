# b_celllist 2026-12-03: blocker 0x4e7718 (guiCellList write/read, 140 B)
Not a code difference. The twin recon/twins/int/code/GuiCompList_4e99d8.cpp named the base class of GuiCompList `GuiContainer`, so its calls
at 0x4e99d8 / 0x4e9a10 referenced `@GuiContainer@write$...`, not `@SimGui@GuiCellList@write$...` (0x4e7718 / 0x4e775c). Fix written:
recon/twins/int/code/GuiCompList_4e99d8.new.cpp (stand-in base moved into namespace SimGui, renamed GuiCellList; same layout).
try_func strict: both functions SAME-SHAPE 100%. swap_preflight (4e99d8): placement OK, 2 externals, 0 undefined. Line 304 of tools/swaps.txt
(`recon/twins/int/code/GuiCompList_4e99d8.cpp 4e99d8`) stays; the lead replaces the file with the .new.cpp content, then adds the gcell
parts p2b (0x4e7718-0x4e779f, write/read) per recon/notes/reports/gcell_2026-11-26.md (p2 / p3 split already in the list).
Not run: the full relink / name_conflicts (deadline). Second blocker 0x4e75b4 (onRender, 100 B) not reached.
Lab proposals: none
```records
blocker
  file: guiCellList.cpp
  waiting_bytes: 140
  blocker_addr: 0x4e7718
  what_differs: twin base name fixed in GuiCompList_4e99d8.new.cpp (SimGui::GuiCellList); preflight OK; swap the gcell write/read part with it
  tried: 1 round, b_celllist 2026-12-03
```
