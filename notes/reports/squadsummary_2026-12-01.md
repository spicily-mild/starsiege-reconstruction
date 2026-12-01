# squadsummary 2026-12-01
Bounds: file starts at ctor 0x4dadbc (only user of vtable 0x6d6508), follows helperSet_4dacc8; after onWake comes helperSet_4db014 and GuiSquadMissionHistoryCtrl (0x4db108, not written: outside limits). Data literals 0x6d64e8-0x6d64fc.
Functions (recon/program/code/simGuiSquadSummaryCtrl.cpp, header recon/include/guiSquadSummaryCtrl_p.h, new):
- 0x4dadbc ctor (27 B vs 28 B padded) identical after normalisation; 0x4dadd8 deleting dtor 50 B identical; 0x4dae0c onWake (slot 44, guess names) 517 B same size, funcdiff -S identical, raw 99.4% (funcdiff.py): add edi/esi order of the two row pointers differs (register allocation). Tried 11 spellings + permuter.
Names (GUESS 0.3): logo (+0x1ac GuiButton*), name (+0x1b0 SimpleText*); globals 0x74d854/58 are gSaveGame.str16e8/str16ec; tags 0x23443-0x2344c; "%d" prints Pilot::kills.
Not swapped: onWake not exact, so the part waits (ctor C30).
Lab proposals: none
```records
class_run
  file: simGuiSquadSummaryCtrl.cpp
  retail_range: 0x4dadbc-0x4db014
  runs: 1 (2026-12-01 wave)
  written: 3
  exact_swapped: 0
  exact_waiting: 2
  functional: 1
  diff: 0
  left: GuiSquadMissionHistoryCtrl 0x4db108-0x4db344 not worked (outside limits)
  report: recon/notes/reports/squadsummary_2026-12-01.md
```
