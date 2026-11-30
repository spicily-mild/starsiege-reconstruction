# popupmenu run, 2026-11-30: SimGui::GuiPopUpMenu (whole file, 14 functions)

File: recon/program/code/simGuiPopUpMenu.cpp (name a GUESS 0.4), header recon/include/simGuiPopUpMenu.h (new, full layout with evidence).
guiIRCListBox.h: its partial GuiPopUpMenu declaration replaced by `#include "simGuiPopUpMenu.h"` (MENU_* enum moved to the new header);
all guiIRCListBox.cpp functions stay EXACT (port_file before/after).

## Bounds and evidence
Code 0x4d5770-0x4d63d4: ctor first vtable user; own helpers 0x4d6288 (PopUpMenuEntry ctor) / 0x4d6298 (dtor, out of line, delete flags 3) / Vector<PopUpMenuEntry*>
dtor/ctor/resize 0x4d62c8/0x4d62f8/0x4d6314 (compiler communals); five Responder thunks 0x4d63ac-0x4d63cc (from the vtable 0x6d5d90).
Data: swaps address 0x6d5c9c (unreferenced ".sae" left out, quirk O3), vtables 0x6d5ca8 / 0x6d5d90.
Source: Tribes FearGui::FGPopUpMenu back-ported; retail differs: onMouseUp uses popDialogControl + onMessage (no makeFirstResponder/handleDLGClose), check bitmap at
offset.y+7, colours 0xf7/0xfb/0xee, string tags as numeric literals, no AssertFatal checks. Slots 51-55 = onMouseMove, onMouseDragged, onRightMouseDragged, onMouseUp, onRightMouseUp.

## Functions (all EXACT per port_file)
| addr | name | conf |
|---|---|---|
| 0x4d5770 ctor | GuiPopUpMenu | verified |
| 0x4d57fc dtor | ~GuiPopUpMenu | verified |
| 0x4d5918 | appendMenu | Tribes name 0.8 |
| 0x4d5ab4 | setPos | 0.8 |
| 0x4d5acc | onWake | 0.9 |
| 0x4d5bd8 | inHitArea | 0.8 |
| 0x4d5c20/0x4d5ca4/0x4d5cb0 | onRightMouseUp / onRightMouseDragged / onMouseDragged | 0.8 |
| 0x4d5c2c | onMouseUp | 0.8 |
| 0x4d5cbc | onMouseMove | 0.8 |
| 0x4d5d8c | onRender | 0.9 |
| 0x4d6288 / 0x4d6298 | PopUpMenuEntry ctor/dtor (struct name GUESS 0.4; Tribes: MenuEntry) | 0.4 |
Compiler notes: the entry struct needs OUT-OF-LINE ctor/dtor in the .cpp (inline gave a larger ~GuiPopUpMenu); dtor sets lpszText = NULL after delete[].

## Lab proposals
none

```records
log:
  session: popupmenu 2026-11-30
  text: simGuiPopUpMenu whole file 0x4d5770-0x4d63d4 14/14 exact; header simGuiPopUpMenu.h; guiIRCListBox.h includes it
class_run:
  file: simGuiPopUpMenu
  retail_range: 0x4d5770-0x4d63d4
  runs: 1
  written: 14
  exact_swapped: 14
  exact_waiting: 0
  functional: 0
  diff: 0
  left: none
  report: recon/notes/reports/popupmenu_2026-11-30.md
```
