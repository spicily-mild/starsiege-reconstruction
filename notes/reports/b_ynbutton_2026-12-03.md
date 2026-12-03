# b_ynbutton 2026-12-03: GuiYNButton::renderYes 0x4db52c (blocker)

Result: not exact; two rounds, first difference unmoved (86.3% strict, 95.9% -S, port-file-style figure via try_func.py).
Retail: the RectI is stored at [ebp-0x70..-0x64] with lowerR.x's `dec ecx` done late and the text pointer (str) spilled
(mov [ebp-0x60],edi; mov edx,[ebp-0x60]; push edx); tp.x also goes through a slot [ebp-0x5c]. Compiled frame 0x6c vs 0x70.
Round 1 (text/font temp before drawText_p): `const char *s2=str` 83.6%, `GFXFont *f` 85.5%.
Round 2 (rect construction): ly local 84.3%, rx local 84.9%, RectI then lowerR.x-- 86.0%, Point2I pair + RectI(ul,lr) 76.5%,
RectI(Point2I,Point2I) 76.5%, field-wise assignment 42.5%. None adds the extra slot. Variants in work/b_ynbutton/ (not backed up, trivial).
Verdict: stays DIFF at the stop rule (slot allocation, not register only). No .new.cpp written.

```records
blocker
  file: simGuiYNButton.cpp (whole file 0x4db344-0x4dc020)
  blocker_addr: 0x4db52c
  what_differs: renderYes frame 0x70 vs 0x6c; rect and tp.x/str temps take an extra slot in retail; 2 further rounds (9 variants, none moves first difference)
  source: b_ynbutton 2026-12-03
