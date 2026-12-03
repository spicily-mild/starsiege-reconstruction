# wb_complist 2026-12-03 (SimGui::GuiCompList, 0x4e83ac-0x4ead94), second pass

Skipped (earlier reports): allowedTypes (wa, exact, preflight PASS), buildComponentList (wa, 87.7% at stop rule), twin 0x4e99d8, guiCellList.new.cpp.
Not touched: the Vector<Component *> instances 0x4ea9f8/0x4eaa28/0x4eaa44 and the 8-byte virtuals (template instances, file tail; need the Vector<T> group part).

| addr | function (GUESS) | size | verdict |
|---|---|---|---|
| 0x4e9374 | onRenderCell (0.3) | 1634 | DIFF 76.8% (try_func.py strict), file recon/program/code/wb_complist_x3.cpp. Left: inline drawLine2d argument temps (retail copies the colour only for the 2nd line), end-point construction order, frame size 0xe4 vs mine; text and stock tail not checked line by line |
| 0x4e87c8 buildSkinList | 2952 | NOT WORKED |
| 0x4e8c84 addCell | | NOT WORKED |
| 0x4e9b0c.. 16 functions (3820 B first: the GuiCellList-side vfunc with skins\%s) | 4144 | NOT WORKED |

Findings: the cell colour is `index==selected ? 0xec : (dis ? 0xf3 : 0xee)` (reproduces retail's ecx arithmetic); validity test must be `if ((bool)components[index]->small)` directly (a `bool ok` local or a helper taking Resource& adds stack slots); retail's skinMode branch draws with the 4-arg stretch drawBitmap2d; fonts +0x1cc hFont / +0x1d4 hFontDisabled (Resource is 4 B); stock text format "%d" at 0x6d88e7; stock uses getComponentStock(findComponent(id)) for kind<8, getVehicleStock(findWeaponData(id)) for kind 8..13.
Guessed names: hFont/hFontDisabled/textVPosDelta use (0.3), frame bitmaps 0/1/2 = normal/disabled/selected (0.4).
Requests: none. Lab proposals: none

```records
class_run
  file: guiCompList (range 0x4e83ac-0x4ead94)
  retail_range: 0x4e83ac-0x4ead94
  runs: 2
  written: 1
  exact_swapped: 0
  exact_waiting: 0
  functional: 0
  diff: 1
  left: 0x4e87c8, 0x4e8c84, 0x4e9b0c-0x4ea9f8, Vector instances 0x4ea9f8-0x4eab3c
  report: recon/notes/reports/wb_complist_2026-12-03.md
```
