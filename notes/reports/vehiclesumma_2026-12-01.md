# vehiclesumma 2026-12-01: SimGui::GuiVehicleSummaryCtrl (retail 0x4da8fc-0x4dacc8)

Bounds: file starts at ctor 0x4da8fc (only user of vtable 0x6d63d0); helper set 0x4da808-0x4da8fc precedes (helperSet_4da808.cpp); showVehicle ends with its float constants at 0x4dacc8, then helperSet_4dacc8.cpp and the GuiSquadSummaryCtrl ctor 0x4dadbc. Data 0x6d63a0-0x6d63c4 (.dtb .dtf .sae .veh .fvh %.2f %.2f), then type descriptor ptr and vtable 0x6d63d0.

Functions (all EXACT, port_file.py):
- 0x4da8fc ctor (28 B); 0x4da918 deleting dtor, slot 7 (52 B); 0x4da94c onWake, slot 44 (228 B, four dynamic_casts: TextWrap +0x1b8, SimpleText +0x1b0/+0x1b4, GuiVehicleView +0x1ac, then autoRotate=false); 0x4daa30 showVehicle (GUESS 0.3, 664 B incl. constants).
- Names are guesses (0.3): icon/speed/mass/name members, showVehicle, EngineTerm (inline engine speed term, view of EngineState).

Compiler notes: the mixed float/double zero constants of the inlined term() (0x4dac98 float, 0x4dac9c double) come from `if (rec==0) return 0.0f; return def==0 ? 0.0 : expr;` in a float function; the 4th cast class is GuiVehicleView (RTTI 0x4c8ca8), not GuiVehIcon; blobs are gSaveGame.blobs (0x74c2dc), a private extern gave an unresolved external; header literal order .dtb .dtf .sae = include grdBlock, grdFile, simAction. Slot 5 getClass 0x4c5b44 is another TU (DECLARE_PERSISTENT only).
Note: guiSquadController_p.h still has a stand-in GuiVehicleSummaryCtrl (showVehicle 0x4daa30); it may take the real header later.
Files: recon/include/guiVehicleSummaryCtrl_p.h, recon/program/code/simGuiVehicleSummaryCtrl.cpp. Gate: ALL CHECKS PASSED (3rd run).
Lab proposals: none.

```records
class_run
  file: simGuiVehicleSummaryCtrl.cpp
  retail_range: 0x4da8fc-0x4dacc8
  runs: 1
  written: 4
  exact_swapped: 4
  exact_waiting: 0
  functional: 0
  diff: 0
  left: 0
  report: recon/notes/reports/vehiclesumma_2026-12-01.md
```
