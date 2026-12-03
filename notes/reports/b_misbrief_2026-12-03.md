# b_misbrief: buildLists 0x4fd294 (simGuiMisBriefController.cpp)
Result: no match; DIFF 60.4% (try_func.py), unchanged. Stop rule reached (2 rounds, first difference not moved).
Round 1: loop counters declared outside the loops (vA): 60.4%, identical first hunk (frame 0x58 vs 0x70, `this` spilled, no ebp).
Round 2: getMinYExtent results through a named local (vB 60.0%; vC, also on the desc rows, 59.7%): frame grows (0x60) toward retail 0x70
but this/list/i are still not in esi/ebp/edi (retail: this=esi, list=ebp, i=edi, pane at [esp], first at [esp+4]).
Left: inline getMinYExtent temps (retail stack temps) and register allocation. Not functional-verified.
Files: work/b_misbrief/vA.cpp vB.cpp vC.cpp (not backed up, no better than original).

```records
log
  session: b_misbrief 2026-12-03
  text: buildLists 0x4fd294 two more rounds (loop counters hoisted; getMinYExtent via named locals): still 60%, frame 0x58->0x60 vs 0x70, this still spilled. Stop rule.
```
