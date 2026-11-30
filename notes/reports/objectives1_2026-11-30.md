# Class run objectives1: SimGui::HudDlgObjectives (2026-11-30)

Reconstruction, not recovered source. Names are guesses (0.2-0.3) unless a field name is a registered script name.

## Bounds and evidence
File retail 0x529684-0x52ab74 (brief bounds kept). Start: the constructor 0x529684 follows the Pref file's eleven Responder thunks. End: this
class's ten 8-byte Responder thunks 0x52ab24-0x52ab6c (Responder vtable 0x6dfd9c at +0x6c). Between slot 65 (0x529eb8..0x52a958) and the Vector
instances: the empty HudObjSet constructor 0x52a958 (`ret`, passed to `__vector_new` 0x6b01ec by the dialog constructor; ctor pushes 0x24, 2, 0x52a958).
Vector instances 0x52a95c/0x52a98c/0x52a9a8 = Vector<SimpleText*> dtor/ctor/resize, 0x52aa40/0x52aa70/0x52aa8c = Vector<GuiTextWrap*> (the second
is the TextWrap subclass whose ctor is 0x4ff88c). Both are emitted by our compile as communals in that order; they match retail by construction
(same template), the delinker/relink handles them (check_state --full passed with the part swapped).
Sources run (sources.py): Tribes none, forks none, June 1999 build none. Used: recon/include (HudTitleWin, ScrollCtrl, TextWrap, SimpleText, Vector),
missionBrief_p.h (primaryObjectives 0x74c11c, secondaryObjectives 0x74c12c, MissionBriefObjective shortTxt/status), HudDlgPref/Chat files as the sibling.

## Layout (764 B = 0x2fc, evidence: constructor 0x529684, onAdd 0x5297b4, fillList 0x52993c, slot 65 0x529eb8)
0x280 HudObjSet objSets[2] (0x24 each): +0 margin (1/2), +4 frameTag (0x2981d/0x2981c, ScrollCtrl::pbaTag), +8 fontTag[3] (onAdd: 0x24a4c,0x24a52,0x24a4a /
0x24a4d,0x24a53,0x24a4b; slot 65 uses +8,+0xc,+0x10 for the status labels), +0x14 width (100/0x96), +0x18 height (0x8c/300), +0x1c pos Point2I (onAdd).
0x2c8 Vector<SimpleText*> labels (growth 5); 0x2d8 Vector<GuiTextWrap*> rows (growth 5); 0x2e8 GuiScrollCtrl *scroll; 0x2ec ActiveCtrl *content;
0x2f0 primaryOpen, 0x2f4 secondaryOpen (count of objectives whose status string differs from getString(0x1fe30), i.e. not "open"? GUESS 0.2),
0x2f8 rowCount. Header: recon/include/simGuiHudDlgObjectives.h (private; GuiScrollCtrl and GuiTextWrap stand-ins as in guiChatRecieve_p.h and
guiMisBriefController_p.h).

## Functions
| addr | name (guess) | conf | verdict | note |
|---|---|---|---|---|
| 0x529684 | HudDlgObjectives::HudDlgObjectives | verified-by-RTTI | EXACT (funcdiff identical, 302 B) | waits: C30 (vtable+thunks); needs slot 65 |
| 0x5297b4 | onAdd (slot 13) | verified | EXACT | pos.set(margin, titleHeight+margin); scroll ctrl: willFirstRespond=false, pbaTag 0x2981c, forceVScrollBar 0, forceHScrollBar 1 |
| 0x52993c | fillList | 0.3 | EXACT | locals: `head` + `int i` at function scope, `label`/`row` in each loop body; first loop is a `while` with i++ at the end |
| 0x529ccc | rebuild | 0.3 | EXACT | removeObject+deleteObject of every label/row, setSize(0), fillList |
| 0x529d7c | onRemove (slot 14) | verified | EXACT | rows.setSize(0); labels.setSize(0); HudBaseCtrl::onRemove |
| 0x529dc4 | onPreRender (slot 43) | verified | EXACT | else-branch holds the loops; `labels[n++]->getText()` direct (a local gives different spills); `n++` between the loops |
| 0x529eb8 | hudSlot65(int mode) | - | NOT WRITTEN (declared stub) | see below |
| 0x52a958 | HudObjSet ctor | 0.9 | emitted by our compile, same position | |
| 0x52a95c-0x52aa8c | Vector<SimpleText*>/Vector<GuiTextWrap*> dtor, ctor, resize | - | emitted communals | |
| 0x52ab24-0x52ab6c | ten Responder thunks | - | emitted with the constructor | |

Counts: written 6 + stub, exact 6 (ctor, onAdd, fillList, rebuild, onRemove, onPreRender), functional 0, DIFF 0, not written 1 (0x529eb8).

## For the next agent: 0x529eb8 slot 65 (2724 B), argument `mode` (0/1, the size set)
It is the layout function (hudSlot65(int mode), called by onAdd->fillList end: `hudSlot65(hudMode)`; HudTitleWin::hudSlot65 0x50ae00 is the base, it is
NOT called first here, it starts with the write sets[mode].size.y = objSets[mode].height at 0x1e8+mode*0x1c+4).
Reads: objSets[mode] (margin, frameTag, pos, fontTag[]), scroll (0x2e8: position = objSets.pos, extent.x = sets[mode].size.x - 2*margin, extent.y = 0x3c,
pbaTag = frameTag, then ScrollCtrl::loadBitmapArray 0x5c8d7c, a virtual slot 0xb0/4=44 (onWake?)), content (0x2ec: extent.x = scroll's content extent
- 1, extent.y = 100), sets[mode].font (0x1fc+mode*0x1c; Resource<GFXFont> at +0x14 of the resource, call slot 0x1c with getString(0x1fe32) = a text width),
labels (0x2d4 array) and rows (0x2e4 array), primaryObjectives/secondaryObjectives (0x74c11c/0x74c12c arrays at 0x74c128/0x74c138, status at +0x18).
Calls: SimTagDictionary::getString (0x591378) with 0x1fe30 (open), 0x1fe32, 0x1fe33 (compared with each objective's status: picks fontTag[2] / [1] / [0] by
setFontHL slot 0xf8/4=62... via `(*+0xf8)`), TextWrap::setFont 0x5cc544 (rows), ScrollCtrl::loadBitmapArray, SimpleText virtual slots 0x9c (setVisible),
0x104 (setText). Resets primaryOpen (0x2f0) and recounts it; the same block repeats for the secondary list with secondaryOpen (0x2f4). Positions:
label at x = margin*3, rows at x = margin*6 + textWidth; y accumulates the row heights. Ghidra: `gfn.py data/ghidra_export_retail 0x529eb8`.
Our header already declares `virtual void hudSlot65(int)`; the vtable slot (index 65) is that function.

## Swaps line (gate passed: tools/check_state --full with SS_WORK=work/objectives1 printed ALL CHECKS PASSED, 1043 files)
`recon/program/code/simGuiHudDlgObjectives_p1.cpp 5297b4` (onAdd, fillList, rebuild, onRemove, onPreRender; no data of its own). The Vector communals of the whole
file are emitted by p1 too and the relink accepted it. Includes simGuiHud2.h: the object also carries Vector<Hud::MeterType> communals (as the Pref/Chat parts).
name_conflicts: 0 UNRESOLVED-AFTER-SWAP; the 11 TWO-NAMES lines are old ones of other files, none ours.

## Blocker
Constructor 0x529684 (exact) cannot be swapped before slot 65 is written (vtable 0x6dfc88 and the ten thunks come with it, C30).

## Files written
recon/include/simGuiHudDlgObjectives.h, recon/program/code/simGuiHudDlgObjectives.cpp (all functions, for the whole-file swap later),
recon/program/code/simGuiHudDlgObjectives_p1.cpp (the swapped part), work/objectives1/swaps.txt.
Names to record (lead): HudObjSet, labels, rows, primaryOpen, secondaryOpen, rowCount, fillList, rebuild, GuiTextWrap pad: all guesses 0.2-0.3.
Retail field names used: MissionBriefObjective::shortTxt/status (registered script names).

## Lab proposals
none

```records
class_run:
  file: recon/program/code/simGuiHudDlgObjectives.cpp
  retail_range: 0x529684-0x52ab74
  runs: 1
  written: 6
  exact_swapped: 5
  exact_waiting: 1
  functional: 0
  diff: 0
  left: 1 (slot 65 0x529eb8, 2724 B)
  report: recon/notes/reports/objectives1_2026-11-30.md
log:
  session: objectives1 2026-11-30
  text: HudDlgObjectives ctor/onAdd/fillList/rebuild/onRemove/onPreRender exact; p1 (5 functions) swapped; ctor waits for slot 65 0x529eb8
```
