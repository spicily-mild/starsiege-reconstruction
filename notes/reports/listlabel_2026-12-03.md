# SimGui::GuiListLabel class run (2026-12-03)

Bounds: 0x4e1480-0x4e15d3 (5 functions, no data of its own; the 8 B ".sae" literal is unreferenced, O3). RTTI 736 B = SimpleText size: no new fields.
Files: recon/program/code/simGuiListLabel.cpp, recon/include/simGuiListLabel.h (new private header). No Tribes relative; shapes from guiButton_p.h / guiYNButton_p.h.

| addr | name (guess) | conf | verdict |
|---|---|---|---|
| 0x4e1480 | onMouseEnter (slot 66) | 0.5 | EXACT |
| 0x4e14b8 | onAdd (slot 13; fontNameTag 0x24e03, HL 0x24e02, textVPosDelta -3) | 0.6 | EXACT |
| 0x4e14ec | onRender (slot 30; framed row, text centred) | 0.4 | EXACT (fix: one getHeight call, tp.x/tp.y as separate statements) |
| 0x4e15cc | wantsTabListMembership (slot 46) | 0.4 | EXACT |
| 0x4e15d0 | becomeFirstResponder (slot 61) | 0.4 | EXACT |

Gate: tools/check_state --full: ALL CHECKS PASSED (SS_SWAPS=work/listlabel/swaps.txt). Written 5 / exact 5 / functional 0 / DIFF 0.
The field at +0x1ac read in onRender is ActiveCtrl::stateDepressed (guess: selects hFontHL).

## Lab proposals
none

```records
class_run
  file: recon/program/code/simGuiListLabel.cpp
  retail_range: 0x4e1480-0x4e15d3
  runs: 1
  written: 5
  exact_swapped: 5
  exact_waiting: 0
  functional: 0
  diff: 0
  left: 0
  report: recon/notes/reports/listlabel_2026-12-03.md
```
