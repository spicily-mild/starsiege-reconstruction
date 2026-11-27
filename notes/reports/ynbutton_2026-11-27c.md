# Class run ynbutton (SimGui::GuiYNButton), 2026-11-27, parallel S1 wave (Opus pilot)

All names except the RTTI class name and the vtable overrides are GUESSES (reconstruction, not recovered source).

## Bounds (decided)
File 0x4db344-0x4dc020, data 0x6d675c-0x6d68cc.
- Start: constructor 0x4db344, the only user of vtable 0x6d6774. Before it, 0x4db158-0x4db343 (492 B, ends `add esp,0x418; ret`) is a
  function of another file: the 28 B + 52 B + body group repeats at 0x4da688, 0x4da8fc, 0x4dadbc, 0x4db108 (several small files, none ours).
- End: the ten 8-byte Responder thunks 0x4dbfd0-0x4dc018 (add eax,-0x6c / jmp; GUI file-end marker), then swapped simGuiCombo_p1.cpp 0x4dc020.
- Data: ".sae" 0x6d675c (simAction.h default-argument literal; starts after the previous file's Responder vtable ending 0x6d675b),
  "*" 0x6d6761 and "*" 0x6d6763 (inspect filters), RTTI block 0x6d6768, vtable 0x6d6774 (67 slots), Responder header and vtable
  0x6d6880/0x6d6888-0x6d68cb; the next file's ".sae.dtb.dtf" starts at 0x6d68cc.

## Layout (retail evidence: ctor 0x4db344, inspect 0x4dbcd4/0x4dbd40, persist 0x4dbf24/0x4dbf80, renders)
SimpleText (Tribes header as is) 0x2e0; +0x2e0 yesMessage, +0x2e4 noMessage (inspect tags 0x61a91/0x61a92, Type_Tag with filter "*"),
+0x2e8 unknown (not touched here), +0x2ec Resource<GFXBitmapArray> pba (7 bitmaps, tag 0x29819), +0x2f0 bool yes; size 0x2f4 (RTTI 756 B).
Header recon/include/guiYNButton_p.h (new, private).

## Functions
| addr | name (guess conf.) | verdict | first difference |
|---|---|---|---|
| 0x4db344 | GuiYNButton::GuiYNButton (ctor) | EXACT | (not in a part: C30, class not whole) |
| 0x4db394 | onAction (slot 52) | EXACT, p1 | |
| 0x4db3c4 | onMouseEnter (slot 66) | EXACT, p1 | |
| 0x4db3fc | onMouseDown (slot 54) | EXACT, p1 | |
| 0x4db464 | onKeyDown (slot 59) | EXACT, p1 | |
| 0x4db4a8 | onRender (slot 30) | EXACT, p1 | |
| 0x4db52c | renderYes (0.3) | DIFF (stop rule; permuter none) | frame 0x6c vs 0x70: retail spills the text pointer to a slot ebp-0x60 just before drawText_p (`mov [ebp-0x60],edi; mov edx,[ebp-0x60]; push edx`); all other slots map 1:1 (-S 95.9%, raw 86.3%) |
| 0x4db8ec | renderNo (0.3) | DIFF (stop rule; permuter run) | frame 0x6c vs 0x7c: retail keeps w, x, y, the font and a copy of the text in stack slots (-0x54..-0x6c), and builds the line points with Point2I(x,y)-style loads (y first); 16 bytes of slots more than any spelling tried |
| 0x4dbcd4 | inspectRead (slot 11) | EXACT, p2 | |
| 0x4dbd40 | inspectWrite (slot 12) | EXACT, p2 | |
| 0x4dbdf0 | onAdd (slot 13) | EXACT, p2 | |
| 0x4dbe30 | loadBitmaps (0.3) | EXACT, p2 | needed the name temp before rm->load |
| 0x4dbf24 | write (slot 1) | EXACT, p2 | |
| 0x4dbf80 | read (slot 0) | EXACT, p2 | twin PaletteCtrl_4dbf80 code (same) |
| 0x4dbfd0-0x4dc018 | ten Responder thunks | compiler-generated with the vtable (ctor TU) | |

Tried for the renders (saved in recon/program/tools_ynbutton/): if/else vs ternary bitmap choice (retail = nested if/else, then-first,
bm declared before `first`), RectI 4-int ctor (retail evaluates lowerR.y into a temp: the ctor), dec/inc and +=/-= forms of the
rect edits (retail: dec/inc, add/sub), ternary colours, `Point2I at(offset.x, offset.y)`, str spellings (char*, void* cast, copy
var, Point2I temporary in the call, tp copy), named w/x/y/font in renderNo. Best states are in simGuiYNButton.cpp.

Permuter: renderYes no candidate better (-S 95.9%, raw 86.3%); renderNo best "inline_var" -S 95.6% raw 79.9% (from 94.7/79.1), not exact, body in recon/notes/permuter/_SimGui_GuiYNButton_renderNo__0x4db8ec/best.cpp.txt (not applied).

Compiler notes: `x -= 4` gives `sub [m],4`, `x = x - 4` gives `add [m],-4`; `x--` gives `dec [m]`. An if/else over member bools was
not reordered once `GFXBitmap *bm;` was declared before `bool first` (earlier the same if/else came out else-first; cause not isolated).

## Gate
tools/check_state --full with SS_WORK=work/ynbutton: ALL CHECKS PASSED (817 files: + p1, p2, - twin PaletteCtrl_4dbf80).

## Swaps lines
recon/program/code/simGuiYNButton_p1.cpp 4db394
recon/program/code/simGuiYNButton_p2.cpp 4dbcd4 6d675c
Drop: recon/twins/int/code/PaletteCtrl_4dbf80.cpp 4dbf80 (inside p2).

## Files written
recon/include/guiYNButton_p.h, recon/program/code/simGuiYNButton.cpp, _p1.cpp, _p2.cpp, recon/program/tools_ynbutton/ (variants, myvar.py
= try_variants without the check_state lock test, permuter logs).

## Lab proposals
none

```records
start:
  addr: 0x4db344
  evidence: GuiYNButton constructor, only user of vtable 0x6d6774; previous function 0x4db158-0x4db343 (ends add esp,0x418; ret) belongs to another file
blocker:
  file: simGuiYNButton.cpp (whole file 0x4db344-0x4dc020)
  exact_bytes_waiting: 160
  blocker_addr: 0x4db52c
  blocker: SimGui::GuiYNButton::renderYes (958 B; also renderNo 0x4db8ec, 997 B)
  what_differs: stack frame: retail spills the text pointer to a slot before drawText_p (renderYes frame 0x70 vs 0x6c) and keeps w/x/y/font/text in slots (renderNo frame 0x7c vs 0x6c); other slots map 1:1
  rounds_spent: 3 + permuter
  source: ynbutton 2026-11-27c
class_run:
  file: SimGui::GuiYNButton (simGuiYNButton.cpp, _p1, _p2; names guesses 0.3)
  retail_range: 0x4db344-0x4dc020
  runs: ynbutton 2026-11-27c
  written: 14
  exact_swapped: 11 in 2 parts (simGuiYNButton_p1 0x4db394, _p2 0x4dbcd4; 1,172 B)
  exact_waiting: 1 (ctor 0x4db344, C30; plus the 10 compiler thunks 0x4dbfd0-0x4dc018)
  functional: 0
  diff: 2
  left: renderYes 0x4db52c, renderNo 0x4db8ec (stop rule, frame slots)
  report: recon/notes/reports/ynbutton_2026-11-27c.md
log:
  session: 78th wave
  text: ynbutton (Opus) GuiYNButton class run: 12 of 14 exact, p1 0x4db394 (5 fn) and p2 0x4dbcd4 (6 fn, drops twin PaletteCtrl_4dbf80) pass the gate; both renders at the stop rule (stack slots)
```
