# encyentry run, 2026-11-27 (SimGui::GuiEncyEntry)

Bounds: file head = constructor 0x500664 (only user of vtable 0x6db1f4); code to 0x501100; nine 8-byte Responder thunks 0x5010b8-0x5010f8 and the 252 B inline block
0x501100-0x5011fc (as GuiScanXList / GuiScanxEntry) belong to the vtable-emitting head (C30), 0x5011fc is GuiScanxEntry's constructor. 0x500570 (244 B, Timer
getElapsed/reset) is the previous file's inline tail: not this file. No literals. Sibling: GuiScanxEntry (same code, with an icon bitmap; this class has no icon,
so its layout is 4 B shorter). New function start: 0x500744 (20 B, setEntry(id, text): stores +0x1c0/+0x1c4, calls layoutText; the brief flagged "MORE STARTS? 500744").

Files: recon/include/guiEncyEntry_p.h, recon/program/code/simGuiEncyEntry.cpp (whole file, 18 functions incl. ctor), simGuiEncyEntry_p1.cpp (0x500744-0x500bdc, 10 fns),
simGuiEncyEntry_p2.cpp (0x500eb4-0x5010b8, 6 fns, read 0x501068 = the twin's code).

| addr | name (GUESS 0.3) | verdict |
| 0x500664 ctor | EXACT (242 B; kept out, C30) |
| 0x500744 setEntry, 0x500758 layoutText (measureHeight inline), 0x500820 editResized, 0x500834 setFont, 0x500874 resize, 0x500888 onMessage (switch form), 0x5008b0 onRender, 0x5008f0 drawBox, 0x500a08 drawTitle (early return), 0x500ab4 drawLines | EXACT, part 1 |
| 0x500bdc drawFrame | DIFF at the stop rule: 729 B vs 725, -S 89.3%. Frame size 0x70 right (p2..p4 assigned by fields: a Point2I ctor makes temps); retail needs no ebp, reloads frame per coordinate of left/right, builds a,b,c in place and d through a temp (0x38). Tried: permuter (3 rounds), left/right by fields, a-c by fields, d = Point2I(..), early-return form, inline fw()/fh(), reversed declarations: none reached it. |
| 0x500eb4 onAdd, 0x500f04 onAction, 0x500f24 inspectRead, 0x500f94 inspectWrite, 0x50100c write, 0x501068 read | EXACT, part 2 |
| 0x5010b8-0x5010f8 nine thunks, 0x501100 inline block | not written (head, C30) |

Compiler notes: Borland fastcall pushes stack args left to right, so the first push is the 4th wrapText argument (lineStart@0x1dc); an inline in-class helper
(measureHeight) with `if (!(n && font)) return 0;` reproduces the join of the two zero paths; `Point2I p(x, y)` locals make a temp pair each, field assignment does not.
Class layout: 532 B, see guiEncyEntry_p.h (fontTag 0x1bc, entryId 0x1c0, text 0x1c4, pressed 0x1c8, font 0x1cc, frame 0x1d0, lineSpacing 0x1d8, vectors 0x1dc/0x1ec,
inset 0x1fc, frameInset 0x204, textDelta 0x20c). Possible finding for the scanx sibling: its drawFrame (0x501814) has the same retail frame (0x70) and probably the same fix (fields for p2..p4).

Swaps lines (work/encyentry/swaps.txt; the twin line `recon/twins/int/code/PaletteCtrl_501068.cpp 501068` must be DROPPED, part 2 holds read):
```
recon/program/code/simGuiEncyEntry_p1.cpp 500744
recon/program/code/simGuiEncyEntry_p2.cpp 500eb4
```
Gate: tools/check_state --full: ALL CHECKS PASSED (849 swaps). Lab proposals: none.

```records
class_run:
  file: simGuiEncyEntry.cpp
  retail_range: 0x500664-0x501100
  runs: encyentry 2026-11-27
  written: 18
  exact_swapped: 16
  exact_waiting: 1
  functional: 0
  diff: 1
  left: drawFrame 0x500bdc (DIFF, stop rule), ctor 0x500664 (exact, C30), nine thunks and inline block
  report: recon/notes/reports/encyentry_2026-11-27.md
start:
  addr: 0x500744
  evidence: 20 B function after the ctor, fastcall stores id/text then calls layoutText 0x500758; setEntry (guess 0.3)
```
