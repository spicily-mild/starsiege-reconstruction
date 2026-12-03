# wd_waitroom 2026-12-03 (WaitRoomDelegate, 0x53bc08-0x53ebc0), reconstruction, names are guesses

Functions (strict try_func.py unless noted)
0x53c834 | onAdd | 146 | EXACT (try_func) -> part z2
0x53c8c8 | onNewContentControl | 1079 | EXACT (try_func 100%; draft was 93.2%) -> part z2. Two fixes: (1) the dedicated-session test as a static inline bool function `isDedicatedSession(s){return !s->flag54 && s->info->mode==3;}` (guess name 0.4; a bool local gives `mov al,1` + extra stack slot, a plain `if` gives jumps), (2) `char name[256]` declared before the `for (int i...)` loop (else the lea of name is scheduled after the Console load).
0x53bc08 | onMessage | 1128 | DIFF 99.5% (try_func): retail `mov ebp,eax; mov edx,[ebp+0x468]` for pm in case 0x1fbdd (pm kept in ebp), ours uses eax directly (5 B shorter). Tried: separate local, `register`, `= 0` init, declaration order, int temp, && forms: stop rule.
0x53c6f8 | preRender | 316 | DIFF 99.5% (try_func): retail `xor ecx,ecx` before `mov cl,[esp+0x36]` (the byte pushed as 3rd arg of PlayerManager::sendPlayerInfo, 0x4202f0); no spelling gives the xor (tried int/unsigned/BYTE locals, casts, +0/&0xff/*1, a header copy with `int value`; locals change evaluation order). Possibly the param or the PlayerInfoRecord field type differs in retail: header evidence needed. Stop rule.
0x53c0c0 fireMissionEnd, 0x53c204 updateButtons, 0x53c500 getVisibleTabMessage, 0x53c55c showTab: EXACT (try_func) but not swappable: their literal pool is preceded by onMessage's literals (data 0x6e50d4 tables, then onMessage strings from 0x6e5137), so a part needs onMessage exact (PREFLIGHT: 149 of 252 B data differ). No part written.
0x53cd00 buildLists: NOT WORKED (3843 B, 19%; cap).  setButtonsEnabled/checkVehicleAllowed/setHelpTagText: see wa/wb reports (x3 holds them).

Part: recon/program/code/waitRoomDelegate_z2.cpp (onAdd + onNewContentControl, 0x53c834-0x53cd00): PREFLIGHT PASS with DATA 6e527c (data starts at "simCanvas", mid-pool after updateButtons' literals; 6e5278 fails, 6e527c passes). name_conflicts: 0 UNRESOLVED-AFTER-SWAP (11 pre-existing TWO-NAMES, none mine).
Requests: add the swaps line; if onMessage/preRender get fixed, fireMissionEnd..showTab become a part from 0x53bc08 (needs onMessage).
Lab proposals: none.
Variant draft kept: recon/program/tools_wd_waitroom/wr_ok_draft_variant.txt (whole-file draft with the onNewContentControl fixes, onMessage/preRender still at 99.5%).

```records
class_run
  file: waitRoomDelegate
  retail_range: 0x53bc08-0x53ebc0
  runs: 4
  written: 2
  exact_swapped: 2
  exact_waiting: 4
  functional: 0
  diff: 2
  left: 1
  report: recon/notes/reports/wd_waitroom_2026-12-03.md
```
