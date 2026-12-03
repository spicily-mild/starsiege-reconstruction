# wb_footprints (2026-12-03): Footprints 0x4899b8-0x48b5a0 second pass

Evidence: range_state (holes 0x4899b8-0x48aae8, 0x48ac3c-0x48b5a0); draft recon/program/code/esNavMarkerFp.cpp; p1 (ctor/dtor/onAdd) and p2 (processQuery, dropFirst; swapped line 501-area) existed.
Works folder: work/wb_footprints (variants v_*.cpp in work/wb_footprints/code).

| function | address | size | verdict |
| Footprints::rebuildBounds (guess 0.3) | 0x48ac3c | 412 | EXACT (try_func.py strict SAME-SHAPE; part esNavMarkerFp_x1.cpp, PREFLIGHT PASS) |
| Footprints::render | 0x48add8 | 1108 | EXACT (try_func.py strict; part esNavMarkerFp_x2.cpp, PREFLIGHT PASS) |
| Footprints::Image::render | 0x48b230 | 12 | EXACT (in x2) |
| Footprints ctor/dtor/onAdd (esNavMarkerFp_p1.cpp) | 0x489a10 | 555 | EXACT, preflight PASS, NOT in swaps (C30: ctor emits the vtable; whole class waits on addQuad/updateContainer) |
| processQuery, dropFirst (p2) | 0x48aae8 | 340 | already swapped |
| Footprints::updateContainer | 0x489c3c | 70 | DIFF, skipped (stop rule from earlier run: cmp [mem] vs loaded form) |
| addQuad (guess 0.3) | 0x489c84 | 3684 | NOT WORKED: ~1 KB of inlined Vector<Point3F>/Vector<Box3F> setSize and wrap-move code; too big for the cap |
| 0x4899b8/0x4899c0/0x4899e8 | | | belong to esNavMarker (inline getDefaultShape, TaggedClass deleting dtors): not this class |
| tail 0x48b23c-0x48b5a0 | | | static ctor, Vector<Point3F>/<Box3F> communals, type descriptors: not touched |

Compiler notes (new forms):
* rebuildBounds: `const Box3F &b = boxes[i]; box.fMin.setMin(b.fMin); box.fMax.setMax(b.fMax)` gives retail's edx pointer/lea form; ring index carried as `if (lg < g++)` with loops `for (i = g; ...)` and `int i;` declared before.
* render: context pointers loaded cam, pa, srf order; projectRadius(1.0f, radius) (header params are named dist, radius; retail pushes 1.0f first); divisor in its own float temp `den`; count() spelled out with the cached `size` (the inline count() reloads corner0.size()); `fadeFrom = n - (maxN - fadeN)` with no temp; skipped-group jump `int old = start; start = (start & ~7)+7; if (start >= size) start = size-1; i += start - old;`.
* x2 part: the statics fade/quad/texCoords are NOT defined in the part (defining them pulls the data range and the static-constructor/template tail in and fails the data compare); preflight extern check says 0 undefined.

Requests to the lead: swap x1 (0x48ac3c) and x2 (0x48add8) lines below; the esNavMarkerFp.cpp draft can take the render/rebuildBounds text of the parts (not edited). Statics must be defined by the tail part (static ctor 0x48b23c) when the file end is done.
No header changes. Names guessed: rebuildBounds, addQuad, updateContainer, dropFirst (0.3 each, as in the draft).

Lab proposals: none

```records
class_run
  file: esNavMarkerFp
  retail_range: 0x4899b8-0x48b5a0
  runs: 2
  written: 3
  exact_swapped: 0
  exact_waiting: 3
  functional: 0
  diff: 1
  left: 0x489c3c updateContainer DIFF; 0x489c84 addQuad not written; tail 0x48b23c-0x48b5a0
  report: recon/notes/reports/wb_footprints_2026-12-03.md
```
