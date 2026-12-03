# b_shutdown 2026-12-03: GuiAdminPlayerList::onWake 0x5068ac

Result: strict 100% (try_func.py, SAME-SHAPE, 116 B). Fix: the findObject+dynamic_cast moves into a
`static inline PlayerManager *findPM(SimManager *m)` helper; the vptr temp then is edx as in retail.
Rounds: 7 variants (if-declaration, split locals, SimObject* local, cast of cast, ternary, != 0 all 89-97%; helper 100%).
Fixed source: recon/program/code/simGuiAdminPlayerList.new.cpp (head: ctor 0x506888 + onWake). Not run through swap_preflight/check_state
(the head needs the part head 0x506888-0x506920 swapped with the p1 part, data 0x6dbc68-0x6dbc77: lead to place the swaps line, replacing none
today; `grep simGuiAdminPlayerList tools/swaps.txt` lists only the p1 line 506920 6dbc77).
Guess: helper name findPM (confidence 0.2), shape is a guess.

```records
log
  session: b_shutdown 2026-12-03
  text: GuiAdminPlayerList::onWake 0x5068ac strict 100% via static inline helper findPM (dynamic_cast of findObject(0x273)); source simGuiAdminPlayerList.new.cpp; blocker 0x5068ac resolved pending swap of head
```
