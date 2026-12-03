# flyerleft report (Flyer leftovers), 2026-12-03

Bounds: 0x43705c-0x442998 (range_state). Almost every small open function already has a draft and is swapped; open ones:

- Flyer::findDef 0x43705c (47 B, flyer_p1a.cpp): DIFF 38.3% (try_func). Retail keeps no induction variable (index i in edx, array reloaded per iteration, shl/add);
  Borland gives add edx,4 pointer stepping. Variants tried (7: while, ++i, no local, size cast, braces, break/after, static idOf helper): best 42.9% (try_func, size cast / while). Tank::findDef 0x42ea54 is the identical puzzle (UNPLACED, same 38.3%). Stop rule reached; shared cause unknown.
- Flyer::setVehicleType 0x4421d4 (1092 B retail, flyer_p4b.cpp): 54.5% (try_func), 15.3% (port_file). Retail has no ebp frame, `add esp,-0x40` locals, id spilled to [esp] then reloaded, and five separate `xor reg; mov [ebx+0xd74..0xd84]` zero stores (ours: lacks them at that point). Not iterated further (time box).
- NEW part recon/program/code/flyer_p4b_x1.cpp (tail of flyer_p4b: processArguments 0x442618, writeRecordedControls 0x4426d4, readRecordedControls 0x4427e8, TaggedClass<Flyer> object): 3 of 3 EXACT (preflight strict, 729 B) but NOT swappable: _DATA at 0x6b966c has 45 bytes differing from 0x6b973b: the literal pool holds setVehicleType's pod node strings ("Left_PodA0" ...) before processArguments' literal. Blocker: setVehicleType.
- p1a, p3a, p3c: single functions already in swaps (p3a/p3c) or UNPLACED (p1a, see findDef).

Lab proposals: none.

```records
blocker
  file: recon/program/code/flyer_p4b_x1.cpp
  what: 3 exact functions 0x442618-0x4428f1 cannot be placed: data pool at 0x6b966c holds setVehicleType's literals
  needs: Flyer::setVehicleType 0x4421d4 exact
log
  session: flyerleft 2026-12-03
  text: Flyer::findDef (and Tank::findDef) retail shape (no induction variable) not reached in 7 spellings, best 42.9% try_func; setVehicleType 54.5% try_func; new part flyer_p4b_x1.cpp exact but blocked by literal order.
```
