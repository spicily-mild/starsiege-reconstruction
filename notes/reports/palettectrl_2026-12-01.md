# palettectrl (SimGui::GuiPaletteCtrl, FearGui::FGPaletteCtrl in Tribes), 2026-12-01

Bounds: 0x4e12e4-0x4e1454 (368 B). 0x4e12e4 = vtable 0x6d4c64 slot 44 onWake, first function after swapped simGuiPreviewWin_p2.
0x4e1454 is the constructor of SimGui::GuiListLabel (SimpleText base, vtable 0x6d7450, own vtable stores): next file, not written.
0x4e1480-0x4e161c belong to GuiListLabel / the previous-GUI-file Responder thunks / fearGuiSmacker: not mine.
Data 0x6d737c-0x6d7434: 22-entry colour table (176 B), ".sae" (simAction.h literal), "GUI::NoPalTrans" (0x6d7431).
Constructor/TaggedClass FGpa are in other files (class has no members; RTTI 436 B = PaletteCtrl).

| addr | name (guess) | conf | verdict | note |
| 4e12e4 | GuiPaletteCtrl::onWake | verified (vtable) | EXACT | hPal = loadByTag(...); setCanvasPalette(root, hPal) |
| 4e1334 | setCanvasPalette(Canvas*, Resource<GFXPalette>&) | 0.4 | DIFF (93.2% funcdiff -S) | only the guard differs; slot 142 = Canvas::surfaceChanged (0x5b6958) |
| 4e13ac | fixBlack (0,0,0 -> 1,1,1 for idx 1..253) | 0.4 | DIFF (89.2% funcdiff -S) | same guard difference |
| 4e1404 | setShellColors (22-entry table, idx 0xe8-0xfd) | 0.4 | EXACT | needs local GFXPalette *gp = pal.operator->() in the loop, int i declared before the pointer |

Open difference (stop rule reached, 2 rounds): retail guard in 1334 and 13ac is `obj != 0 && obj->resource != 0` branching directly
(mov eax,[p]; test; je; mov edx,[eax+0x14]; test; je). Tried: (bool)pal, pal.operator bool(), (GFXPalette*)pal (ternary jmp/xor form),
early return with each, ==false/!=false forms, pal.operator->() (no obj test), obj/resource direct (obj is private), `if (pal)` (ambiguous).
fixBlack compares bytes with `cmp byte,1 / jae` (spelled `< 1`; matches). Retail differs from Tribes: Tribes loadPalette body is commented out.

Compiler note: statics called once with loops are inlined (321 B); non-static definitions keep them separate.

Parts in swaps: FearGuiPaletteCtrl_p1.cpp (onWake, 4e12e4), FearGuiPaletteCtrl_p2.cpp (setShellColors + table, 4e1404 data 6d737c,
mid-dword end 0x6d7431 handled by MIDDW). Main file FearGuiPaletteCtrl.cpp holds all four (not swapped: DIFF functions).
Gate: ALL CHECKS PASSED (1121 lines, own list). Files: recon/include/FearGuiPaletteCtrl_p.h.
setCanvasPalette is called from spMainDelegate*.cpp as extern setCanvasPalette(Canvas*, Resource<GFXPalette>&) (same mangled name).

Lab proposals: none

```records
class_run
  file: recon/program/code/FearGuiPaletteCtrl.cpp
  retail_range: 0x4e12e4-0x4e1454
  runs: 1
  written: 4
  exact_swapped: 2
  exact_waiting: 0
  functional: 0
  diff: 2
  left: 2 guards (1334, 13ac)
  report: recon/notes/reports/palettectrl_2026-12-01.md
```
