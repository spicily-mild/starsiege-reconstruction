# b_navmarker: esNavMarker blocker 0x4885a8 / 0x488b1c (2026-12-03)

Result: EXACT, no new matching needed; the blocker was only the stand-in naming. vehicle_m5d.cpp called the ESNavMarker members as free functions
on the NavMarker stand-in. Rewritten to call the real members (esNavMarker_p.h already declares them), all 4 functions of vehicle_m5d stay exact
(swap_preflight: 4 of 4 exact at 0x4690b8, only the expected owner overlap with line 481).

Files written (originals untouched):
* recon/program/code/vehicle_m5d.new.cpp  replaces vehicle_m5d.cpp (swaps line 481 unchanged). Includes esNavMarker_p.h; ESNavMarker::findEnabled/nextId/prevId and ((ESNavMarker*)n)->sub_4885a8(false); casts keep Vehicle::sub_4690b8 returning NavMarker*.
* recon/program/code/esNavMarker_p1.new.cpp  replaces p1 (line 499): onAdd, onRemove + sub_4885a8 (0x4885a8, 116 B): range 0x4884c4-0x48861c, 3 of 3 exact (344 B).
* recon/program/code/esNavMarker_p2.new.cpp  replaces p2 (line 501): processEvent, indexOfId + findEnabled (0x488b1c, 68 B): range 0x488a80-0x488b60, 3 of 3 exact (224 B).
Swaps lines (same addresses, new files): esNavMarker_p1.new.cpp 4884c4 ; esNavMarker_p2.new.cpp 488a80 (or rename over the originals); vehicle_m5d line stays.
Not yet checked: check_state --full (lead). Remaining stand-ins in vehicle_m5.cpp draft (not swapped) and vehicle_m5.h (sub_488e58/488ed0/488ee0 still there, used by vehicle_m5.cpp only) are untouched; m5.cpp still calls the old names.
The 740 B counted also the ESNavMarker ctor/dtor (C30, vtable) and the Footprints head: those still wait on the whole class / file end.

```records
blocker
  file: esNavMarker (0x4885a8, 0x488b1c and the Footprints head)
  note: 0x4885a8 and 0x488b1c resolved 2026-12-03: vehicle_m5d.new.cpp calls the members, esNavMarker_p1/p2.new.cpp add them, preflight exact; ctor/dtor (C30) and Footprints head still wait
```
