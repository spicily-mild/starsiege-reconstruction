# wb_waitroom 2026-12-03
- setHelpTagText 0x53e1ec | 462 B | EXACT (try_func strict, 100%; port_file 92.2% before). Fix: delayed increments, `buffer.push_back(*p); p++;` (not `*p++`) in the main copy loop; dynamic_cast<GuiTextFormat> XT check 0 differ. New part recon/program/code/waitRoomDelegate_x2.cpp, preflight PASS with `53e1ec 6e5432` (mid-dword data).
- setButtonsEnabled 0x53de84 | 110 B | registers only (cl vs dl for second button store), 2 further spellings (locals for the controls) did not move it: functional, stop rule.
- NOT WORKED (cap/time): onMessage, preRender, onNewContentControl, buildLists (large, 19-80% drafts).
- Request: add the swaps line below to tools/swaps.txt. Lab proposals: none.
```records
class_run:
  file: waitRoomDelegate.cpp
  retail_range: 0x53bc08-0x53ebc0
  runs: 2
  written: 1
  exact_swapped: 0
  exact_waiting: 1
  functional: 1
  diff: 4
  left: 4
  report: recon/notes/reports/wb_waitroom_2026-12-03.md
```
