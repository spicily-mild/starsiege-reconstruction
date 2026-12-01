# playerinfoctrl run, 2026-11-30: SimGui::GuiPlayerInfoController, retail 0x4ee184-0x4ee888

Gate: `ALL CHECKS PASSED` (tools/check_state --full, SS_WORK=work/playerinfoctrl, swaps = tools/swaps.txt + the two lines below).

## Bounds and evidence
File starts at the ctor 0x4ee184 (vtable user); ends at the 0x4ee880 Responder thunk (add eax,-0x6c; jmp slot 51 0x4ee510), then
helperSet_4ee888.cpp (in the relink) and the GuiVehCustController ctor 0x4ee97c. Data: header literals ".dtb .dtf .sae" at 0x6d8da4 (C38,
includes grdBlock.h, grdFile.h, simAction.h in that order), then literals from 0x6d8db3 to the vtable 0x6d8f7c, Responder vtable 0x6d9054.
Sources: sources.py showed no Tribes, fork or June 1999 name. Reused: GuiComboBox/GuiComboTextList (guiCombo_p.h), GuiTextEdit
(guiTextEdit_p.h, +0x454 loseFocusMessage), PlayerManager.h (PlayerRep name +4, squad +0x64, team +0xa4), StreamClientView
(actionCoordinator.h, object 0x27c), teamPlay/allowedTeams (PlayerManager.cpp), sub_419414/sub_4194c4/getTeamName.

## Functions (names GUESSES 0.3-0.4 except vtable overrides)
| addr | name | verdict |
|---|---|---|
| 4ee184 | ctor (dirty +0x1ac, +0x1ad, pending +0x1ae) | EXACT, waits (C30: emits vtable) |
| 4ee1b4 onAdd, 4ee1cc onRemove, 4ee1e0 onWake | | EXACT, p1 |
| 4ee214 exportPrefs, 4ee250 storeFields, 4ee2f0 fillTeamCombo | | EXACT, p1 |
| 4ee3c0 loadFields | DIFF 98.0% (-s): retail loads `mov eax,[esi+0x44]` before `mov edx,0x1fc77` in the two default-name branches; mine edx first. Tried: temp local, statement order, hoisting; permuter started, killed by me (no result) |
| 4ee510 onMessage (slot 51) | EXACT, p2 |
| 4ee5a4 applyPending, 4ee5d4 onPreRender, 4ee5d8 getInfo, 4ee64c inspectRead, 4ee654 inspectWrite, 4ee65c checkName | EXACT, p2 |
| 4ee6b4 setEditable | DIFF 51.8%: retail passes `(locked==0)` in edx to Control::setUpdate (0x5baf8c, which ignores it) and keeps the char parameter on the stack. Our Control::setUpdate() has no parameter; needs a header change (request, not made) |
| 4ee74c selectPlayer | DIFF 65.7%: retail reads `manager` twice (compare, then cached in ebp for findObject/getTeamName), `this` in esi, pm in ebx; mine caches earlier and keeps this in ebx. Tried getId order, temp manager local, early return. XT check clean (PlayerManager dynamic_cast ok) |
| 4ee880 | Responder thunk | NOT WRITTEN (thunk emitted with the vtable) |

Note: Ghidra labels slot 11 "inspectRead" calling Control::inspectWrite; retail 0x4ee64c calls Control::inspectRead (0x5b9f58): fixed after the first relink failed (4 bytes).
New function starts: none. UNRESOLVED-AFTER-SWAP callers: none (name_conflicts not run separately; check passed).

## Swaps lines (work/playerinfoctrl/swaps.txt holds exactly these appended to tools/swaps.txt)
```
recon/program/code/simGuiPlayerInfoController_p1.cpp 4ee1b4 6d8da4
recon/program/code/simGuiPlayerInfoController_p2.cpp 4ee510 6d8e5c
```
Counts: written 17 of 18 / EXACT 14 (13 swapped, ctor waits) / functional 0 / DIFF 3 / not written 1 (thunk).
Blocker of the largest unswapped run: the three DIFFs prevent the whole class (ctor + vtable + thunk) from going in; the ctor waits (C30).
Files: recon/include/simGuiPlayerInfoController_p.h, recon/program/code/simGuiPlayerInfoController.cpp (whole draft), _p1.cpp, _p2.cpp,
recon/program/tools_playerinfoctrl/ (run.sh, v1.txt, v2.txt).
Header change request (headers): Control::setUpdate with an ignored bool parameter? Only if retail evidence elsewhere shows more such calls (0x4ee6b4 passes one in edx).

## Lab proposals
none

```records
class_run
  file: simGuiPlayerInfoController.cpp
  retail_range: 0x4ee184-0x4ee888
  runs: 1
  written: 17
  exact_swapped: 13
  exact_waiting: 1
  functional: 0
  diff: 3
  left: 0x4ee880 thunk, loadFields 0x4ee3c0, setEditable 0x4ee6b4, selectPlayer 0x4ee74c
  report: recon/notes/reports/playerinfoctrl_2026-11-30.md
log
  session: playerinfoctrl 2026-11-30
  text: GuiPlayerInfoController 17 of 18 functions drafted, 13 exact in two parts; Ghidra's inspectRead/inspectWrite labels are swapped against the callee names (0x4ee64c calls Control::inspectRead)
```
