# b_textformat 2026-12-03: GuiTextWrap::onRender 0x4ff944 (blocker)
Result: no match, stop rule. Best remains the existing draft: 694 B vs 686, 90.6% (-S, try_func.py); strict 71.1%.
Round 1 (left/right edge rects): field-by-field after RectI() (no default ctor path: compile error), RectI(0,0,0,0) then field stores (680 B, 85.4% -S; left only 691 B, 84.9%).
Round 2: RectI(Point2I, Point2I) with Point2I temps for both rects: 752 B, 92.1% -S but 66 B too large, strict 72.1%.
Retail left rect: x0 and y0 are stored ([-0x68],[-0x64]) before x1 (inc) and y1 are computed, with frame->height reloaded; our ctor form computes x1 early and keeps the height in edi. Not reached.
No source edited; no .new.cpp.
```records
log
  session: b_textformat 2026-12-03
  text: GuiTextWrap::onRender 0x4ff944 two more rounds (RectI field stores, RectI(Point2I,Point2I)): best still 90.6% -S (92.1% but 752 B with Point2I temps); stays at stop rule
```
