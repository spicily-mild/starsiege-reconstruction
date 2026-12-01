# vehicleview run 2026-12-01 (SimGui::GuiVehicleView, retail 0x4edddc-0x4ee090)

Bounds: the 1999 file is 0x4edc10-0x4ee08f. It starts after the GuiShapeView file's Responder thunks (0x4edbc0-0x4edc0f); a helper set (0x4edc10-0x4eddaf, 0x4edcbc part swapped) comes first, then the constructor 0x4eddb0 (first vtable user, vtable 0x6d8c5c, 44 B, outside my limits). It ends with the ten 8-byte Responder thunks 0x4ee040-0x4ee08f (add eax,-0x6c; jmp), compiler output that belongs to the constructor (C30). 0x4ee090 starts the next file's helper set (helperSet_4ee090.cpp). No data of its own.

Functions (all names GUESSES; port_file.py 100.0% each):
- 0x4edddc onRemove (slot 14, verified vtable slot; body from Ghidra) EXACT 71/71
- 0x4ede24 onDeleteNotify (slot 18) EXACT 30/30
- 0x4ede44 showFile (0.2) EXACT 63/63
- 0x4ede84 loadVehicle (0.2) EXACT 70/70
- 0x4edecc setVehicle (0.2) EXACT 369/369. Needed `deleteNotify(vehicle)` (not `v`), a local `Thread *thread = q.thread`, constants pitch 0.27f, yaw 3.68f (0x406b851f). Query struct VehicleShapeQuery copied from DamageShapeQuery (simGuiHudDamage.h; type 0x494).
- thunks 0x4ee040-0x4ee088: not written (come with the constructor 0x4eddb0, outside limits).
Written 5, exact 5, DIFF 0; part bytes 0x4edddc-0x4ee03c = 604 B of code (612 B with padding).

Files: recon/include/guiVehicleView_p.h (new, private; copy in recon/program/tools_vehicleview/), recon/program/code/simGuiVehicleView.cpp (draft), simGuiVehicleView_p1.cpp (the part). Uses vehicle_p.h (Vehicle, HercImage) as it is. Part has an unreferenced 8 B `.sae` _DATA that the relink leaves out (O3).
Gate: tools/check_state --full: ALL CHECKS PASSED (first run timed out at 590 s on a cold object cache; baseline then the run with the line passed).
Requests: the constructor 0x4eddb0 (vtable 0x6d8c5c, thunks 0x4ee040-0x4ee08f) belongs to the same file; a fresh run could write it with the thunks as part 0x4eddb0 once its range is allowed.
Lab proposals: none.

```records
class_run
  file: SimGui::GuiVehicleView file (onRemove, onDeleteNotify, showFile, loadVehicle, setVehicle)
  retail_range: 0x4edddc-0x4ee03f
  runs: vehicleview 2026-12-01
  written: 5 of 6
  exact_swapped: 5
  exact_waiting: 0
  functional: 0
  diff: 0
  left: constructor 0x4eddb0 and thunks 0x4ee040-0x4ee08f
  report: recon/notes/reports/vehicleview_2026-12-01.md
```
