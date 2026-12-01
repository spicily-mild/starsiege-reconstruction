# bitmapctrl class run, 2026-12-01 (SimGui::HudBitmapCtrl, retail 0x50b31c-0x50b8a0)

Bounds: file 0x50b31c-0x50b8a0 (ctor of HudBitmapCtrl first; the 0x50b2cc-0x50b314 thunks end the HudTitleWin file before it; the Responder
thunks 0x50b858-0x50b898 end this file; 0x50b8a0 is the ctor of the next class, vtable 0x6dcec8, brief says HudCloseBox, FileRStream twin guess).
Data: ".sae .dtb .dtf" (C38 includes) + "IDBMP_*" x2, 0x6dcd3c-0x6dcd5b. Class = hudManager_p.h's stand-in HudHintWin (0x1fc B, ctor 0x50b31c, addEntry 0x50b38c).
Tribes relative: BitmapCtrl (simGuiBitmapCtrl.cpp).

Files: recon/include/hudBitmapCtrl_p.h, recon/program/code/hudBitmapCtrl.cpp (full draft), _p1.cpp (onAdd), _p2.cpp.

| addr | function (guess) | verdict |
| 0x50b31c | HudBitmapCtrl ctor | EXACT (waits for class, C30) |
| 0x50b36c | onAdd (slot 13) | EXACT, UNPLACED x5 (identical twin shapes), swaps line by hand; part p1 |
| 0x50b38c | setBitmapTag (0.3) | EXACT, not swapped: hudManager_p4.cpp calls it as HudHintWin::addEntry (name conflict) |
| 0x50b39c | loadBitmaps (0.3) | DIFF 60.9% (port_file), 289 vs 294 B. Block 2 of the two tag loads: retail keeps &bmp[1] in ebp and copies it to esi for the assignment, tests via ebp; every spelling (pointer, reference, member) gives one register. Block 1 matched in 3 spellings. Permuter timed out (machine load). Stop rule. |
| 0x50b4c4 | hudSlot65 | EXACT (extent.set(width,height)) |
| 0x50b524 | onRender | EXACT (setHazeSource(NONE), setShadeSource(NONE), setAlphaSource(NONE), setAlphaSource(CONSTANT), setConstantAlpha(0.7f), drawBitmap2d) |
| 0x50b5d8 / 0x50b6b8 | inspectWrite / inspectRead | EXACT (ids 400032/33 "IDBMP_*", 400034 hudScale) |
| 0x50b754 / 0x50b7e0 | write / read | EXACT (read via pointer locals) |
Thunks 0x50b858-0x50b898 compiler generated (Responder +0x6c), not written.

Swapped: p2 0x50b4c4-0x50b858 (6 functions, 916 B... see swaps) and p1 (onAdd, 32 B incl. pad).

Requests: header hudManager_p.h: rename HudHintWin to include hudBitmapCtrl_p.h's HudBitmapCtrl (or make HudHintWin::addEntry = HudBitmapCtrl::setBitmapTag), then setBitmapTag and the ctor (with the whole class) can be swapped; 0x50b858.. thunks follow.
Lab proposals: none.
