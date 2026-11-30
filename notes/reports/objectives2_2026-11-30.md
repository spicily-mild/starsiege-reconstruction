# Class run objectives2: SimGui::HudDlgObjectives slot 65 (2026-11-30)

Reconstruction, not recovered source. Names are guesses (0.2-0.3).

## Result
Slot 65 (retail 0x529eb8, 2721 B) is EXACT (port_file: 7 of 7 functions of the whole file EXACT/CALLS; funcdiff strict identical; the only
trailing `+ ret` is the next function's 0x52a958 HudObjSet ctor byte). Written in recon/program/code/simGuiHudDlgObjectives.cpp, header
unchanged (declaration `virtual void hudSlot65(int)` already there).

## What mattered (compiler notes, for BORLAND_QUIRKS through the lead)
- HudTitleWin::hudSlot65 0x50ae00 is called LAST (tail call at 0x52a943), not first as run 1's report said.
- Inline `Point2I::set` and the `extent = lineSize` copy give the stack temporaries (esp+0x20.. ) of retail; `Point2I lineSize(w, h)` built by its inline
  constructor gives the two temp slots and the two copies at [esp+4]/[esp+8] (a plain `int textW, lineH` gives no temps).
- No `HudObjSet *os` local: with it the pointer took ebp; written as `objSets[mode].x` the compiler hoists `&objSets[mode]` into a spilled slot
  ([esp+0x90]/[esp+0x94]) and the loop counter `i` (function-scope `int i`, shared by both loops) gets ebp.
- Loop body in `continue` form: `if (getString(0x1fe30) == status) { li++; ri++; continue; }` then the body, then `li++; ri++;` at the end;
  the secondary list does `li++;` once after its header line (retail 0x52a551) and not at the top of the loop.
- The primary list calls are `labels[li]->setFont(tag)` (vtable 0xf8 = SimpleText::setFont), not setFontHL (0xfc).
- `if (sets[mode].size.y > objSets[mode].height)` (operand order) gives `cmp eax,ecx; jle`.
- `content->size()` is the 0x4c test (Control is a SimGroup: objectList at 0x4c), `TextWrap::getMinYExtent()` (Tribes) is the inlined row height,
  `sets[mode].font->getStrWidth(getString(0x1fe32))` the status label width (virtual slot 7 of GFXFont), `getHeight() + 2` the line height.

## Function
| addr | name (guess) | conf | verdict |
|---|---|---|---|
| 0x529eb8 | HudDlgObjectives::hudSlot65(int mode) (lays out the scroll pane, header lines, status labels and text rows) | 0.3 | EXACT |

Counts: written 1, exact 1, functional 0, DIFF 0, not written 0. With run 1: all 7 functions of the file exact.

## Parts / swaps
p2 = slot 65 alone (`simGuiHudDlgObjectives_p2.cpp`, swap_preflight PASS, 1 of 1 exact, placement OK).
p0 = ctor alone (file deleted again): preflight PASSES strictly but the object has no vtable and no thunks (Borland emits the vtable where the
first non-inline virtual is defined; the ctor TU defines none), so p0 would leave the vtable 0x6dfc88 and the ten thunks 0x52ab24 to retail: do NOT
propose it. The ctor, vtable and thunks go in only with a WHOLE-FILE line, which replaces the p1 line:
`recon/program/code/simGuiHudDlgObjectives.cpp 529684 6dfc88` (swap_preflight PASS: 7 of 7 exact, placement OK, with p1/p2 lines removed from the list).
Whole-file gate: see "Gate" below.

## Gate
Both options passed `tools/check_state --full` = ALL CHECKS PASSED:
- A (work/objectives2/swaps.txt = tools/swaps.txt + the p2 line): 1044 files.
- B (work/objectives2b/swaps.txt = tools/swaps.txt without the p1 line, plus the whole-file line): 1043 files. Recommended (the ctor, vtable 0x6dfc88 and the
  ten thunks come in; all of 0x529684-0x52ab74 owned by one line).

Swaps lines (recommended, B: delete the existing `simGuiHudDlgObjectives_p1.cpp 5297b4` line, add):
```
recon/program/code/simGuiHudDlgObjectives.cpp 529684 6dfc88
```
(Fallback A, keeps p1: add `recon/program/code/simGuiHudDlgObjectives_p2.cpp 529eb8`.)

## Files written
recon/program/code/simGuiHudDlgObjectives.cpp (slot 65 added), recon/program/code/simGuiHudDlgObjectives_p2.cpp, recon/notes/variants/objectives2/try.sh,
recon/notes/variants/objectives2/s65_v0.cpp.txt (an intermediate variant), work/objectives2/swaps.txt (A), work/objectives2b/swaps.txt (B).
Header and shared files untouched. p1 file unchanged (if B is taken it becomes redundant).

## Lab proposals
none

```records
class_run:
  file: recon/program/code/simGuiHudDlgObjectives.cpp
  retail_range: 0x529684-0x52ab74
  runs: 2
  written: 7
  exact_swapped: 7
  exact_waiting: 0
  functional: 0
  diff: 0
  left: none (whole-file line proposed, replaces p1)
  report: recon/notes/reports/objectives2_2026-11-30.md
quirk:
  text: Inline Point2I ctor/set and struct copies give stack temporaries; `Point2I lineSize(w,h)` reproduces two temp slots plus copies; a function-scope loop counter plus no pointer local lets the counter take ebp while the CSE'd &objSets[mode] is spilled; `continue` form with li++/ri++ gives the duplicated skip tail
  files: recon/program/code/simGuiHudDlgObjectives.cpp
log:
  session: objectives2 2026-11-30
  text: HudDlgObjectives slot 65 0x529eb8 exact (first draft to exact in ~50 requests); whole-file line 0x529684 + vtable 0x6dfc88 passes check_state --full (1043 files)
```
