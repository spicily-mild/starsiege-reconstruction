# wa_combotext 2026-12-03 (GuiComboTextList/GuiComboPopUp/GuiComboBox, 0x4dc090-0x4dd854)
Existing draft simGuiCombo.cpp: 28 of 32 exact; 4 DIFF (onRender x3, loadBitmaps). Stopped early (time).
- GuiComboTextList::onRender 0x4dc090: 97.2% (try_func.py; port_file draft 26.8% sim). Best spelling: `Point2I cur = Point2I(offset.x, offset.y);` instead of `= offset` (size 411 B matches). Remaining: retail frame 0x24 vs 0x1c (an extra 8-byte Point2I-sized stack temp, not found; unused locals/Box2I copy made it worse), and sub for bottomEdge scheduled after the loads of esi/ecx. Saved: recon/program/tools_wa_combotext/onRender_best_97.2.txt
- GuiComboBox::loadBitmaps 0x4dd3dc: 54.7% (try_func.py). Retail spills both this ([esp]) and tag ([esp+4]) (extra register pressure vs GuiTextEdit::loadBitmaps which is exact); 4 spellings (self alias, local bm, do-while, local manager) do not move it.
- onRender PopUp 0x4dc488 (1.5%) and ComboBox 0x4dcb1c (7.5%): NOT WORKED.
Nothing swappable. Lab proposals: none.
```records
log
  session: wa_combotext 2026-12-03
  text: GuiComboTextList::onRender 97.2% with Point2I(offset.x, offset.y) copy; frame 0x24 vs 0x1c left; loadBitmaps 54.7% at stop rule; two onRenders not worked
```
