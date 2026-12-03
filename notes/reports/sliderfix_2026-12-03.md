# sliderfix 2026-12-03: GuiSlider::onRender (0x4de48c, 805 B)
Result: EXACT (try_func.py strict SAME-SHAPE 100%; swap_preflight PREFLIGHT PASS). New part recon/program/code/guiSlider_p3.cpp.
Previous state: 81.2% (port_file.py), stop rule of gslider_2026-11-26.
What fixed it (compiler notes; guesses about the 1999 text, the bytes are exact):
- left/right/thumb bitmaps fetched as `bma->getBitmap(idx)` directly (the earlier single-use `GFXBitmapArray *baN = &*bma` locals changed the
  register choice of the whole function, the `active` byte went into al instead of cl).
- middle bitmap through a local `GFXBitmap *mid = bma->getBitmap(...)` then `sfc->drawBitmap2d(mid, &at, &stretch, GFX_FLIP_NONE)`: this alone
  gave the retail 4 byte larger frame and the x-then-y thumb point temps (`at.set(getThumbPos()+offset.x, offset.y+1)` stays plain).
- guiSlider.cpp (draft, whole file) NOT edited; p3 holds the matching text. Work copy: work/sliderfix/.
Swaps line:
```
recon/program/code/guiSlider_p3.cpp 4de48c
```
Not run: check_state --full (brief: integrate nothing).

```records
log
  session: sliderfix 2026-12-03
  text: GuiSlider::onRender 0x4de48c exact as guiSlider_p3.cpp (direct bma->getBitmap, local GFXBitmap *mid for the middle bitmap); preflight PASS
quirk
  text: a named array-pointer local (ba = &*bma) before an inline getBitmap moves the condition byte load behind the array load; a bitmap pointer local for a call argument fixes inline param temp slots
  files: recon/program/code/guiSlider_p3.cpp
```
