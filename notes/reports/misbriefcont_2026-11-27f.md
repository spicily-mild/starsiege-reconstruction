# misbriefcont 2026-11-27f: SimGui::GuiMisBriefController (retail 0x4fce94-0x4fe113)

Files: recon/include/guiMisBriefController_p.h (new), recon/program/code/simGuiMisBriefController.cpp (whole-file draft), _p1/_p2/_p3.cpp (parts, cut by
recon/program/tools_misbriefcont/mkparts.py), tools_misbriefcont/hdr_edit*.py (retry loop for header writes while check_state runs).

## Bounds (evidence)
ONE 1999 file, code 0x4fce94-0x4fe113, data 0x6da7cc-0x6dab7f. 0x4fcc24-0x4fcd98 are GuiFireChainController's write/read/thunks (its vtable slots); 0x4fcd98 (252 B) is its last
Responder thunk plus the 244 B Axis/Timer helper block 0x4fcda0-0x4fce93 that ENDS that file (same as guiServerInfo files A/B). 0x4fce94 is the first user of vtable 0x6daa64. The file ends with the
Responder thunk 0x4fe10c; 0x4fe114 is guiScoreList's compare callback. No Vector instance, no end helper block. Data: two local-array initialisers (256 B + 1 B each, rep movsd in 0x4fda7c) at 0x6da7cc /
0x6da8cd, ".sae .dtb .dtf" 0x6da9ce, literals 0x6da9dd-0x6daa55 (no string merging: "" appears once per use), type descriptor ptr 0x6daa5c, vtable 0x6daa64, Responder vtable 0x6dab3c-0x6dab7f.

## Functions (names GUESSES 0.3 except vtable overrides; tags are retail resource ids from tables/tag_refs_retail.csv)
| addr | name | verdict | note |
| 0x4fce94 | ctor | EXACT | C30: not in a part (emits vtable + thunks) |
| 0x4fceb8 onAdd, 0x4fced0 onRemove, 0x4fcf18 setVisible, 0x4fcfa0 onWake, 0x4fcfd4 fillTexts | EXACT | part p1 |
| 0x4fd294 buildLists (2024 B) | DIFF 60% | stop rule not reached for permuter; frame 0x70 vs 0x58: retail keeps this/list/i in esi/ebp/edi, mine spills this and pane. Layout of the drop-point block and the GuiTextWrap inline getMinYExtent copies (iStack_18/14 are stack temps in retail) is probably different in source. Best state in simGuiMisBriefController.cpp. |
| 0x4fda7c startBriefing | EXACT | in the draft only, not in a part (its data run 0x6da7cc-0x6daa12 is not contiguous: onWake's/buildLists' literals lie between) |
| 0x4fdc0c stopBriefing, 0x4fdd10 showObjective | EXACT | part p2 |
| 0x4fdd70 onMessage | DIFF (register only) | switch layout and all calls right; retail keeps sender in edx, mine saves it in edi (4 uses). Tried: if-chain, switch, case order. funcdiff -S not identical. |
| 0x4fde78 selectDropPoint, 0x4fded8 focusDropPoint, 0x4fdf68 write, 0x4fe04c read | EXACT | part p3 |
| 0x4fe10c | thunk | compiler output |

Counts: written 15 / exact 13 / functional 0 / DIFF 2 / unwritten 0.

## Compiler notes
- StreamIO::write(Int32) is an inline taking its argument by value: ten dummy writes of one named local `Int32 zero = 0` give retail's "xor esi,esi" register zero; `write(0)` or a fresh local each do not.
- A `strlen` result in a signed int: `if (file[0]) { int len = strlen(file); if (len > 4) ...}` matches (a `&&` chain gives an unsigned jbe and a register variable).
- `Control *c` reused for 0x22f00/0x22f02/0x22f03 gives retail's ebp register variable in stopBriefing.
- SimTagDictionary::getString(tag) (one argument), not (manager, tag): retail loads only eax.
- formatControlString(text, width, false, true) (the pushes are in that order).

## Workarounds / requests
1. `Control::tag` is protected in recon/include/simGuiCtrl.h but retail stores it with one `mov [obj+0x1b8], imm` from this class: `TagAccess::set` (a derived struct naming the protected member) in the private header. Request to headers: make Control::tag accessible, then drop TagAccess. (workaround row W-new, may mean: the 1999 header had tag public/protected-with-friend.)
2. Stand-ins in the private header: GuiTextFormat (RTTI 0x4c2c48), GuiTextWrap (0x4c94a8, +0x214 bool, +0x218 int, ctor 0x4ff88c, virtual slot 52 onAction GUESS), GuiBitmapCtrl (0x4be44c, setBitmap(const char*) 0x4be240); BriefSave/BriefCampaign light views of gSaveGame (SaveGame.h cannot be included next to missionBrief_p.h: DatEntry/Pilot/Campaign redeclared). shellMusicDuck(bool) = 0x55ad70 (GUESS name, in ShellMusic file); name_conflicts: stricmp is `@stricmp$qpxct1` here, `_stricmp` in most files (TWO-NAMES, no UNRESOLVED).
3. No shared header was edited.

## Gate
tools/check_state --full: ALL CHECKS PASSED (3rd run; first two failed on _gBriefCampaign/_gCampaignInfo and on the BitmapCtrl vs GuiBitmapCtrl callee, both fixed).
Swaps lines: p1 `4fceb8 6da9ce` (data run 0x6da9ce-0x6da9f0, mid-dword both ends), p2 `4fdc0c`, p3 `4fde78 6daa13` (data run 0x6daa13-0x6daa55).

## Not done
buildLists and onMessage at the stop of this run (call budget): no permuter run, one round of variants each. Ctor + startBriefing + vtable/thunks wait for the whole class.

## Lab proposals
none

```records
class_run
  file: simGuiMisBriefController.cpp
  retail_range: 0x4fce94-0x4fe113
  runs: 1
  written: 15
  exact_swapped: 11
  exact_waiting: 2
  functional: 0
  diff: 2
  left: buildLists 0x4fd294 (frame/register allocation), onMessage 0x4fdd70 (sender kept in edi)
  report: recon/notes/reports/misbriefcont_2026-11-27f.md
quirk
  text: StreamIO::write(Int32) inline: ten writes of one named zero local give retail's esi-held zero; write(0) does not
  files: recon/program/code/simGuiMisBriefController.cpp
```
