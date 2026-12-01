# SimGui::HudTitleWin class run, 2026-12-01 (agent hudtitlewin)

File: recon/simgui/code/simGuiHudTitleWin.cpp (name a guess 0.4), whole file, retail 1.000 0x50ad94-0x50b31c. 12 functions written (ctor, onWake, slots 65/62/30/40/0/1/11/12, hasDescendant 0x50b154, titleHeight 0x50b230), all EXACT (port_file.py 100%). The 10 Responder thunks 0x50b2cc-0x50b314 are compiler generated (vtable of the ctor), not written.
Bounds: thunks 0x50acf4-0x50ad8c end the HudButton file; 0x50b31c = HudHintWin ctor.

Functions (guessed names 0.3 unless retail vtable): 0x50ad94 ctor; 0x50adcc onWake (calls hudSlot63(hudScale)); 0x50ae00 hudSlot65 (same idiom as GuiTitleWin::layout in simGuiTicker_p1.cpp: tag 0x231b9, body TextWrap 0x231ba, clamp 0x94); 0x50aee4 hudSlot62; 0x50af64 onRender (exact only with `(offset.y + extent.y - 1)` in parentheses: permuter inline_var); 0x50b154 hasDescendant (recursive control-tree search, GUESS 0.3); 0x50b1c4 getMouseCursorTag (HudBaseCtrl's without the hudFlag1c8 test); 0x50b230 titleHeight (font height + 2*spacing; 0x1fc is sets[].font, not a bitmap); 0x50b274/298/2bc/2c4 write/read/inspectRead/inspectWrite = calls to HudSimpleText.

Header change (simGuiHud2.h, class HudTitleWin only): ctor comment fixed; titleHeight comment (font, not bitmap); added `bool hasDescendant(Control *parent, Control *target);`.
Gate: tools/check_state --full: ALL CHECKS PASSED (with the line below). UNRESOLVED-AFTER-SWAP: none.
Request (not made): simGuiHud.h ResourceSet comment says `bitmap` at +0x18 is read by titleHeight; it is the font at 0x1fc (sets[].font), the bitmap member is another field.

Lab proposals: none

```records
class_run
  file: simGuiHudTitleWin.cpp
  retail_range: 0x50ad94-0x50b31c
  runs: 1
  written: 12
  exact_swapped: 12
  exact_waiting: 0
  functional: 0
  diff: 0
  left: none (thunks 0x50b2cc-0x50b314 compiler generated)
  report: recon/notes/reports/hudtitlewin_2026-12-01.md
quirk
  text: bcc32 5.02: RectI r(x, y, x2, (y + h - 1)) with the parentheses around the last argument compiles differently from without (inline-ctor argument temp order)
  files: recon/simgui/code/simGuiHudTitleWin.cpp
```
