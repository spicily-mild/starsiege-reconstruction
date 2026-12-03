# wb_projectile 2026-12-03 (Projectile 0x4487dc-0x44f2d8, second pass)
Previous: wa_projectile_2026-12-03.md (skipped: startFade, perpRatio, accelerate, findDef, canExplode).
0x44a428 | Projectile::vfunc57 (slot 57, guess 0.2) | 192 | EXACT (try_func.py strict 100%; swap_preflight PASS), file recon/program/code/projectile_x3.cpp
Details: position is SimMovement::lPosition (+0x188, getLinearPosition(), Tribes simMovement.h); the +0x80 read is manager->getCurrentTime() (not the def). Stand-ins: global float smokeDetail = 0x6b9cc4 (1.0f, GUESS 0.2, extern in the part); byte +0x482 accessed as pad481[1] (header names it nothing).
Other functions (all >400 B or ctor/Persistent/TaggedClass, class has no declaration for them in projectile_p.h): NOT WORKED (budget, header lacks declarations): 0x44bec8, 0x44c720, 0x44b5b8, 0x44f2b8 (creator calling ctor 0x448a18), 0x44dc14, ctors 0x448810-0x448ab0.
Requests: projectile_p.h: rename pad481[1]/pad481[2] to `char pad481; bool b482;` (then x3 can use b482); declare `virtual void vfunc57()` is already there.
```records
class_run
  file: projectile
  retail_range: 0x4487dc-0x44f2d8
  runs: 2
  written: 1
  exact_swapped: 1
  exact_waiting: 0
  functional: 0
  diff: 0
  left: 36
  report: recon/notes/reports/wb_projectile_2026-12-03.md
```
