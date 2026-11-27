# encylist run, 2026-11-27d (SimGui::GuiEncyList)

Bounds: file 0x507f20 (constructor, only user of vtable 0x6dc130; guiScanXList.cpp ends before it) to 0x508aa0 (nine 8-byte Responder
thunks 0x508a58-0x508aa0 end it; 0x508aa0 is another file). No literals. Evidence: xref of 0x6dc130 = 0x507f2a only.
Sibling GuiScanXList (guiScanXList.cpp) is the same control for another list (global Vector at 0x74c0fc = datRegistry_p.h `encyclopedia`).

Files: recon/include/guiEncyList_p.h, recon/program/code/simGuiEncyList.cpp (whole file, 14 functions), simGuiEncyList_p1.cpp (0x507f60-0x508104), simGuiEncyList_p2.cpp (0x5083ec-0x508a58), variants in recon/program/tools_encylist/.

| addr | name (guess 0.3) | verdict |
| 0x507f20 | GuiEncyList ctor | EXACT (outside run limit, kept in the whole file only; C30) |
| 0x507f60 onAdd, 0x507f84 loadResources, 0x507fe4 selectedText, 0x50800c onWake | EXACT, part 1 |
| 0x508104 onRender 650->retail 743 B | DIFF at stop rule (see below) |
| 0x5083ec drawRowBox, 0x5084b8 drawSelection, 0x5086d0 onMouseDown, 0x508780 onMouseUp, 0x5087b4 onKeyDown, 0x508844 scrollToSelection, 0x5088d8 read, 0x508988 write | EXACT, part 2 |
| 0x508a58-0x508a98 nine Responder thunks | not written (compiler-emitted with the vtable, ctor not swappable alone) |

Compiler notes: drawRowBox/drawSelection take a by-value RectI (stack args ascending, no ecx parameter: an unused int made a spill);
point pairs reused with `Point2I::set`; `g.set(x, y2 - 1)` with the expression repeated (inline) matched, a shared local did not.
onRender: loop over entries with a pointer `ep = encyclopedia.address()` (declare rowTop, rowBottom, index, then ep; `while (rowBottom <= 0)`).
onRender DIFF: retail spills ecx (updateRect, [ebp-8]) and edx; locals pt/line/box/sel sit at -0x1c/-0x120/-0x130/-0x140 and the RectI
temps are built through register shuffles mine does not reproduce (frame 0x140 vs mine 0x13c-0x14c, size 710-750 vs 743). Tried: named
RectI with ctor, fields set directly, declaration order variants, a use of updateRect (ptr, copy), permuter (best -S 85.8%, not exact).
Stop rule reached.

Workaround: guiEncyList_p.h holds a stand-in `EncyclopediaEntry` (same layout as datRegistry_p.h) because datRegistry_p.h cannot be
included beside SaveGame.h (redeclares Pilot, Campaign, DatEntry, DatRegistry). Request: split EncyclopediaEntry out of datRegistry_p.h
(like dynDataObject_p.h). Also: datRegistry_p.h names +0x18 lineLengths and +0x1c lineStarts; retail 0x508104 uses +0x18 as line starts and
+0x1c as lengths (strncpy(line, text+[+0x18][i], [+0x1c][i])): the names look swapped.

Gate: tools/check_state --full with the two lines: ALL CHECKS PASSED (830 swaps). name_conflicts: 0 UNRESOLVED-AFTER-SWAP (10 TWO-NAMES, none mine).
New function starts: none. Lab proposals: none.

```records
class_run:
  file: simGuiEncyList.cpp
  retail_range: 0x507f20-0x508aa0
  runs: encylist 2026-11-27d
  written: 14
  exact_swapped: 12
  exact_waiting: 1
  functional: 0
  diff: 1
  left: onRender 0x508104 (DIFF), ctor 0x507f20 (exact, run limit), nine thunks
  report: recon/notes/reports/encylist_2026-11-27d.md
```
