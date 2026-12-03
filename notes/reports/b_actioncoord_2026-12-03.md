# b_actioncoord: ActionCoordinator::onSimActionEvent (0x459be8), 2026-12-03

Result: NOT exact. The header change alone does not make it exact; it moves strict 88.5% -> 88.6% and -S 95.2% -> 95.4% (funcdiff/try_func).

Tried (2 rounds, local copy work/b_actioncoord/lib/code/, patched PlayerManager.h copy beside the source):
1. VehicleCreateRequestEvent ctor sets the address inside the inline ctor:
   `VehicleCreateRequestEvent(int id = 0) { type = VehicleCreateRequestEventType; vehicleId = -2; sourceId = id; address.set(0x273, 0x800); }`
   and the `ev->address.set(0x273, 0x800);` line removed from the RESPAWN case. Effect: the set now sits inside the null check
   (as in retail 0x459d95-0x459dbd). Via a setDest() helper or a local SimAddress* the output is the same.
2. Still differs after that: retail has a bigger frame (add esp -0x44, ours -0x1c: ten more dword temps) and spills the inlined
   SimEvent ctor's temporaries ([esp+4], [esp+8]: address and flags pointers) because ebp is live across the function in retail
   (ours uses ebp for lea [ebx+8]). The EASY case bool is stored to [esp+0xc] (retail) vs a plain register chain (ours, je/jne shape).
   So the remaining difference is function-wide register pressure/spilled temporaries (the TELL_TARGET dynamic_cast temporaries
   noted in blockers.csv), not the ctor. Register-only/C117 class: `functional` at -S 95.4% unless the temporaries are found.

Header declaration for the headers owner (PlayerManager.h:135), if wanted for the later exact match (it is also needed shape-wise):
   VehicleCreateRequestEvent(int id = 0) { type = VehicleCreateRequestEventType; vehicleId = -2; sourceId = id; address.set(0x273, 0x800); }
Check first that the other user of this ctor (retail 0x41cac8, PlayerManager_wpmm.cpp) does not set the address a second time.

## Lab proposals
none

```records
blocker
  blocker_addr: 0x459be8
  rounds: 2 (b_actioncoord)
  what_differs_now: ctor address.set inside the null check reproduced by the header change (+0.1%); still 10 spilled temporaries (frame -0x44 vs -0x1c, ebp live in retail), EASY bool spilled to [esp+0xc]
```
