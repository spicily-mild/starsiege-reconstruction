# hercplugin4 (2026-12-01): HercPlugin order stretch 0x4a9b58-0x4abbe0

Bounds: free stretch between chatHelpers_4a9ae4 (ends 0x4a9b58) and vehicleOrders_p1 (starts 0x4abbe0). Data 0x6c924c (17-entry order name table)
to 0x6c93cf ("Att%i" belongs to the next file). Header literals ".dtb .dtf .sae .bay" sit inside the data (0x6c92d4): includes grdBlock.h, grdFile.h, vehicle_p.h, BayesNet.h in that order.

Files: recon/program/code/hercPlugin2.cpp (all three functions, draft), hercPlugin2_p1.cpp (the two exact functions, the swappable part), tools_hercplugin4/.

| addr | name (guess) | verdict |
|---|---|---|
| 0x4a9b58 | orderFromName (0.4) | EXACT (port_file) |
| 0x4a9b8c | findSquadMateVehicle (carried 0.5) | EXACT |
| 0x4a9c2c | parseOrder (carried 0.8), 8116 B | DIFF: compiled 8217 B, 74% (funcdiff --slots), prologue and Clear case identical, first difference in Attack (0x4aa1dc) |

Part 1 swaps line: `recon/program/code/hercPlugin2_p1.cpp 4a9b58 6c924c` (mid-dword end: "0" at 0x6c9393 is parseOrder's literal, MIDDW device borrows it; swap_preflight PASS).
Gate: 2 runs. Run 2: only simGuiBulletSimpleText (3 B of data at 0x6ccfac, not my file) fails; hercPlugin2_p1 clean in relink_triage.

Compiler notes for parseOrder (what was learned):
- the order event posts are inline helpers whose arguments Borland copies to locals in DECLARATION order flag, obj, order, id, param (frame offsets of the copies show it);
  the flag param must be `bool` (a `char` param normalised by setne when stored into the bool field) -> parseOrder(CMDConsole*, int, const char**, bool). hercPlugin_p3.cpp declares `int flag` (mangled name differs: request below).
- group casts are SimSet (typeid 0x4024d0), leader cast Vehicle (0x40764c); reverse member loops are `for (p = set->end()-1; p != set->begin()-1; p--)`.
- group test first: `if (grp) {loop; return;} single;`. Attack tests flag first (squad form), then victim != 0.
- in-loop posts also use the helpers (no direct inline events).
Open in parseOrder: Attack no-victim attackers branch (retail copies flag/obj/order/id: four locals at -0x41/-0x48/-0x4c/-0x50; mine keeps registers), then Guard, Formation, Rotation,
Speed, Height, FlyThrough, Retreat, flags block not yet compared (frame 0x81c vs 0x800). Best state: hercPlugin2.cpp (copy tools_hercplugin4/hercPlugin2_final.txt).

Requests: (1) hercPlugin_p3.cpp: parseOrder declared `int flag`, retail wants `bool` (and its name HercPlugin::parseOrder is a free function there); (2) vehicle_p.h/vehicleOrders.h IssueOrderEvent are two copies.
Lab proposals: none.

```records
class_run
  file: hercPlugin2.cpp
  retail_range: 0x4a9b58-0x4abbe0
  runs: 1
  written: 3
  exact_swapped: 2
  exact_waiting: 0
  functional: 0
  diff: 1
  left: parseOrder 0x4a9c2c
  report: recon/notes/reports/hercplugin4_2026-12-01.md
```
