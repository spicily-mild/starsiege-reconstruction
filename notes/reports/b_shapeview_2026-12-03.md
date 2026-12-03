# b_shapeview 2026-12-03 (blocker 0x4eac30, simGuiShapeView.cpp)

Result: no change. The constructor at 0x4eac30 is already exact (356 B); it stays blocked by C30 (class vtables and Responder thunks wait for the whole class, onRender, 63 slots). 16 of 20 functions in the file are EXACT/CALLS; four differ.

Round 1 (permuter, one run per function, 3 rounds each):
- loadMarkerBitmaps 0x4eb570: retail keeps `this` and `tag` spilled to stack ([esp], [esp+4]) and reloads `this` each loop iteration. -S 89.3% (try_func.py), raw 54.7% -> 56.0% (inline_var). First difference unchanged: spill/register choice. No exact form found.
- loadShape 0x4eb630: retail has name in edi, ours in esi. -S 94.6% -> 96.2% (hoist_decl), raw 78.7% -> 79.5%. Register-only difference, likely functional (not verified with funcdiff -S).
- setMarker 0x4ebc54 (5184 B retail vs 280 B ours: a stub, not worked) and becomeFirstResponder 0x4ed8c4 (retail loads a global 0x720d08; ours a member) not touched: no time.

Stopped at 23:42 with the deadline not reached, but the per-function permuter gave nothing; setMarker is the large open item (needs a real body).

## Lab proposals
none

```records
blocker
  file: simGuiShapeView.cpp
  note: b_shapeview 2026-12-03 permuter 1 round (3 passes) on loadMarkerBitmaps and loadShape: no exact; register/spill difference only; constructor still waits for whole class (C30)
```
