# pausectrl 2026-12-05: SimGui::GuiPauseCtrl, retail 0x506e34-0x506f34

File recon/program/code/simGuiPauseCtrl.cpp, private header recon/include/guiPauseCtrl_p.h. Swaps line: `recon/program/code/simGuiPauseCtrl.cpp 506e34 6dbf44`.
Bounds: starts after helperSet_506d40 (ends 0x506e34), ends with 4 zero pad bytes before helperSet_506f38 (0x506f38). No constructor (inline in TaggedClass create).
Functions (names GUESSES; onRemove from function_names_recon.csv, slots 43/44 from Control):
- 0x506e34 GuiPauseCtrl::onWake (0.4) EXACT; 0x506e58 onRemove EXACT; 0x506eb8 onPreRender (0.4) EXACT. 3 of 3.
Findings: member +0x1ac `paused` (guess 0.3); 0x74d85c = gSaveGame.flag16f0; 0x6b4810 = stepLimit (netStats_p3 owns that name: first relink used unk6b4810 and failed; one name per address); root +0x114 is GWWindow::active (isActive()); 0x75796c GWMain::foreground.
onWake needs `bool on = gSaveGame.flag16f0; if (on)` for mov al/test al (not cmp byte).
Gate: tools/check_state --full: ALL CHECKS PASSED.
Lab proposals: none.

```records
class_run
  file: recon/program/code/simGuiPauseCtrl.cpp
  retail_range: 0x506e34-0x506f34
  runs: 1
  written: 3
  exact_swapped: 3
  exact_waiting: 0
  functional: 0
  diff: 0
  left: 0
  report: recon/notes/reports/pausectrl_2026-12-05.md
```
