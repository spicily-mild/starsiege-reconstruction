# wa_navigation 2026-12-03 (Navigation 0x484464-0x48818c)
No function exact; no swaps lines. Stopped at the rule (2 rounds each).
- 0x484464 worldToCell (guess 0.4): 91.8% (try_func.py strict); only difference: retail keeps cy in ebp (push/pop ebp) before the store. Tried inline helper (69%), Point2I temp (worse), int ix/iy locals (55%).
- 0x4844b4 NavOpenList::push (0.5): draft 78% region; retail keeps idx spilled [ebp-8] and node pointer in esi (j in ecx, no spill); variants with j removed 49-61%. Original draft kept.
- 0x4845a4 NavOpenList::sift (0.5): 60.9% strict, 93.5% (try_func -S); fixed branch direction (`f[l] >= f[i]`), remaining: small/l swapped between ebx/esi (retail small=ebx, l=esi); decl order, ternary, init-then-assign variants no change. Permuter started, did not finish in time. Best text: recon/program/tools_wa_navigation/x1_sift_best.txt
- 0x485e14 addLink (0.4): 69.8% strict; retail does not spill `this` (eax), frame 0x34 vs 0x38; cellOf(this,cell) 62.6%; cast on link->cell no effect.
- 0x486818 removeNode (0.4): 93.1% (try_func strict) with the existing draft; differences: c2/c3 temp construction order (retail builds ny at [esp+0x10], c2.x then reads ny back; c3 via a temp copy); manual c2.x/c2.y assignment worse (80.5%).
- Not reached: search, expandNode, expandCell, build, makeNoise, placeAtDropPoint, addNode (b_navigation).
Lab proposals: none
```records
class_run:
  file: recon/program/code/navigation.cpp
  retail_range: 0x484464-0x48818c
  runs: 1
  written: 5
  exact_swapped: 0
  exact_waiting: 0
  functional: 0
  diff: 5
  left: 22
  report: recon/notes/reports/wa_navigation_2026-12-03.md
```
