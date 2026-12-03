# wd_navigation 2026-12-03 (Navigation 0x484464-0x48818c), 4th pass

No part written: no function reached EXACT. Work copy: work/wd_navigation/code/nav.cpp (copy of navigation.cpp).

| function | verdict |
|---|---|
| 0x487df0 placeAtDropPoint (guess 0.3), 916 B | DIFF 96.1% (try_func.py strict; was 45.1%): ours 916 B / 233 insns = retail. Only difference: (last+1) is `mov eax,edi; inc eax` in retail, `inc edi; mov eax,edi` ours. Text: recon/program/tools_wd_navigation/placeAtDropPoint_best.txt |
| 0x4845a4 NavOpenList::sift (0.5), 127 B | DIFF 63.0% strict (95.7% -S, not identical): retail shape `l<=count && f[l]<f[i] ? l : i` adopted; registers l=esi/small=ebx still swapped (4 declaration/ternary spellings, no change). Stop rule. |
| 0x485e14 addLink (0.4) | DIFF, not improved (`link->cell = int` 66.1% vs 69.8%: reverted idea). Retail: `this` not spilled, a local reference/pointer to sp->pos at [ebp-0x14]. |
| 0x487380 makeNoise (0.3) | DIFF 19.2%: draft 1104 B vs retail 1629 B (539 insns); the draft is a different algorithm shape. Not reworked. |
| search, expandCell, build, addNode, removeNode, expandNode | NOT WORKED here (earlier reports / stop rule / out of calls) |

Findings for placeAtDropPoint (all from retail disassembly):
- parameter 2 is `SimSet *` (dynamic_cast source type 0x4024d0 = SimSet; XT-MISMATCH gone).
- `if (dp) { int last = dp->lastIndex; start = last; if (start >= dp->size()) start = 0; dp->lastIndex = (++last) % dp->size(); } else start = GetTickCount() % group->size();` (dp branch first; start lives at [esp+4]).
- `TMat3F best; best.identity();` (retail builds the identity).
- the list is a `SimCollisionInfo` (ctor 0x58429c, dtor = Vector dtor 0x42e8b8 on member +0x10), not a SimCollisionInfoList; findLOS(cq, &info, Normal).
- heights: `float up = shape->up; float hi = up; up -= shape->down; hi += shape->down;` then pz+hi > sz && pz+up < sz -> pz = (sz-up)+0.01.
- box: `fMin = p; fMin.z += 200; fMax = p; fMax.z -= 100;` (constants 0x48817c = 200.0, 0x488180 = 100.0, not 0.0), then id = 0, mask = 0x1c200.
- loop: `if (findLOS) { i = (i+1)%n; if (i == start) { best = tmat; break; } } else { best = tmat; break; }`; `if (dropPoint->processQuery(&query)) {}` keeps the `test al,al`; Point2F pos built, then copied (`Point2F pos = pos0`).

Requests to the lead:
- navigation.h:207 `bool placeAtDropPoint(NavDropTarget *obj, SimGroup *group, SimManager *mgr);` -> `SimSet *group` (mangled name changes to ...p6SimSet...; caller check needed).
- two older header requests (NavCostFn argument order, cellOf helper) not tested (no calls left).
- placeAtDropPoint comment in navigation.cpp: the 'box.fMax.z - 0.0' is 100.0 (0x488180).

Lab proposals: none.

```records
class_run:
  file: navigation.cpp
  retail_range: 0x484464-0x48818c
  runs: 4
  written: 0
  exact_swapped: 0
  exact_waiting: 0
  functional: 0
  diff: 4
  left: 6
  report: recon/notes/reports/wd_navigation_2026-12-03.md
header_request:
  header: recon/include/navigation.h
  change: line 207 placeAtDropPoint second parameter SimGroup * -> SimSet *
  evidence: retail 0x487e16 pushes type descriptor 0x4024d0 (SimSet) for the dynamic_cast source; funcdiff XT-MISMATCH
```
