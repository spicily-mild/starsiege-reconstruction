# plsummary run 2026-12-03: SimGui::GuiPlayerSummaryCtrl

Files: recon/program/code/simGuiPlayerSummaryCtrl.cpp (new), recon/include/guiPlayerSummaryCtrl_p.h (new). No swapped file edited.
Bounds: file starts at ctor 0x4da688 (only user of vtable 0x6d6288); before it helperSet_4da594.cpp, after onWake comes helperSet_4da808.cpp
(already swapped, 0x4da808-0x4da8fc) then GuiVehicleSummaryCtrl (simGuiVehicleSummaryCtrl.cpp). Class has no members (428 B = Control).
Data "%d" "%d" 0x6d6273-0x6d627b (tail part, header literals not needed, O3b).

| addr | function | guess conf | verdict |
|---|---|---|---|
| 0x4da688 | GuiPlayerSummaryCtrl() | verified RTTI | EXACT |
| 0x4da6a4 | ~GuiPlayerSummaryCtrl() slot 7 | verified | EXACT |
| 0x4da6d8 | onWake slot 44 (fills head bitmap, name, rank, drops, kills from gSaveGame.pilot; tags 0x23411-0x23415, guesses 0.3) | 0.3 | EXACT |

Compiler note: Pilot *p = &gSaveGame.pilot keeps the pilot in esi; race compare uses currentRaceName (0x74c198) into a bool (setne/and 1), the extent via `Point2I &ext`.
Preflight: `swap_preflight.py recon/program/code/simGuiPlayerSummaryCtrl.cpp 4da688 6d6273` PASS (3 of 3 exact, data equal).
Lab proposals: none.

```records
class_run
  file: recon/program/code/simGuiPlayerSummaryCtrl.cpp
  retail_range: 0x4da688-0x4da808
  runs: 1
  written: 3
  exact_swapped: 0
  exact_waiting: 3
  functional: 0
  diff: 0
  left: 0
  report: recon/notes/reports/plsummary_2026-12-03.md
```
