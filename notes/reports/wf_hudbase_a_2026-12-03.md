# wf_hudbase_a 2026-12-03 (HudMapView, 0x50c378-0x50fa00, 153rd run, third pass)

One function worked; no exact function, no new part, no swaps line.

| addr | name | size | verdict |
|---|---|---|---|
| 0x50d438 | fillIcon(HudMapView *map, MapIcon *icon, MapTarget *obj, int kind) (GUESS 0.2: fills one map icon from a world object; queries 0x401 position and 0x493 type) | 620 | DIFF (try_func.py strict 60.4%, -S 90.1%) |

Draft: recon/program/tools_wf_hudbase_a/PART1_fillIcon_0x50d438.txt (a .cpp copy lived in work/wf_hudbase_a/code/PART1.cpp, not in recon/).

What matches (found by 14 spellings): the BitSet32 copy of obj+0x48 (`lea eax,[esi+0x48]; mov edx,[eax]`), `Point2F::set(x,y)` for the world position
and `Point2I::set(0,0)` for labelPos/labelSize (inline param temps at -0xc/-0x10), a by-value `mapPos(Point2F a, Point2F o)` with in-place
`a.x -= o.x; a.y = o.y - a.y; a.x *= 0.125f; a.y *= 0.125f; return a;` (fst/fstp st(0) pattern identical), origin built with
`origin.set(mapViewOffset.x, mapViewOffset.y)`, the Point2I result going through two struct temps, map->pixelsPerUnit read straight from the stack slot.
What differs: retail takes `lea edi,[ebx+0x10]` / `lea edi,[ebx+8]` as a second address of icon->worldPos / icon->mapPos and copies from edi into the
by-value temps (-0x18/-0x14, -0x48/-0x44); mine copies via eax with the address CSE'd. The same missing edi plus the two extra Point2I copies
(-0x58/-0x54 then -0x60/-0x5c) make the frame differ (0xc0 retail), so strict stays at 60%. Stop rule reached (permuter not run: the difference is
not a condition shape).

Layout evidence (retail 0x50d438): icon +0 id (obj+0x3c), +4 flags (obj+0x48, BitSet32), +8 Point2F map pos (0.125*(world-origin), y flipped),
+0x10 Point2F world pos (reply of query 0x401, tm.p at query+0x2c), +0x18 Point2I screen = (int)(pos * map+0x218), +0x20 0, +0x24 9, +0x28 0,
+0x2c/+0x34 two Point2I zeroed, +0x3c 0, +0x40 byte 0, +0x44 Query493 team byte, +0x48 flag (set when flags&0x20 and obj+0x204->+0xc != 0, clears bit 0x200000),
+0x4c kind (stack arg), +0x50 edge bits (x<=0:1, y<=0:4, x>=1024:2, y>=1024:8), +0x54/+0x58/+0x5c zero; returns 0 when an edge bit is set and kind == 5.
Constants: 0x50d698 = 0.125f, 0x50d69c = 0.0f, 0x50d6a0 = 1024.0f; 0x6b76c0/c4 = mapViewOffset (-4096, 4096; PlayerManager_wpma.cpp).
Callers: 0x50e883, 0x50eaab, 0x50ef85, 0x50f392 (inside 0x50e41c, 5096 B, not worked).

Requests to the lead
- hudBase_p.h HudMapIcon: replace `float x, y; Int32 pad10, pad14; Int32 screenX, screenY;` by `Point2F mapPos; Point2F worldPos; Point2I screen;` and
  `Int32 labelX, labelY; Int32 labelW, labelH;` by `Point2I labelPos; Point2I labelSize;` (same offsets: +8, +0x10, +0x18, +0x2c, +0x34). Names are guesses 0.2.
  Fields +0x4c/+0x50 are kind-arg and edge bits, not "int4c/int50 of an icon id" (drawIcon 0x50d6a4 reads +0x50 as "off the map").
- The by-value Point2F copies in the retail code suggest the 1999 file used inline Point2F/Point2I helpers; spelling of the `lea edi` part is open.

Not worked (budget spent on 0x50d438): 0x50dce8 (hover update, 1460 B), 0x50e41c (5096 B, four functions), 0x50fe6c (label measure), 0x50d31c ctor (C30),
0x50c378 onAdd / 0x50e0c8 maskAt / 0x50e154 zoomStep / 0x50f894 labelOverlapOf / 0x50fcdc labelPlace (earlier stop rule, skipped).
Holes 0x50c920-0x50c9f8 and 0x50d160-0x50d1c4 are ctor thunks (C30).

Stand-ins used: MapTarget (SimObject + id +0x3c, BitSet32 flags +0x48, def +0x204), MapDef (hidden byte +0xc), IconXformQuery (SimQuery+TMat3F+Point3F, query 0x401),
IconTypeQuery (query 0x493), MapIcon (typed copy of HudMapIcon). All GUESS 0.2.

Lab proposals: none.

```records
class_run
  file: simGuiHudBase (HudMapView, third pass)
  retail_range: 0x50c378-0x50fa00
  runs: wf_hudbase_a 2026-12-03
  written: 1
  exact_swapped: 0
  exact_waiting: 0
  functional: 0
  diff: 1
  left: 0x50dce8, 0x50e41c, 0x50fe6c (not worked); thunks and ctor C30
  report: recon/notes/reports/wf_hudbase_a_2026-12-03.md
log
  session: 153rd wf_hudbase_a
  text: 0x50d438 fillIcon drafted at 60.4% strict (90.1% -S, try_func.py); the missing piece is retail's second `lea edi,[icon+0x10]` copy source; draft in recon/program/tools_wf_hudbase_a/
```
