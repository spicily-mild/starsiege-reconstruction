# vehiclerende (VehicleRenderImage), 2026-11-27c

Bounds: file = VehicleRenderImage ctor 0x481f34 (not mine, another agent) .. 0x48398c (end block ends with TaggedClass<ESDestroyEvent> dump 0x483970; 0x48398c starts the next file's block). 0x481e40 is the previous file's Timer helper. ES events' pack/unpack and registration objects lie inside the file.

Files: recon/include/vehicleRenderImage_p.h (class layout, evidence in comment), recon/program/code/vehicleRenderImage_p1.cpp (setNodeState, not swapped), _p1b (setShadowDetailsA), _p2 (vriDrawBox, clearSkinned), _p3 (ES events, unproven), _p4 (setSkin, clearSkin, getUnknownPolys).

Functions (names are guesses 0.2-0.4):
- 0x481fc0 setNodeState: DIFF/functional-ish, 181 B vs 183; only the first vector size test differs (retail loads count to eax, edx for array). Two rounds done.
- 0x482078 setShadowDetailsA: EXACT (in p1b). 0x4828c8 vriDrawBox (free function, name guess): EXACT. 0x482b60 clearSkinned EXACT. 0x483148 setSkin EXACT. 0x4831bc clearSkin EXACT. 0x4831d8 getUnknownPolys EXACT (calls the SimInteriorShape overload 0x67fe54).
- 0x483408..0x4836f0 ESDestroyEvent/ESRegenEvent getClass/unpack/pack: all EXACT (pack needed an inlined clamp helper with `lim <= v ? lim : (-lim >= v ? -lim : v)`, last variable written `w >= lim ? lim : ...`). _TEXT of p3 is whole 0x483408-0x48398c (static init, dtor, create, dump generated); _DATA differs only by a 5-byte ".sae" literal from simDamageEv.h pulled in by shared vehicle_m.h (which declares the event classes); gate said "externals resolve to no or several retail addresses" for p3 with data 6c67d4. Line kept as unproven.
- NOT WORKED: 0x481f34 ctor (other agent), 0x4820a8 render (2080 B), 0x482b68 and 0x482e10 (ground probes), 0x4831f0 RandomGen vriRandom(0x8377) static init (esDamage.h pulls data), 0x483200/0x483230/0x48324c Vector<Point3F> dtor/ctor/resize instances, 0x4832e8 type descriptors, 0x48335c dtor.

Gate: parts p1b, p2, p4 passed ALL CHECKS PASSED (log work/vehiclerende/check_full.log).
Layout: ESShapeInstance (esShapeInstance.h) at +0x234, Material at +0x23c, two Vector<int> at +0x2c0/+0x2d0.
Lab proposals: none.

```records
class_run:
  file: VehicleRenderImage (vehicleRenderImage_p1b, _p2, _p4; _p3 unproven)
  retail_range: 0x481fc0-0x48398c
  runs: vehiclerende 2026-11-27c
  written: 15
  exact_swapped: 6 (3 parts, 887 B)
  exact_waiting: 8 (p3 0x483408-0x48398c whole and exact, data .sae literal from simDamageEv.h via vehicle_m.h)
  functional: 0
  diff: 1
  left: static initialiser 0x4831f0 (vriRandom, with the render part); render 0x4820a8
  report: recon/notes/reports/vehiclerende_2026-11-27c.md
```
