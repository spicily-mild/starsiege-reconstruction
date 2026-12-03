# wa_ircview 2026-12-03
Range 0x4c5768-0x4c5898: one function, 0x4c5768 (208 B) + 96 B of RTTI/Responder data. It is slot 7 of the GuiTextList vtable 0x6d7ae8
(data ref 0x6d7b04), i.e. the out-of-line GuiTextList::~GuiTextList (name guess 0.6; guiIRCListBox.h notes it was only seen inlined in 0x4c4a80).
Draft: recon/program/code/guiIRCListBox_x1.cpp (stand-in class, guiTextEdit_p.h has no dtor and is shared): DIFF 49.6% (try_func strict).
Retail stores no vtable pointers (no [ebx]=, [ebx+0x6c]=) and spills &member to [esp+4], saves edx at [esp]; ours stores them. Same as ssrender's ShadowRenderImage finding (implicit dtor shape).
Inline-dtor + non-virtual call variant: inlined, no symbol. Stop: 2 rounds. Header request: GuiTextList needs `~GuiTextList()` declared in guiTextEdit_p.h.
```records
header_request
  header: recon/include/guiTextEdit_p.h
  change: declare virtual ~GuiTextList() (0x4c5768, slot 7); retail has no vtable stores in it
  evidence: retdis 0x4c5768; vtable 0x6d7ae8 slot 7
class_run
  file: guiIRCListBox_x1.cpp
  retail_range: 0x4c5768-0x4c5898
  runs: 1
  written: 1
  exact_swapped: 0
  exact_waiting: 0
  functional: 0
  diff: 1
  left: 0
  report: recon/notes/reports/wa_ircview_2026-12-03.md
```
