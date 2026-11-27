# missionbr2 class run, 2026-11-27 (retail 1.000, 0x552f78-0x553650)

Reconstructions only; every name is a guess (0.2-0.3) as in missionBrief_p1.

## Bounds and evidence
- Part 2 of the mission-brief file starts at 0x552f78 where p1 ends. Contents: reporterAddA/B (0x552f78, 0x552fd0; only called by Reporter::report), Reporter::report 0x55302c, Reporter::reset 0x5531f0, static ctor/dtor 0x5531fc/0x553254 (compiler-made, build 0x74c10c/11c/12c/13c(+14c)/15c), then communals: Vector<ReportCount> dtor/ctor/resize 0x5532b0/e0/fc, Vector<DropPoint*> 0x553394/c4/e0, Vector<MissionBriefObjective*> 0x553478/a8/c4 (0x5534c4 = 152 B resize, not 396: the brief's size ran to the file end), then six inline communals 0x55355c-0x553650 (float getters / Timer wrappers, not referenced from code or from any vtable dword in the exe; owner class unknown). 0x553650 is SaveGame_p1's head (makeFileName).
- Part range proven: _TEXT 0x552f78 (823 B, to 0x5532af). The communals from 0x5532b0 on are not part of any object's _TEXT (Vector instances: the lead's communal pins; Vector<StringTableEntry> 0x423400 is already pinned).

## Functions
| addr | guessed name | verdict |
|---|---|---|
| 0x552f78 | reporterAddA (static, list A of Reporter; 0.2) | exact (in part) |
| 0x552fd0 | reporterAddB (listB at +0x10; 0.2) | exact |
| 0x55302c | Reporter::report(SimManager*, victimId, SimObject*) | EXACT 100% |
| 0x5531f0 | Reporter::reset | EXACT |
| 0x5531fc / 0x553254 | static ctor / dtor of the 0x74c10c.. globals | EXACT (compiler-made) |
| 0x5532b0-0x5534c4 | Vector<ReportCount/DropPoint*/MissionBriefObjective*> dtor/ctor/resize | not in the part: communals (pins) |
| 0x55355c-0x553650 | six inline communals | not written: no owner found |

## Compiler notes
- The retail element temp of reporterAddA/B (`mov eax,edx; mov [esp],eax`) needs an inline constructor on the element: ReportCount (missionBrief_p.h) has none, so a derived temporary `ReportCountMk(int,int)` in the .cpp gives identical bytes. HEADER REQUEST: `ReportCount(int i, int c)` in recon/include/missionBrief_p.h would replace it (tested: identical bytes).
- `obj->getType() & mask` (BitSet32 by value, `lea eax,[esi+0x48]; mov edx,[eax]; test dh,..; mov [ebp-N],edx`), not `type & mask`.
- report loop is `i <= 3` over current[1..3]; a 'hostile' inline (vehicle_m3.h isHostile) with spilled args; `ss` StaticShape local gives the [ebp-0x20] copy.
- Aggregate init `ReportCount rc = {id,1}` emits a data constant copy: avoid.
- Explicit instantiation `template bool Vector<T>::resize(int)` does not compile in BCC 5.02; an uncalled inline function does not instantiate it either.
- includes: console.h via datRegistry_p.h: Vector<StringTableEntry> communals (0x423400 set) are emitted; already pinned.

## Evidence for the data views (missionBrief_p2.h)
gSaveGame (0x74c16c): campaign +0x190 (retail 0x74c2fc), current[4] +0x160 (0x74c2d0 = current[1]), pilot +4 with counter +0x18 (0x74c188). Pilot id +0xc. 0x419414(playerTeam string, manager) -> team bit char.

## Lab proposals
none

## Files written
recon/include/missionBrief_p2.h, recon/program/code/missionBrief_p2.cpp, recon/program/tools_missionbr2/seg.py (disassemble a compiled segment range), p2_keep1.txt/p2_keep2_exp.txt (saved variants).

```records
class_run:
  file: missionBrief_p2.cpp (rest of the mission-brief file; names guesses 0.3)
  retail_range: 0x552f78-0x553650
  runs: missionbr2 2026-11-27d
  written: 5
  exact_swapped: 5
  exact_waiting: 0
  functional: 0
  diff: 0
  left: communals 0x5532b0-0x553650 (Vector instances, six inline communals of unknown owner)
  report: recon/notes/reports/missionbr2_2026-11-27d.md
quirk:
  text: an element temp built through a register needs an inline ctor on the element type; a derived temp with a ctor matches when the base struct has none
  files: recon/program/code/missionBrief_p2.cpp
```
