# wb_combotext 2026-12-03 (GuiComboBox/GuiComboPopUp, 0x4dcb1c-0x4dd3b8; the two NOT WORKED onRenders)
Evidence: retail disassembly (retdis), try_func.py strict, port_file.py. New part recon/program/code/simGuiCombo_x1.cpp.

0x4dcb1c | GuiComboBox::onRender | 1341 | EXACT (try_func.py strict 100.0%, SAME-SHAPE)
0x4dd05c | GuiComboBox::onAdd | - | EXACT (port_file.py, draft)
0x4dd180 | GuiComboBox::setFont | - | EXACT (port_file.py)
0x4dd1ac | GuiComboBox::setFontHL | - | EXACT (port_file.py)
0x4dd1d8 | GuiComboBox::openPopUpCtrl | - | EXACT (port_file.py)
0x4dd34c | GuiComboBox::closePopUpCtrl | - | EXACT (port_file.py)
0x4dd3a8 | GuiComboBox::getArrayCtrl | - | EXACT (port_file.py)
0x4dc488 | GuiComboPopUp::onRender | 1019 | DIFF 93.3% (try_func.py strict; was 1.5% port_file draft). Size equal, frame equal (add esp,-0x90).
  Left: else branch (dropsDown != 1) of the six frame points: retail d/e/f are direct stores with registers computed in place
  (d.x = x2-2 via `add eax,-2`, e/f reload x2 each) and the dropsDown bitmap `a.x/a.y` load of edx=y1 before the stores.
  Tried: field-wise vs Point2I::set for each of a,c,d,e,f (all 32 combinations, best 93.3%), Point2I temp assigns (temps in frame),
  `at` reuse of `a`. At the stop rule (two rounds + the combination sweep). Work copy: recon/program/tools_wb_combotext/combo_work_popup93.txt
0x4dc090 | GuiComboTextList::onRender | 409 | not touched (97.2% earlier, previous stop rule)
0x4dd3dc | GuiComboBox::loadBitmaps | 190 | not touched (stop rule, previous report)

Compiler notes (for the lead): (1) Borland expands an inline `Point2I::set(x,y)` with spill slots (y lower address) and copies them to the
member: a Point2I temp from `p = Point2I(x,y)` makes a worse object; `p.set()` reproduces retail's spill pattern. (2) A ternary inside a call
argument loads the object pointer before the argument's operands (matches `mov edx,[frameBma]` before `mov eax,[root]`). (3) `RectI clip(&Box2I)`
and a struct copy add pointer temps; `clip.upperL = r.fMin; clip.lowerR = r.fMax` gives retail's two-then-two dword copy.
Names: none new. Stand-ins: none. Header requests: none.
Lab proposals: none.

```records
class_run
  file: recon/program/code/simGuiCombo.cpp
  retail_range: 0x4dc090-0x4dd854
  runs: 2
  written: 2
  exact_swapped: 7
  exact_waiting: 0
  functional: 0
  diff: 3
  left: 0
  report: recon/notes/reports/wb_combotext_2026-12-03.md
```
