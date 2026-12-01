# scrollctrl2 (SimGui::GuiScrollCtrl, retail 0x4deb00-0x4ded94)
Bounds: file = ctor 0x4deb00 (only user of vtable 0x6d6f14) .. Responder thunks 0x4ded54-0x4ded8c; 0x4deaa0-0x4deaf8 are guiSlider's thunks, 0x4ded94 the helper set.
Tribes FearGuiScrollCtrl does not apply (retail size 612 = ScrollCtrl, no members, no strings); only getMouseCursorTag is a relative.
Files: recon/include/fearGuiScrollCtrl_p.h, recon/program/code/FearGuiScrollCtrl.cpp (whole, with ctor: 4/4 EXACT incl. ctor), FearGuiScrollCtrl_p1.cpp (3 functions).
Functions (names GUESSES 0.5, from slots): 0x4deb1c getMouseCursorTag EXACT (horizontal case group first in both switches); 0x4dec10 onRender EXACT; 0x4decec onWake EXACT (bma->getBitmap(24)->attribute |= 1).
Not swappable: ctor 0x4deb00 (outside brief range, C30) and the eight thunks 0x4ded54-0x4ded8c (emitted by the ctor's vtable); the whole FearGuiScrollCtrl.cpp (0x4deb00-0x4ded54 incl. thunks, EXACT) could go in once the range may include 0x4deb00: swaps line "recon/program/code/FearGuiScrollCtrl.cpp 4deb00".
Gate: ALL CHECKS PASSED with the p1 line (1115 files).
Lab proposals: none
```records
class_run:
  file: FearGuiScrollCtrl.cpp
  retail_range: 0x4deb00-0x4ded94
  runs: 1
  written: 4
  exact_swapped: 3
  exact_waiting: 1
  functional: 0
  diff: 0
  left: ctor 0x4deb00 and thunks 0x4ded54-0x4ded8c
  report: recon/notes/reports/scrollctrl2_2026-12-01.md
```
