# bf_hudbase_b 2026-12-03 (161st run, HudMapView 0x50ff94-0x512b64)

Files: recon/program/code/simGuiHudBase_vd_p.h (new private header: hudHover_p.h copy with Resource<GFXBitmapArray> iconBma[12] at 0x1d0-0x1fc, arrowBma 0x200, time20c at 0x20c, decls rebuildIcons 0x50e8ec and centerInParent), simGuiHudBase_vd1.cpp, _vd2.cpp, _vd3.cpp.

| address | name (guess) | size | verdict |
| 0x51157c | HudMapView::onAdd (0.4) | 2488 | EXACT 100% (try_func.py strict); PREFLIGHT PASS |
| 0x511f34 | HudMapView::onWake (0.4) | 232 | EXACT 100% (try_func.py), part vd2 |
| 0x51201c | HudMapView::onRemove | 92 | EXACT 100% (vd2) |
| 0x512078 | HudMapView::resetView | 103 | EXACT 100% (vd2) |
| 0x5120e0 | HudMapView::getMouseCursorTag | 174 | EXACT 100% (vd2) |
| 0x51137c | drawIcon (free fn, 0.2) | 512 | DIFF 43.8% (try_func.py strict), draft vd3 |
NOT WORKED: 0x50ff94 onPreRender, 0x5101bc onRender, 0x5102fc, 0x510840, 0x510df4, 0x510fb8, 0x5112b4, 0x5121bc, 0x5125d8, 0x512a88.

vd2 PREFLIGHT FAIL (reason outside it): its data [0x6dd990,0x6dda28) overlaps the widened data [0x6dda24,0x6ddb24) of the swapped simGuiHudBase_ri3 (line `... 512460 6dda27`); the dword widening of the two parts collide on 0x6dda24-0x6dda27 (last string "$Gui::MapViewPosY" ends 0x6dda27). Needs the lead: re-place ri3 data at 6dda28 or accept both. vd2 includes console.h (Vector<const char*> communals to pin).

Compiler notes: onAdd's 13 unrolled loads need one shared `int i;` declared at function top (per-loop `int i` gives 47% with a register-pressure spill; shared i gives 100%); Resource assignment, extent.set/position.set inline with stack temps as retail. getMouseCursorTag needs the case order 0,2,3,6,5,4,default and a nested switch on selIcon->kind. resetView needs `mapCenter = icons[i].pos;`.
drawIcon (vd3): retail copies icon->screen into a Point2I local before the bitmap test, bitmap branch falls through, builds the rect in a Point2I temp then `+=` ox/oy; frame 0x54 vs mine 0x44. Not at the stop rule (one round).

Requests: (1) lead: ri3/vd2 data overlap above; pin Vector<const char*> communals for vd2. (2) 0x512190 etc unchanged.
Lab proposals: none.

```records
class_run
  file: simGuiHudBase_vd1-3
  retail_range: 0x50ff94-0x512b64
  runs: 1
  written: 6
  exact_swapped: 1
  exact_waiting: 4
  functional: 0
  diff: 1
  left: 10 functions not worked (0x50ff94-0x5112b4 block except 0x51137c, 0x5121bc, 0x5125d8, 0x512a88)
  report: recon/notes/reports/bf_hudbase_b_2026-12-03.md
```
