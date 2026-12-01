# W-060 / W-061: why vehicle_p.h cannot be included with Weapon.h, turret_p.h, staticShape_p.h, PlayerManager_p.h (2026-11-30, lead)

Measured with `python3 -I scripts/probes/header_clash.py vehicle_p.h Weapon.h turret_p.h staticShape_p.h PlayerManager.h PlayerManager_p.h`:
- vehicle_p.h + Weapon.h: 8 classes defined twice: WeaponData (vp 96 / W 72), ProjectileData (116/116), WeaponGroup (37/142),
  Vehicle (vp 667 full class / W 165 stub), Weapon (117/183), WeaponMount (147/280), WeaponList (31/383), WeaponArray (148/390).
- vehicle_p.h + staticShape_p.h: StaticShape (vp 615 / sS 133).
- vehicle_p.h + turret_p.h: both of the above (turret_p.h includes Weapon.h and staticShape_p.h).
- vehicle_p.h + PlayerManager_p.h: Vehicle stub at PM_p 97, and findVehicleDefinition(int) declared with another type (PM_p 93).
- vehicle_p.h + PlayerManager.h: compiles (the hercplugin2 report's claim for PlayerManager.h is wrong; it is PlayerManager_p.h).
No recon .cpp includes both sides today, so the fix changes no swapped object by itself (check_state decides).

Fix (headers owner; one change, then tools/check_state --full):
1. Weapon.h is the fuller copy of the weapon classes: vehicle_p.h `#include "Weapon.h"` and drops its 7 weapon copies
   (compare the members first: a name or offset only in vehicle_p.h's copy moves into Weapon.h with its comment).
2. Weapon.h's `class Vehicle : public SimObject` stub (unk598, flags5d4, flags5d8, isFlag20, isFlagged, recalcMass) -> a forward
   declaration; its inline users move to a small `weaponVehicle_p.h` or the files that use them include vehicle_p.h. Check the
   stub's members exist in vehicle_p.h's Vehicle at the same offsets (+0x598, +0x5d4, +0x5d8) first.
3. vehicle_p.h includes staticShape_p.h and drops its StaticShape copy (same member check).
4. PlayerManager_p.h: Vehicle stub -> forward declaration; findVehicleDefinition one signature.
Then hercPlugin_p3.cpp can drop StaticShapeCast, the Turret stub and the local VehicleCreateRequestEvent copy (W-060, W-061).

Member check of step 2 (2026-11-30): +0x598 (vp: HercImage *image; W: void *unk598), +0x5d4/+0x5d8 BitSet32 and recalcMass agree.
**Conflict:** `isFlag20()` is `flags5d4.test(0x20)` in Weapon.h (applyList, "being controlled") but `flags5d8.test(0x20)` in vehicle_p.h
(0x47ba48, veh3). Either two retail accessors share one guessed name or one copy is wrong: read 0x47ba48 and Weapon's applyList
(`retdis.py`) before merging; if both are right, the Weapon.h one gets its own name (placeholder_names.csv row).
Settled the same day: retail applyList 0x495794 tests `byte [eax+0x5d4], 0x20` at 0x495984 (and `[eax+0x5d8], 1` at 0x4959cc =
isFlagged): Weapon.h's isFlag20 is right; its one caller is Weapon_p1.cpp:443. vehicle_p.h's isFlag20 (flags5d8) has no caller in
recon/program/code and 0x47ba48 reads neither word in its first 0x600 bytes: keep Weapon.h's form when merging, drop or rename the other.
