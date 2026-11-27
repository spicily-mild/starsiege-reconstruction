# ircchannellist 2026-11-26: fearGuiIRCChannelList.cpp (SimGui::GuiIRCChannelFancyList)

Swapped whole: `recon/program/code/fearGuiIRCChannelList.cpp 4bff24 6cd8fc` (code 0x4bff24-0x4c0c7c, 3,416 B incl. type descriptors/thunks; data from 0x6cd8fc).
Gate: `tools/check_state --full` -> ALL CHECKS PASSED (M4+: 781 recon files, 0 bytes outside .reloc).

Retail is not the Tribes file: base is GuiFancyList (simGuiFancyList.h), two columns, one strcmp qsort callback, Channel = {name, topic} (8 B, no fOwnsStrings;
addChannel keeps the strings and ignores its 4th (stack) bool: ret 4). Header: recon/include/ircChannelList_p.h (names GUESS 0.4, from the Tribes members).
Bounds: first function 0x4bff24 (callback; 0x4bff1c-23 is the previous file's last Responder thunk), last = GuiFancyList dtor 0x4c0b88 (244 B); 0x4c0c7c = next file's Control ctor.

Functions (11 + callback, all EXACT): callback 0x4bff24 (strcmp inline, `sortNegate ? 0 - r : r`), ctor 0x4bff9c, dtor 0x4c0060, onAdd 0x4c01b8, clear 0x4c03b4, showMatches 0x4c03f4,
onRemove 0x4c0528, sort 0x4c0550 (vtable slot 66), addChannel 0x4c059c, getSelectedChannel 0x4c0630, onRenderCell 0x4c0654 (slot 72), GuiIRCChannelScrollList::onWake 0x4c0864.
Compiler notes: separate assignments for the three font tags (a chain differs); `if (Parent::onAdd()) {...return true;} return false;` (early return differs); onRenderCell wants
`if (active) {...} else font = inactive` and a `switch(columns[col].id)`; the bitmap y uses textPos.y. The type descriptor of Vector<...::Channel *> names the NESTED struct: an outer
`IRCChannel` struct gave 32 differing bytes (0x4c0b28) in the descriptor: keep Channel nested in the class.
GuiFancyScrollList_g::setEnabled (0x4fa2b0) = GuiFancyScrollList::setActive of the parked simGuiFancyList.cpp, GuiIRCActiveTextEdit::associateList 0x4bdbe8 = an earlier unwritten file: both stand-ins stay.

Stand-ins: GuiIRCChannelList replaced (ircJoin_p.h typedef to the real class; row in tables/placeholder_names.csv); W-040 row noted (partly resolved).
Not worked: none. Open blockers: none. Lab proposals: none.

```records
class_run:
  file: fearGuiIRCChannelList.cpp
  retail_range: 0x4bff24-0x4c0c7c
  runs: ircchannellist 2026-11-26
  written: 12
  exact_swapped: 12
  exact_waiting: 0
  functional: 0
  diff: 0
  left: nothing
  report: recon/notes/reports/ircchannellist_2026-11-26.md
```
