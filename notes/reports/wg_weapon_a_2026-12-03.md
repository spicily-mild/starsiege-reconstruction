# wg_weapon_a (160th) WeaponArray/Weapon 0x496204-0x497e00, NOT WORKED rows of earlier passes
0x497b2c | Weapon::renderQuery (GUESS 0.3, header declares SimQuery*, retail SimRenderQueryImage) | 544 | DIFF 93.9% (try_func.py strict); file recon/program/code/Weapon_uf1.cpp (uses code/Weapon_z.h for loadFlashShape). Differs: retail q in ebp, render context in edi; ours q in edi and context reloaded from q+0x40c (3 loads). Variants tried: pointer/reference rc, srf inlined, declaration order, count++ split, q cast placement (88.4 -> 93.9 best). Permuter could not run (include "code/Weapon_z.h" not found in work/perm).
0x497d98 | Weapon::loadShape | 744 | NOT WRITTEN: needs an inline ESPluginInstance ctor (vtable 0x6c79ac, fields +0x1bc.. set to constants _DAT_00498074/78) and Weapon.h declares ESPluginInstance without ctor; a stand-in subclass would give the wrong vtable/RTTI. Request: declare ESPluginInstance(Resource<TS::Shape>&, ResourceManager*) inline ctor in Weapon.h.
0x4974a0-0x4975d0, 0x497584 group | Vector<T> ctor/dtor/resize instances (communals emitted by the callers 0x49a6a0, 0x4962a0, 0x4964f4, 0x497230): not separable as a part, they follow when the whole unit swaps.
0x496204/0x4962a0 ctor/dtor: C30, skipped. 0x497728 WeaponCollisionImage dtor: skipped (communal/vtable).
Not reached/skip per earlier reports: stop-rule DIFFs (selectBest, inspectRead/Write, command, getMaxRange, next, removeMultiplier, processQuery).
## Requests
- Weapon.h: renderQuery(SimRenderQueryImage*) instead of SimQuery*; loadFlashShape declaration (0x497a78); ESPluginInstance ctor.
## Lab proposals
none
```records
class_run
  file: Weapon_uf1.cpp
  retail_range: 0x496204-0x497e00
  runs: 1
  written: 1
  exact_swapped: 0
  exact_waiting: 0
  functional: 0
  diff: 1
  left: 10
  report: recon/notes/reports/wg_weapon_a_2026-12-03.md
```
