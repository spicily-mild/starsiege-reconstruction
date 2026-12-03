# wa_waitroom 2026-12-03
- checkVehicleAllowed 0x53def4: 100% (try_func strict). Fix: `playerId == (int) manager->getId()`. New part recon/program/code/waitRoomDelegate_x1.cpp, line `recon/program/code/waitRoomDelegate_x1.cpp 53def4 6e53d6` (mid-dword data, per preflight).
- setButtonsEnabled 0x53de84: 96.4% (port_file), registers only (cl vs dl); 3 spellings did not move it.
- Not worked (time): onMessage, preRender, onNewContentControl, buildLists, setHelpTagText.
- Lab proposals: none.
```records
class_run:
  file: waitRoomDelegate.cpp
  retail_range: 0x53bc08-0x53ebc0
  runs: 1
  written: 2
  exact_swapped: 0
  exact_waiting: 1
  functional: 1
  diff: 5
  left: 5
  report: recon/notes/reports/wa_waitroom_2026-12-03.md
```
