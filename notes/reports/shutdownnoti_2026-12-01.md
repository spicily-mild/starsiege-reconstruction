# shutdownnoti 2026-12-01: SimGui::GuiShutDownNotifyController

Bounds: code 0x506668-0x506888 (4 functions; the 5th brief item 0x506888 is the GuiAdminPlayerList constructor, other file). Class = SimGui::Control (428 B), no own members; constructor and vtable 0x6d5614 are in another 1999 file (as GuiActionScrollList). Data 0x6dbc34-0x6dbc68 (tag table, ".sae", 2 literals), 52 B, dword end.
Evidence in recon/program/code/simGuiShutDownNotifyController.cpp (first comment) and recon/include/guiShutDownNotifyController_p.h.

| addr | name (guess 0.3) | verdict |
| 0x506668 | onWake (slot 44) | EXACT 100% (port_file.py) |
| 0x506674 | showPanel | EXACT 100% (port_file.py); needed struct copy `PanelTags t = panelTags` and `for (int i = 0, *p = t.v; ...)` |
| 0x5066c8 | onMessage (slot 51) | EXACT 100% (port_file.py); dynamic_cast<GuiTextEdit *>, `bool ok = n != 0; if (ok) { ok = false; loop }` |
| 0x506858 | processEvent (slot 8) | EXACT 100% (port_file.py); switch(type) case SimMessageEventType, message == 0 -> onMessage(this, 0x223c0) |

Gate: check_state --full: relink of the part itself is fine (only the data-shift of 12 B reported by relink_triage at 0x6dbddc), but
"M4+: ILINK32 DROPPED g591.obj _DATA (anc_6dbc68)": after my part takes 0x6dbc34-0x6dbc68, the rest of the old gap 0x6dbc68-0x6dbc77
(the ".dtb" ".dtf" ".sae" header literals of the GuiAdminPlayerList head, 0x506888-0x5068ac not swapped) is an anchor nothing
references. Fix: swap the Admin head part (ctor 0x506888 + onWake 0x5068ac) with it, or pin/keep-ref that anchor. Not mine to write.
Files: recon/include/guiShutDownNotifyController_p.h, recon/program/code/simGuiShutDownNotifyController.cpp. Helper variants: recon/program/tools_shutdownnoti/base*.txt.
Lab proposals: none

```records
class_run
  file: recon/program/code/simGuiShutDownNotifyController.cpp
  retail_range: 0x506668-0x506888
  runs: 1
  written: 4
  exact_swapped: 0
  exact_waiting: 4
  functional: 0
  diff: 0
  left: 0
  report: recon/notes/reports/shutdownnoti_2026-12-01.md
```
