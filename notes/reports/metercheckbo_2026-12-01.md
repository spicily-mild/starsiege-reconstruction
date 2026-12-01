# metercheckbo 2026-12-01: SimGui::HudMeterCheckBox (0x50ba2c-0x50bdd0) and SimGui::HudPalModCtrl (0x50bdd0-0x50c118)

## Bounds and evidence
The brief's range is TWO 1999 files, not one:
- File A HudMeterCheckBox (RTTI 644 B, vtable 0x6dd02c, Responder vtable 0x6dd140): ctor 0x50ba2c (first and only user of the vtable; xref.py), setMeterType 0x50ba94,
  onAction 0x50bab4 (slot 52 = ActiveCtrl::onAction), onRender 0x50bb84 (slot 30), inline becomeFirstResponder 0x50bd74 (slot 61), hudSlot63 0x50bd78, ten Responder thunks 0x50bd80-0x50bdc8.
  The ctor 0x50ba2c lies OUTSIDE my limits (0x50ba94-0x50c118): the split map gives it to a "HudCloseBox" run (0x50b9d0-0x50bab4); that label is wrong, the vtable at 0x50ba36 is 0x6dd02c = HudMeterCheckBox. The draft hudMeterCheckBox.cpp holds the ctor (exact, 102 B) only so the class compiles; no part contains it.
- File B HudPalModCtrl (RTTI 636 B, vtable 0x6dd358, Responder vtable 0x6dd46c): ctor 0x50bdd0 ... thunks to 0x50c118 (nine thunks 0x50c0c8-0x50c110). Data 0x6dd184-0x6dd344 (two palette tables: 8 base entries, 8 modes x 6 entries of {index, r, g, b, 0}), ".sae" literal, then the vtables. File A's vtables (0x6dd02c-0x6dd184) precede file B's first data, so the two are separate files.
- Name settled from retail: 0x50bdd0 is HudPalModCtrl (RTTI 0x4ca334, 636 B, vtable 0x6dd358). simGuiHud.h's `HudPopList` (guess 0.2) is the wrong name; mapViewDelegate_p.h / playDelegate_p1.cpp name it right (stand-ins with base SimObject, lay out only 0x278). 0x50ba2c is HudMeterCheckBox (RTTI 644 B = HudPopItem's 0x284 in simGuiHud.h): `HudPopItem` is the wrong name there (guess 0.2); HudPopTitle (0x50b8a0) is not mine.

## Functions (verdict: port_file.py / funcdiff)
| addr | guessed name | size | verdict |
|---|---|---|---|
| 0x50ba2c | HudMeterCheckBox::HudMeterCheckBox (outside limits, draft only) | 102 | EXACT 100.0% (port_file.py) |
| 0x50ba94 | setMeterType (guess 0.3; swapped caller calls it HudPopItem::setItemTag) | 29 | EXACT, NOT swappable: name conflict |
| 0x50bab4 | onAction (slot 52, guess 0.4) | 205 | DIFF: same size, 93.8% (funcdiff -S); retail keeps the cast argument and result in ebx/edi (obj, hud, ctrl, m are register variables), mine keeps them in eax/ebx. Tried: locals, declare-first, inline wrapper, template cast helper (castTo, kept in file). |
| 0x50bb84 | onRender (slot 30) | 494 | DIFF: 515 B; the switch result `name` is a register variable in mine, in eax in retail (jumps `mov eax,tag; call 0x591378; jmp`). Same cast-register difference as onAction. Tried int/register/declaration place. Found: getString(int) overload (not manager), Point2I p(x,0); p += offset. |
| 0x50bd74/78 + thunks 0x50bd80-0xc8 | becomeFirstResponder, hudSlot63, Responder thunks | | not written separately: emitted with the ctor (C30); in the class as inline virtuals |
| 0x50bdd0 | HudPalModCtrl::HudPalModCtrl | 92 | EXACT (in hudPalModCtrl.cpp, not in a part: C30) |
| 0x50be2c | onAdd (slot 13) | 79 | EXACT, swapped as hudPalModCtrl_p1 |
| 0x50be7c | setPalMode (name from mapViewDelegate_p.h) | 288 | DIFF 84.7% (port_file.py); register choice only (i in eax, n in esi in retail; mine esi/edx); permuter (1 round) best -S 75.2%; 4 hand rounds |
| 0x50bf9c | sub_50bf9c (guess 0.2; grey ramp 14*k into entries 0xec-0xfb; no caller) | 164 | EXACT, swapped as hudPalModCtrl_p2 |
| 0x50c040 | onAction (slot 52: setPalMode(palMode+1)) | 13 | EXACT, p2 |
| 0x50c050 | onRender (slot 30: text in the font of stateOver) | 104 | EXACT, p2 |

Whole file B (0x50bdd0-0x50c118) is exact except setPalMode; if setPalMode matches, hudPalModCtrl.cpp swaps whole (ctor, tables, vtables, thunks) with a swaps line `recon/program/code/hudPalModCtrl.cpp 50bdd0 6dd184`.

## Compiler notes (for BORLAND_QUIRKS, via the lead)
- `Resource<T> *r = cond ? &a : &b; T *p = *r;` compiles to the retail shape (resource pointer chosen first, null test after); `cond ? (T*)a : b` does not (hudPalModCtrl onRender exact only in the pointer form). The second font of HudSimpleText::sets[] (member `bitmap`, tags 0x24a46/0x24a47) is used as a font by these two onRender functions: simGuiHud.h names it bitmap (cast needed).
- `titleTag = table[meterType]` reading the member back (not the parameter) matches 0x50ba94.
- ActiveCtrl::stateOver is byte 0x1ad.

## Requests
- simGuiHud.h: rename HudPopItem -> HudMeterCheckBox (setItemTag 0x50ba94 -> any name, callers: simGuiHud2_p1.cpp, `@SimGui@HudPopItem@setItemTag$qqrl`), HudPopList -> HudPalModCtrl; then hudMeterCheckBox_p1.cpp (setMeterType, 50ba94) can be swapped. Until then name_conflicts prints UNRESOLVED-AFTER-SWAP.
- mapViewDelegate_p.h / playDelegate_p1.cpp stand-in HudPalModCtrl (base SimObject) can include hudMeterCheckBox_p.h-like real class later; names setPalMode(int) match.
- Split map: 0x50b9d0-0x50bab4 is labelled HudCloseBox but holds HudCloseBox thunks (0x50b9d0-0x50ba24) plus HudMeterCheckBox ctor 0x50ba2c and setMeterType; the HudCloseBox run's agent must not write 0x50ba2c under another name.

## Files written
recon/include/hudMeterCheckBox_p.h (new), recon/program/code/hudMeterCheckBox.cpp, hudMeterCheckBox_p1.cpp, hudPalModCtrl.cpp, hudPalModCtrl_p1.cpp, hudPalModCtrl_p2.cpp, recon/program/tools_metercheckbo/ (pal.txt, variants, try_pal.sh), this report. Permuter output: recon/notes/permuter/_SimGui_HudPalModCtrl_setPalMode_qqrl_0x50be7c.

## Lab proposals
none

```records
class_run
  file: hudPalModCtrl.cpp + hudMeterCheckBox.cpp
  retail_range: 0x50ba2c-0x50c118
  runs: 1
  written: 11
  exact_swapped: 3
  exact_waiting: 3
  functional: 0
  diff: 3
  left: onAction 0x50bab4, onRender 0x50bb84, setPalMode 0x50be7c
  report: recon/notes/reports/metercheckbo_2026-12-01.md
```
