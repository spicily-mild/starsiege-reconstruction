# SmokePuff class run (smokepuff, 2026-12-01)

Files: recon/program/code/smokePuff.cpp (one whole-file swap, no parts), recon/include/smokePuff_p.h (private header). Nothing else edited.

## Bounds and evidence
Retail 0x44f340-0x44fa18 is the file. 0x44f340 is the SmokePuff ctor (first user of the vtables of SmokePuff, fxRenderImage, SimRenderImage,
TS::RenderItem); 0x44f2f4/0x44f2fc are TaggedClass<Projectile> leftovers of projectile.cpp; the file ends with the static initialiser of the
Random at 0x71e644 (0x44f9a4, seed 0x8377) and the type descriptor block 0x44f9b4-0x44fa18 (text, from the communal `$xt$9SmokePuff`);
0x44fa18 opens the next file (helperSet_44fa18.cpp, then ShapeGroupRep). Data: _DATA 0x6b9ed0-0x6b9ed8 (literals 1.0f, 10.0f), BSS 0x71e644 (Random, 0x3fc B).

## Intent
Tribes `SimSmoke` (tribes/darkstar/SimObjects/Code/simSmoke.cpp) is the relative: getShape (0x44f5c8), the render query (0x44f7fc: translucent
test, getShape with tags 0x55c51 / 0x55c47, setTranslucent, faceCamera, setSortValue), onAdd (random axis spin, add to root container) and the
dtor (deletes image.translucentShape / nonTranslucentShape) correspond line by line. SmokePuff is the SimMovement version (physics: mass 0.001,
gravity-like force 4.905 in z, lifetime 1 s).

## Layout (retail evidence; class_layout of SimMovement = 0x1fc)
+0x1fc Point3F pos, +0x208 Point3F vel, +0x214 Resource<TS::Shape> hShape, +0x218 startTime, +0x21c lastTime, +0x220 fxRenderImage image
(0x90 B; its translucentShape/nonTranslucentShape/threads at +0x2a0.. are the ones getShape fills), +0x2b0 bool renderedYet; size 0x2b4.
The ctor sets image.itype = SimRenderImage::Translucent (image+4 = 1), type |= 0x40000000.

## Functions (all names GUESSES, confidence 0.3-0.5 unless a vtable name; port_file.py figures)
| addr | name | verdict |
| 0x44f340 | SmokePuff::SmokePuff(const Point3F&, const Point3F&) | EXACT 100.0% (port_file.py) |
| 0x44f41c | ~SmokePuff | EXACT |
| 0x44f498 | tick (guess 0.3: moves by now-lastTime, advances the thread) | EXACT |
| 0x44f530 | buildContainerBox | EXACT |
| 0x44f5c8 | getShape (SimSmoke::getShape, 0.6) | EXACT |
| 0x44f6a0 | onAdd | EXACT |
| 0x44f7fc | onRenderQuery (0.5) | EXACT |
| 0x44f910 | preLoad (static, guess 0.3) | EXACT |
| 0x44f940 | processEvent | EXACT (CALLS) |
| 0x44f98c | processQuery | EXACT (CALLS) |
| 0x44f9a4 | static init of smokePuffRand (Random, seed 0x8377) | in the same object, exact |
Compiler notes: `static const float smokeDuration = 1.0f; minDistance = 10.0f;` put the literals in _DATA (6b9ed0/6b9ed4) as in retail, a bare literal
goes to _TEXT; `fDuration / smokeDuration` stays an fdiv with the static const. `mat.p = const Point3F &` copy form needed in onAdd (pointer-based copy).
processEvent needs `switch ... break; default: return Parent::processEvent`, with `return true` after it.

## Swap
preflight PASS, 10 of 10 functions exact, _DATA equal. name_conflicts: 0 UNRESOLVED-AFTER-SWAP (0x715ea8 uses SimExplosion::SoftwareTranslucency).
Line: `recon/program/code/smokePuff.cpp 44f340 6b9ed0`

## Lab proposals
none (the lifetime 1.0 s, the 10.0 near-distance cull and the 4.905 force could be seen in a running game; not needed).

```records
class_run:
  file: smokePuff.cpp
  retail_range: 0x44f340-0x44fa18
  runs: smokepuff 2026-12-01
  written: 10
  exact_swapped: 10
  exact_waiting: 0
  functional: 0
  diff: 0
  left: none
  report: recon/notes/reports/smokepuff_2026-12-01.md
```
