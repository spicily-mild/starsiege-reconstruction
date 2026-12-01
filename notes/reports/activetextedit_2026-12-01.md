# activetextedit 2026-12-01 (SimGui::GuiActiveTextEdit, retail 0x4bdadc-0x4be084)

Bounds: 0x4bdadc ctor (calls GuiTextEdit 0x4e269c, Timer::Timer); vtable 0x6cccdc is the only data user; code 0x4bdadc-0x4bdd44 (6 functions,
type descriptors, 3 inline virtuals 0x4bdcc4-0x4bdce9, 10 Responder thunks 0x4bdcec-0x4bdd43), then emitted communals (GuiTextEdit/SimpleText/Control
dtors, type descriptors) to 0x4be084 (placed by the delinker, preflight place pass OK). Data line: 0x6cccd0 (own communal; 8 B ".sae" left out, O3).

Functions (all names Tribes names, FGIRCActiveTextEdit -> SimGui::GuiActiveTextEdit, class name RTTI-verified; layout objList +0x45c, timer +0x460,
fListGenerated +0x478; base GuiTextEdit instead of Tribes TextEdit):
- 0x4bdadc ctor EXACT; 0x4bdb14 dtor EXACT; 0x4bdbdc onWake EXACT; 0x4bdbe8 associateList EXACT; 0x4bdbf0 onPreRender EXACT; 0x4bdc3c onKeyDown EXACT.
- No IMPLEMENT_PERSISTENT: getClass (slot 5, 0x4c5bec) is in another file's tail.
swap_preflight PASS (6 of 6 exact, 388 B; communals placed to 0x4be083). lib_extern_check: 0 flagged.

Gate: check_full FAILED only for a caller outside my files: fearGuiIRCJoinControl (ircJoin_p.h) calls the stand-in name
SimGui::GuiIRCActiveTextEdit::associateList (0x4bdbe8): ILINK32 unresolved external. name_conflicts: UNRESOLVED-AFTER-SWAP 0x4bdbe8. The other
reported differences (p_scane, p_rastdc data, rsrc) were not examined; they likely follow the failed link.

Requests: recon/include/ircJoin_p.h: replace the stand-in class GuiIRCActiveTextEdit (line ~33-37, +0x45c list) by `#include "fearGuiIRCActiveTextEdit.h"`
and `typedef GuiActiveTextEdit GuiIRCActiveTextEdit;` (placeholder_names row, W-040 style). Then rerun the gate with my line.

Lab proposals: none.

```records
class_run
  file: recon/program/code/fearGuiIRCActiveTextEdit.cpp
  retail_range: 0x4bdadc-0x4be084
  runs: 1
  written: 6
  exact_swapped: 0
  exact_waiting: 6
  functional: 0
  diff: 0
  left: 0
  report: recon/notes/reports/activetextedit_2026-12-01.md
header_request
  header: recon/include/ircJoin_p.h
  change: drop stand-in GuiIRCActiveTextEdit, include fearGuiIRCActiveTextEdit.h and typedef GuiActiveTextEdit GuiIRCActiveTextEdit
  evidence: ILINK32 unresolved SimGui::GuiIRCActiveTextEdit::associateList (0x4bdbe8, caller fearGuiIRCJoinControl); name_conflicts UNRESOLVED-AFTER-SWAP
```
