# wb_navigation 2026-12-03 (Navigation 0x484464-0x48818c)
No function exact; no swaps lines. Only expandNode worked (others already at stop rule per wa/b reports, rest not reached).
- 0x484edc expandNode (0.5): 58.8% -> 76.1% (try_func.py strict), 93.8% (try_func -S). Best text: recon/program/tools_wb_navigation/expandNode_best.txt.
  Findings: (1) cell pointer written as `int ci = wrap64(c.y)*0x40 + wrap64(c.x); NavCell *nc = &cells[ci];` (not cellOf(this,c)): +13%. 
  (2) the cost function pointer receives its stack args in the order (type, slope, dist, maxHeight/height, roughness/noise), i.e. the retail pointer is declared with reversed float parameters or a different convention: NavCostFn in navigation.h line 41 likely wrong (REQUEST: change typedef to float (*NavCostFn)(int, float slope, float dist, float height, float noise) and swap args in search/expandCell/expandNode callers; tested only in expandNode, +4%). 
  (3) edge loop: `int target = (other == sn->node) ? e->b : other;` matches retail's ternary through a spill slot.
  Still differs: this in esi / dir in ebx (draft has them swapped; decl-order variants worse 62-64%); loop i and prevNode spilled in retail (ebp = sp); blocks 3/4 Point2I temp-copy forms (6 spellings, all worse). Permuter run once (result not read in time).
- Not reached: search, expandCell, build, makeNoise, placeAtDropPoint. Skipped: addNode, worldToCell, push, sift, addLink, removeNode (stop rule).
Lab proposals: none
```records
class_run
  file: recon/program/code/navigation.cpp
  retail_range: 0x484464-0x48818c
  runs: 2
  written: 1
  exact_swapped: 0
  exact_waiting: 0
  functional: 0
  diff: 1
  left: 21
  report: recon/notes/reports/wb_navigation_2026-12-03.md
```
