# b_hudmtrctrl 2026-12-03: HudMtrCtrl blocker 0x513db0

Source: recon/program/code/simGuiHudMtrCtrl.new.cpp (copy of simGuiHudMtrCtrl.cpp with three changes).
port_file.py: 27 functions, 26 EXACT/CALLS, 1 to fix (hudSlot78 0x513e70, 92.1% (port_file.py); -S 100%, functional).

- playSound 0x513db0: already exact in the current file (Sfx::Manager::Play inline); the blockers row was stale.
- hudSlot65 0x513dd0: `extent = resourceSets[hudMode].size;` (Point2I copy) is exact (was two scalar copies, registers differ).
- hudSlot69 0x513b74: `int t = hudMeterTable[hudInt1e4].type;` as its own statement, then `*dst = *(&layout->entry[t].kind)` exact.
- hudSlot70 0x513bc4: `int t = ...type;` first, then `MtrBlock *src = &mtrState;` then the assignment: exact. (Order of t and src matters.)
- hudSlot78 0x513e70: esi/edi swap of `set` and `rm` only; permuter (3 rounds) and 2 spelling rounds did not move it: functional.
- Lab: none. Note: try_func.py object names collide case-insensitively across agents (va.cpp vs vA.obj): use unique file names.

Swaps: the whole file (ctor/vtable) waits on slot 78 (functional, not exact) -> C30: only the exact non-ctor functions could be partial files; p2 (0x513c14) and p3 (0x513e00) already swapped; slots 65/69/70/playSound 0x513b74-0x513dcc lie before p2 and have no part yet (a part 0x513b74-0x513e00 not tried).

```records
log
  session: b_hudmtrctrl 2026-12-03
  text: HudMtrCtrl 0x513db0 blocker: playSound, slots 65/69/70 now exact (new.cpp); slot 78 esi/edi swap only, functional (-S 100%); whole file still waits on 78
```
