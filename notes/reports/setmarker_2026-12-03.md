# setMarker (0x4ebc54), 2026-12-03

The brief's "5,184 B" is the range 0x4ebc54-0x4ed094 (setMarker + onPreRender-adjacent functions + drawBox). setMarker itself is 280 B
(Ghidra: 0x4ebc54-0x4ebd6c). The existing function in simGuiShapeView.cpp (line 237) already has its full body:
try_func.py: SAME-SHAPE 100.0% (280 B, 87 insns), also with -S. Strict % printed by try_func is 100.0%.
Nothing to write; draft = unchanged copy: recon/program/code/simGuiShapeView_setMarker.draft.cpp.
Needed: nothing; the "stub" label in the brief was wrong (the function was ported by b_shapeview).

```records
log
  session: setmarker 2026-12-03
  text: setMarker 0x4ebc54 is 280 B not 5184 B (range included neighbours); existing body is SAME-SHAPE 100.0% (try_func.py), nothing to write
```
