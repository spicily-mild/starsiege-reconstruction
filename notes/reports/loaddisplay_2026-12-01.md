# loaddisplay run, 2026-12-01 (SimGui::GuiLoadDisplay)

Bounds: the 1999 file starts at the constructor 0x4f456c (only user of vtable 0x6d9768; guiTabCtrl.cpp says the same) and ends with the nine
8-byte Responder thunks 0x4f4914-0x4f4954 (this-0x6c to ActiveCtrl slots); 0x4f495c is the GuiBmaAnimate file. The constructor (0x4f456c,
92 B) is outside this run's limit and emits the vtable 0x6d9768, the Responder vtable 0x6d9878 and the thunks (C30): NOT WRITTEN.

Files: recon/include/guiLoadDisplay_p.h (new), recon/program/code/simGuiLoadDisplay.cpp (swapped part, 0x4f45c8-0x4f4914),
variant saved recon/program/tools_loaddisplay/v_ab_fields.txt.

| addr | name (guess) | conf | verdict |
|---|---|---|---|
| 0x4f45c8 | onAdd (slot 13) | verified slot | EXACT 100% (port_file.py) |
| 0x4f462c | setWaiting (name already in waitRoomDelegate_p.h) | 0.2 | EXACT |
| 0x4f4684 | onPreRender (slot 43) | slot verified | EXACT |
| 0x4f474c | onRender (slot 30) | slot verified | EXACT (after Point2I pair, RectI r, long double 0.1L) |
| 0x4f4914-0x4f4954 | 9 Responder thunks | - | NOT WRITTEN (need constructor/vtable, outside limit) |

Layout (guesses 0.3): bar Resource<GFXBitmap> +0x2e0 (tag 0x27133), startTime +0x2e4, blinkTime +0x2e8, blinkOn +0x2ec, phase +0x2f0; size 0x2f4 = 756 (RTTI).
Compiler notes: SimTime temp for `now - start` (`t = now; t -= start`); `0.1L *` gives fld xword; `flags.test(Visible)` directly (isVisible()
adds a second setne); two Point2I locals declared `Point2I b, a;` with chained `b.y = a.y = ...` match store order; drawRect3d_f(&r, 1.0f, color)
is the 3-arg rect call (vtable +0x10).
New: waitRoomDelegate_p.h GuiLoadDisplay stand-in (setWaiting only) should be replaced by guiLoadDisplay_p.h's class later (header request).

Gate: tools/check_state --full: ALL CHECKS PASSED (1104 swaps).
Lab proposals: none.

```records
class_run
  file: GuiLoadDisplay file (4 of 5 pieces: onAdd, setWaiting, onPreRender, onRender)
  retail_range: 0x4f456c-0x4f4954
  runs: loaddisplay 2026-12-01
  written: 4 of 14
  exact_swapped: 4
  exact_waiting: 0
  functional: 0
  diff: 0
  left: constructor 0x4f456c (emits vtable 0x6d9768/0x6d9878 and the nine Responder thunks 0x4f4914-0x4f4954)
  report: recon/notes/reports/loaddisplay_2026-12-01.md
```
