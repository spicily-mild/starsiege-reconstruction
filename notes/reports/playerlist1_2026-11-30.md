# playerlist1: SimGui::GuiPlayerList + GuiPlayerScrollList::onWake, 2026-11-30 (sonnet, ~45 requests)

## Bounds and evidence
File = retail 0x4e43a4-0x4e4a64. 0x4e43a4 (348 B, no export symbol) is the qsort comparator: sort() 0x4e47d0 pushes `&LAB_004e43a4`, no other caller, it reads the
statics 0x6d7dac/b0/b4 that sort() writes; the helper set 0x4e42b0-0x4e43a4 closes GuiAddrList. Data 0x6d7dac (three statics) .. 0x6d7ff0 (".sae .dtb .dtf", literals,
type descriptor, vtable 0x6d7e80, Responder vtable); ten Responder thunks 0x4e4a14-0x4e4a5c close it; 0x4e4a64 = GuiServerList comparator.
Layout (guiPlayerList_p.h): GuiFancyList + 0x360 `GameInfo *info` (ESCSDelegate::GameInfo, esCSDelegate.h; rows = info->players, PlayerInfo 0x1c B: name, team +0x17, vehicle +0x18).
onAdd ends with setInfo(findObject(0x281) + 0x98) (the join screen object's embedded GameInfo; raw +0x98 on a SimObject cast, comment in code). Slot 43 (0x4e4820) is Control::onPreRender.
The twin job06 "GFXCDSSurface::GFXCDSSurface" at 0x4e4500 is a wrong guess (it is the GuiPlayerList ctor); no swaps line existed for it.

## Functions (names GUESSES 0.3 except overrides)
| addr | name | verdict |
|---|---|---|
| 0x4e43a4 | comparePlayers (qsort callback; columns 0 name, 1 team, 2 vehicle name) | DIFF stop rule, 98.0% -s: retail reloads b->team (`mov cl,[edi+0x17]`) before `cmp al,cl/setb`; 5 spellings + permuter (timed out, 600 s) |
| 0x4e4500 | GuiPlayerList ctor | EXACT, swapped (p1) |
| 0x4e4578 | onAdd | EXACT, swapped; `int col` incremented after each id store (col++ ; numColumns = col) |
| 0x4e47a4 | setInfo | EXACT, swapped |
| 0x4e47d0 | sort (slot 66) | EXACT, swapped |
| 0x4e4820 | onPreRender (slot 43) | EXACT, swapped |
| 0x4e4824 | onRenderCell (slot 72) | EXACT, swapped; `bool draw=true; text=0; xOffset=0` locals, info->players[row] re-evaluated each use, `team > 0 && team <= 8` |
| 0x4e49c4 | GuiPlayerScrollList::onWake | EXACT, swapped (77 B + padding) |
Ctor, thunks and vtable are in p1 because every vtable override of this class is exact (no waiting on the comparator, which is not a vtable member).

## Gate
Preflight PASS (`simGuiPlayerList_p1.cpp 4e4500 6d7dac`, DATA must be given: placement is ambiguous otherwise). `tools/check_state --full` (SS_WORK=work/playerlist1): ALL CHECKS PASSED (1050 files).
name_conflicts: 0 UNRESOLVED-AFTER-SWAP.
Why the comparator is not a part: it is first in the file and not exact. A part cannot start at 0x4e4578 (the ctor's literal "$client::GFLPlayerList" lies before onAdd's, data differs).
Because the comparator is not in the relink, p1 calls it as external `comparePlayers`; it resolves (retail bytes stay). Once exact, make it a part p0 at 0x4e43a4 (no data: remove statics' ownership is NOT needed, they stay in p1).

## Swaps lines
```
recon/program/code/simGuiPlayerList_p1.cpp 4e4500 6d7dac
```
No twin line to remove. `work/playerlist1/swaps.txt` = tools/swaps.txt + this line.

## Files
recon/program/code/simGuiPlayerList.cpp (whole draft, comparator `static` in p1's extern form non-static there), simGuiPlayerList_p1.cpp, recon/include/guiPlayerList_p.h (declares SIVehDef/findVehicleDefinition/getTeamName locally: guiServerInfo.h cannot be included beside PlayerManager.h), recon/program/tools_playerlist1/tryteam.sh. No shared header touched. Includes console.h: `Vector<const char*>` communals possible, lead pins.

## Lab proposals
none

```records
class_run:
  file: recon/program/code/simGuiPlayerList.cpp
  retail_range: 0x4e43a4-0x4e4a64
  runs: 1
  written: 8
  exact_swapped: 7
  exact_waiting: 0
  functional: 0
  diff: 1
  left: comparePlayers 0x4e43a4 (98.0%, extra reload of b->team before the team compare)
  report: recon/notes/reports/playerlist1_2026-11-30.md
quirk:
  text: a column index kept in a local that is incremented after each column's id store (col++; numColumns = col) reproduces retail's esi counter and the late mov of numColumns; a struct-array element re-evaluated for each use (players[row].team in the test and the call) reproduces the dead index recomputations
  files: recon/program/code/simGuiPlayerList.cpp
```
