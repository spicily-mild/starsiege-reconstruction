# adminplayerl run, 2026-12-01 (SimGui::GuiAdminPlayerList, SimGui::GuiAdminController)

## Bounds and evidence
File 0x506888-0x506d40 (names a GUESS: simGuiAdminPlayerList). Before it: 0x506858 GuiShutDownNotifyController::processEvent (slot 8 of another class, not written).
After it: helperSet_506d40.cpp. Data: 0x6dbc77-0x6dbcb4 (three console variable names), vtables as communals 0x6dbcc0 / 0x6dbde8.
The ten thunks 0x506ce8-0x506d38: 0x506ce8 is the controller's onMessage thunk (in part 1); 0x506cf0-0x506d38 are the Responder thunks of the
GuiAdminPlayerList vtable (0x6dbf00, base GuiTextList / ActiveCtrl functions): the head object (ctor 0x506888) emits them, so they cannot be a part
with the controller code.

## Functions (all names GUESSES 0.3 except vtable overrides; layout in recon/include/guiAdminPlayerList_p.h)
- 0x506888 GuiAdminPlayerList ctor: exact (in head, not swappable: C30)
- 0x5068ac onWake: DIFF 97.4% (port_file.py); funcdiff -S 100% (registers only: vptr temp of the dynamic_cast is edx in retail, eax here); permuter 1 run + 4 variants no change -> functional
- 0x506920 addPlayer, 0x5069b0 getSelectedPlayer, 0x5069d0 selectPlayer, 0x506a08 removePlayer, 0x506a74 refreshPlayer, 0x506aac findPlayer: exact
- 0x506ae0 GuiAdminController ctor, 0x506b04 updateButtons, 0x506bb4 onPreRender, 0x506bbc onWake, 0x506bf8 onMessage, 0x506c94 playerAdded, 0x506cb0 playerRemoved, 0x506ccc playerChanged, thunk 0x506ce8: exact
- thunks 0x506cf0-0x506d38 (9): exact in the head object (compiled there), not swappable apart.
Compiler notes: `id != (int) manager->getId()` gives the retail `cmp edx,ecx` operand order (without the cast `cmp ecx,edx`); a switch with two cases
gives the `add eax,-0x1fe98 / sub eax,2 / jb` range test; if/else with `r = 0` in both arms gives the duplicated `xor eax,eax`; the nested
`dynamic_cast<>(...)->findClient(id)->name` inline expression and `PlayerRep *r` local give the lea.

## Gate
Not run: part p1 passes swap_preflight (14 of 14 exact, data equal) but name_conflicts reports UNRESOLVED-AFTER-SWAP for 0x506c94, 0x506cb0, 0x506ccc:
waitRoomDelegate_p5.cpp calls them as @SimGui@PageC_g@m506c94$qqri (stand-in class PageC_g, waitRoomDelegate_p.h:176). The relink would fail until that
stand-in is replaced by SimGui::GuiAdminController (playerAdded 0x506c94, playerRemoved 0x506cb0, playerChanged 0x506ccc; ctrl is the admin controller).

## Files
recon/include/guiAdminPlayerList_p.h, recon/program/code/simGuiAdminPlayerList.cpp (head: ctor + onWake), simGuiAdminPlayerList_p1.cpp (0x506920-0x506cf0),
recon/program/tools_adminplayerl/base*.txt (saved states).

## Lab proposals
none

```records
class_run
  file: simGuiAdminPlayerList
  retail_range: 0x506888-0x506d40
  runs: 1
  written: 16
  exact_swapped: 0
  exact_waiting: 14
  functional: 1
  diff: 0
  left: 0
  report: recon/notes/reports/adminplayerl_2026-12-01.md
header_request
  header: recon/include/waitRoomDelegate_p.h
  change: replace PageC_g m506ccc/m506c94/m506cb0 (line 176) by calls on SimGui::GuiAdminController (guiAdminPlayerList_p.h) playerChanged/playerAdded/playerRemoved
  evidence: name_conflicts UNRESOLVED-AFTER-SWAP 0x506c94/0x506cb0/0x506ccc; retail 0x506c94 body is GuiAdminController (this+0x1ac list)
```
