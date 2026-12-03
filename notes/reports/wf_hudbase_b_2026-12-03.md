# wf_hudbase_b 2026-12-03 (HudMapView, 0x50fa00-0x5134b8, third pass)
0x5128d4 | HudMapView::write | 224 | EXACT (try_func.py strict 100%), PREFLIGHT PASS, simGuiHudBase_ri1 (zero in a named local `Int32 z=0; Int32 vN = z;` per write)
0x51279c | HudMapView::onRightMouseDragged (slot 54) | 267 | EXACT (strict), PREFLIGHT PASS, simGuiHudBase_ri2 (uses hudMapZoom_p.h for centerInParent 0x50e35c; `d = ptMouse; d -= dragStart`, `parent->extent.x > position.x+extent.x`)
0x512460 | HudMapView::issueOrder(float x, float y) (GUESS 0.2) | 372 | EXACT (strict), PREFLIGHT PASS with DATA 6dda27, simGuiHudBase_ri3; includes console.h (Vector<const char*> communals: lead pins); args x,y passed to evaluatef as (y, x)
0x512348 | selectById | 69 | DIFF at stop rule (try_func.py 73.7%, permuter 3 rounds: -S 87.7%); retail keeps the stack argument in memory (cmp ebx,[ebp+8]), ours enregisters it in esi
0x5121bc | onMouseDown slot 51 (396 B) | not written: needs hover 0x50dce8 declaration (named maskAt in hudBase_p.h, is updateHover(bool, Point2I)), inline Point2F/box math; calls issueOrder 0x512460
Drafts measured only: 0x512390 hitKind 57.8%, 0x512078 resetView 63.3%, 0x5120e0 getMouseCursorTag 52.6% (draft simGuiHudBase.cpp; earlier passes' stop rule).
NOT WORKED: 0x50fc7c-0x50fec0 (placeAllLabels etc.), 0x50ff94-0x512078 (13 functions 8700 B), 0x512b94 (1848) and its 0x5132cc-0x5134b8 template instances.
Requests: hudBase_p.h: add issueOrder(float,float) 0x512460 and centerInParent 0x50e35c (now in code/hudMapOrd_p.h / hudMapZoom_p.h copies); rename 0x50dce8 maskAt -> updateHover. ri3 needs console.h communal pins.
New private header: recon/program/code/hudMapOrd_p.h (copy of hudMapZoom_p.h plus issueOrder).
```records
class_run:
  file: simGuiHudBase
  retail_range: 0x50fa00-0x5134b8
  runs: 1
  written: 3
  exact_swapped: 0
  exact_waiting: 3
  functional: 0
  diff: 1
  left: 0x50ff94-0x512078 and 0x512b94 not worked
  report: recon/notes/reports/wf_hudbase_b_2026-12-03.md
```
