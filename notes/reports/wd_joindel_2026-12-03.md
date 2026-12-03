# wd_joindel 2026-12-03 (SimGui::JoinDelegate 0x535478-0x537ea8)
New part recon/program/code/joinDelegate_z1.cpp = x1 (load, saveDefault, save) + ctor 0x535f74 (268 B) + x2 (onAdd, onRemove, setupConnectionCombo). Preflight (SS_SWAPS = copy without the x1 line): PASS, 7 of 7 functions exact (1724 B), text 0x535b58-0x536214, data 6e33bb (-> 6e33b8..6e36c0 equal to retail). The vtable communal @SimGui@JoinDelegate@3 0x6e39a0 lies outside the range and is dropped (references go to retail): preflight accepts it.
0x535b58 | AddressBook::load | 298 | EXACT (strict, preflight)
0x535c84 | AddressBook::saveDefault | 16 | EXACT
0x535c94 | AddressBook::save | EXACT
0x535f74 | JoinDelegate::JoinDelegate | 268 | EXACT (preflight)
0x536080 | onAdd, onRemove, setupConnectionCombo | EXACT
Request: REPLACE the line `recon/program/code/joinDelegate_x1.cpp 535b58 6e33bb` in tools/swaps.txt by `recon/program/code/joinDelegate_z1.cpp 535b58 6e33bb`. check_state not run (brief).
Not reached (cap, not worked): showList, updateButtons (x3), pollMaster (functional), checkSelected, onGameInfo, onNewContentControl, onMessage, setupAddDialog, 0x535478 pair.
```records
class_run
  file: recon/program/code/joinDelegate.cpp
  retail_range: 0x535478-0x537ea8
  runs: 3
  written: 1
  exact_swapped: 0
  exact_waiting: 7
  functional: 1
  diff: 2
  left: 6
  report: recon/notes/reports/wd_joindel_2026-12-03.md
```
