# b_fancylist: simGuiFancyList.cpp blocker 0x4f830c (2026-12-03)

Result: scrollSelectionVisible (0x4f90a4) now SAME-SHAPE 100.0% (try_func.py strict). Was 60.2% (port_file.py).
Fix: the condition caches fixedSize.y in a local by assignment, `int fy; ... selectedRow >= (fy = fixedSize.y) && visible`, and the
body uses `(selectedRow - fy)`. This reproduces retail's single load of fixedSize.y into ecx, reused for the subtraction.
New source: recon/simgui/code/simGuiFancyList.new.cpp (only this function changed). Whole file is still parked (literals end
mid-dword), so no swaps line changes: the parked line stays.

Still different (two rounds each, stop rule):
- onMouseDown 0x4f830c: 92.6% (try_func). Retail keeps pt.y in eax with no edi; ours caches pt.y in edi (push edi, extra frame). Tried headerHeight < pt.y.
- findColumnHit 0x4f8f0c: 42.4%. Retail: this in esi, col pointer in ebx (ecx); ours this=ebx, col=esi. Tried operand order of the `last` ternary, order of locals x/right/last.
- onRenderColumnHeader 0x4f9914: 98.9%. Retail `lea edi,[eax-1]; test; lea p` after the call; ours computes p before the test. Tried 5 spellings of the for-init; best stays 98.9%.
- GuiFancyScrollList::resizeChildren 0x4fa0c4: 70.5% -> 76.2% with a local `const Resource<GFXBitmapArray> &bmr = scrollCtrl->getBitmapArray();` and `if (bool(bmr))` (variant r0 in work/b_fancylist/r0.cpp, NOT in the .new.cpp). Retail keeps the member address in ebp and loads it twice, frame 0x24 vs 0x18: another local still missing.
- onRender 0x4f91e0, renderColumn 0x4f953c (retail 889 B vs ours 801 B): not reached.

Lab proposals: none

```records
blocker
  file: simGuiFancyList.cpp
  rounds: 1
  what: scrollSelectionVisible now exact (fixedSize.y cached by assignment in the condition); still different onMouseDown (pt.y in edi), findColumnHit (this/col register swap), onRenderColumnHeader (lea order), resizeChildren (76.2% with ref local), onRender, renderColumn not reached
```
