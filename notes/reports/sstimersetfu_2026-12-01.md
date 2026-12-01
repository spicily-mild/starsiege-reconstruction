# sstimersetfu, 2026-12-01 (class run SSTimerSet::FullSet; assigned 0x464974-0x464c44)

Result: no function to write in this range; nothing swappable. 0 written.

## Bounds and evidence
- 0x464974-0x464b60: type descriptors (data inside the code segment; blockmap/retdis show no code; strings "TS::..." bytes). No function.
- 0x464b60 (48 B), 0x464b90 (28 B), 0x464bac (152 B): Vector<Damage::CollisionImageProfile> dtor/ctor/resize (8-byte elements:
  resize does `shl ebp,3`). They are communals (COMDEF in the OBJ, so funcdiff/port_file cannot see them), the template tail of the
  Damage/ESDamage file (esDamage_p2.cpp, 0x4624e0-0x464974, its header comment says the same).
- 0x464c44: next file (~ESShapeInstance side: calls ~MaterialList, ~ShapeInstance). Outside my limit.
- No SSTimerSet code here: SSTimerSet::FullSet functions are 0x4619d8-0x4620e0 and sit in ssTimerSet.cpp (swapped). The brief's
  "file, at least 0x4619d8-0x464c44" is really three files: ssTimerSet.cpp, Damage/ESDamage (esDamage_p1/p2), and the next one.

## What I did
- port_file on esDamage_p2.cpp (draft of an earlier run): 34 functions, 7 EXACT/CALLS, 27 to fix; compiled symbols exist for
  `@%Vector$t28Damage@CollisionImageProfile%@$bdtr$qqrv`, `$bctr$qqrs`, `resize$qqri` (names for pins), but the obj holds no
  out-of-line bytes for them as publics; they are COMDAT.
- A probe using push_back/setSize/ctor/dtor of that Vector (recon/program/tools_sstimersetfu/probe_vector_triple.txt) confirmed
  the template emits as communal only; bytes cannot be compared with funcdiff. Not pursued further.

## Requests
- Lead: the triple 0x464b60/0x464b90/0x464bac needs communal pins (tools/communal_pins.txt) when esDamage_p2 parts are swapped:
  `@%Vector$t28Damage@CollisionImageProfile%@$bdtr$qqrv 464b60`, `...@$bctr$qqrs 464b90`, `...@resize$qqri 464bac`
  (pin lines in the format of the existing Vector<AddrEntry> triple). The type descriptor `@$xt$40%Vector$t28Damage@CollisionImageProfile%`
  lies in 0x464974-0x464b60 (find by bytes with scripts/find_pins.py after a relink).
- The real work in this area is esDamage_p2.cpp's 27 non-exact functions (not mine).

## Lab proposals
none

```records
not_run
  range: 0x464974-0x464c44
  name: SSTimerSet::FullSet tail range
  why: type descriptors 0x464974-0x464b60 plus the Vector<Damage::CollisionImageProfile> communal triple of the Damage/ESDamage file (esDamage_p2); no function of its own
```
