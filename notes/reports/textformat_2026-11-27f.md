# textformat class run, 2026-11-27f (SimGui::GuiTextWrap + SimGui::GuiTextFormat, retail 0x4ff900-0x50050c)

## Bounds and evidence
The Tribes file fearGuiTextFormat.cpp (FGTextFormat: onAdd, setScriptValue, write/read of a version int) has NO retail counterpart (no strings, other functions).
The retail range is three 1999 files:
- File A, GuiTextWrap: constructor 0x4ff88c (outside this run's limits; only user of vtables 0x6db0a4/0x6db1a4; 0x4ff88b ends the swapped guiScoreList.cpp), onAdd 0x4ff900, onRender 0x4ff944, inspect/write/read, onMouseDown/Up, nine Responder thunks 0x4ffef4-0x4fff34 (head with the vtable: not in a part, C30). Sibling of GuiEncyEntry / GuiScanxEntry (same frame bitmap tag 0x2713a, same drawFrame shape).
- File B, GuiTextFormat 0x4fff3c-0x50037f (onRender, inspectRead, inspectWrite, write, read). Its constructor is inline in the IRC file 0x4c28e0; recon fearGuiIRCActiveFormat.cpp already lists these five as "another file".
- 0x500380 onward is GuiHiddenButton / GuiPriorityDlgCtrl (file C), not touched.
Layout: TextWrap is 0x210 (528 B); +0x20c is TextWrap::textVPosDelta (persisted by GuiTextWrap after nine unused dwords), +0x210 frame Resource<GFXBitmap>, +0x214 bool ignoreMouse (GUESS 0.3), +0x218 untouched. Header: recon/include/fearGuiTextFormat_p.h (new, private).

## Functions
| addr | size | name (guess) | verdict | note |
|---|---|---|---|---|
| 0x4ff900 | 68 | GuiTextWrap::onAdd (slot 13) | EXACT (p1) | |
| 0x4ff944 | 688 | GuiTextWrap::onRender (slot 30) | DIFF (-S 90.6%, 694 vs 686 B) | in fearGuiTextFormat.cpp. Left/right edge rects: retail assigns fields in order y0,x0,x1,y1 (left) and x0,y0,x1,y1 (right) and reloads frame->height for each; RectI ctor, field-by-field, Point2I temp for d (6 variants, two rounds) did not reach it; field-by-field makes 615 B |
| 0x4ffbf4 | 60 | inspectRead | EXACT (p3) | |
| 0x4ffc30 | 64 | inspectWrite | EXACT (p3) | |
| 0x4ffc70 | 236 | write | EXACT (p3) | nine `Int32(z)` copies of one zero (variant zcopy) |
| 0x4ffd5c | 196 | read | EXACT (p3) | |
| 0x4ffe20 | 80 | onMouseDown | EXACT (p3) | needs `(void) &event;` to keep event in esi: register allocation only, flagged in the code |
| 0x4ffe70 | 132 | onMouseUp | EXACT (p3) | |
| 0x4fff3c | 224 | GuiTextFormat::onRender | EXACT (p2) | RectI(x,y,x2,y2) built twice |
| 0x50001c | 104 | GuiTextFormat::inspectRead | EXACT (p2) | |
| 0x500084 | 96 | inspectWrite | EXACT (p2) | |
| 0x5000e4 | 344 | GuiTextFormat::write | DIFF (retail 341 B vs 331) | in fearGuiTextFormat.cpp. Retail: z=0 in a local, first zero written as constant, second as copy of z, then constants with a register zero; 9 variants (z copies, Int32(0), y local, const, block-scoped) none match; stop rule |
| 0x50023c | 324 | read | EXACT (p4) | first two dwords read into locals then stored; local declaration order unused, t0/t1, count (a first spelling gave esi/ebp register difference found by the relink) |

Thunks 0x4ffef4-0x4fff34 and the constructor 0x4ff88c: not written (C30 / outside the limits).
Compiler note: Borland keeps a parameter in a callee register only when its address is taken or used twice across calls; `StreamIO::write(Int32(z))` keeps the zero in esi when one named zero feeds several writes.

## Files
recon/include/fearGuiTextFormat_p.h, recon/program/code/fearGuiTextFormat.cpp (the two DIFF functions), _p1 (0x4ff900), _p2 (0x4fff3c-0x5000e4), _p3 (0x4ffbf4-0x4ffef4), _p4 (0x50023c); variants under recon/program/tools_textformat/.
The part ".sae" 8 B literal prints "nothing references it" (quirk O3).
No change outside my files was made. Header class GuiTextFormat here duplicates the one in guiIRCView.h / fearGuiIRCActiveFormat.cpp (different TUs; no include clash).

## Lab proposals
none

```records
class_run
  file: fearGuiTextFormat.cpp
  retail_range: 0x4ff900-0x500380
  runs: 1
  written: 11
  exact_swapped: 10
  exact_waiting: 0
  functional: 0
  diff: 2
  left: GuiTextWrap ctor 0x4ff88c and thunks 0x4ffef4-0x4fff34 (vtable head, outside limits), onRender 0x4ff944, GuiTextFormat write 0x5000e4
  report: recon/notes/reports/textformat_2026-11-27f.md
```
