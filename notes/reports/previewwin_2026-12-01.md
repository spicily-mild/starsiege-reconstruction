# previewwin (SimGui::GuiPreviewWin), 2026-12-01

Bounds: file 0x4e081c-0x4e12e4. Evidence: simGuiTicker_p1.cpp (GuiTitleWin) ends with the Responder thunks 0x4e07d4-0x4e0814 (file-end marker) and names 0x4e081c as the
next file's setUpdate thunk (vtable 0x6d4b04 slot 43). 0x4e12e4 is GuiPaletteCtrl::onWake (next file). Constructor is NOT in range (0x4d3948, TaggedClass ctor elsewhere).
Own literals: "%s.pal" 0x6d736d, "%s.bmp" 0x6d7374 (end 0x6d737a, dword end 0x6d737c); 0x6d7368 ".sae" is the previous file's.

Functions (confidence of names: all guesses 0.3-0.4):
- 0x4e081c onPreRender (slot 43, thunk to Control::setUpdate): 6 B compiled vs 8 B retail slot, identical after normalisation (funcdiff -s). Not swappable alone before onRender (contiguity).
- 0x4e0824 onRender (slot 30, 1847 B): DIFF, 89.0% (funcdiff -S). Rects/points are built from temporaries in retail; permuter (1 round) best 89.8% -S, not exact. Stop rule.
- 0x4e0f5c loadFrame(tag) (190 B): DIFF 89.3% (funcdiff -S); retail spills this/tag at entry (same as GuiTitleWin::loadBitmaps 0x4e0248, sibling stuck the same way). Stop rule.
- 0x4e101c onAdd (slot 13, 34 B): EXACT.
- 0x4e1040 setBitmap(const char*) (guess, 676 B): EXACT. Key: `if (!((bool)palRes && (bool)preview)) {unlock both via = (ResourceObject*)0; return false;}`, pal copy loop i<=99, no explicit pal.unlock().

Layout: +0x2e0 Resource<GFXBitmapArray> frame (tag 0x2981e), +0x2e4 Resource<GFXPalette> palRes, +0x2e8 Resource<GFXBitmap> preview; SimpleText fields hFont 0x1cc, hFontHL 0x1d0, text 0x1d8, textVPosDelta 0x2d8. Strings tags 0x1fc21/0x1fc22 (HL font text, shown when no preview).

Gate: tools/check_state --full: ALL CHECKS PASSED (with the p2 line). Part p2 = onAdd + setBitmap, text 0x4e101c (710 B), data 0x6d736d (MIDDW widens to 0x6d736c, 16 B).
Parts cannot start at 0x4e081c until onRender and loadFrame are exact (contiguity).
Files: recon/include/guiPreviewWin_p.h, recon/program/code/simGuiPreviewWin.cpp (draft: thunk, onRender, loadFrame, onAdd, setBitmap), simGuiPreviewWin_p2.cpp, recon/program/tools_previewwin/fd.sh.
Lab proposals: none

```records
class_run:
  file: simGuiPreviewWin.cpp
  retail_range: 0x4e081c-0x4e12e4
  runs: 1
  written: 5
  exact_swapped: 2
  exact_waiting: 0
  functional: 0
  diff: 2
  left: onPreRender thunk (identical, waits for onRender), onRender 89% -S, loadFrame 89% -S
  report: recon/notes/reports/previewwin_2026-12-01.md
```
