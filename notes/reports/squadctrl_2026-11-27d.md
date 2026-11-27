# squadctrl run, 2026-11-27d: SimGui::GuiSquadController (retail 0x503780-0x5042a0)

## Bounds and evidence
File = 0x503780-0x5042a0 (text 2848 B) plus 0x50368c-0x50377f helper set (Axis/Timer set, compiler output, not written) after the static initialiser 0x50367c
(GuiVehIcon file). Start: constructor 0x503780 is the only user of vtable 0x6db760. End: Responder thunk 0x504298; GuiActionList (swapped from 0x5042a0) follows.
Data 0x6db674-0x6db87b: seven tag tables (0x6db674..0x6db6f7), ".sae" ".dtb" ".dtf" (C38, include order simAction.h, grdBlock.h, grdFile.h), 3 literal pairs,
type descriptor 0x6db754, vtable 0x6db760, Responder vtable 0x6db838. Whole part: 18 functions, all EXACT, 18/18; the gate passed.

## Functions (names GUESSES 0.2-0.4 except vtable overrides)
0x503780 ctor, 0x5037b4 onAdd, 0x5037cc onRemove, 0x5037d4 onWake (squadSize inline twice), 0x503988 countVehicles, 0x503a34 countPilots, 0x503b34 showPilotPanel,
0x503b88 showVehiclePanel, 0x503bc8 updateButtons, 0x503d40 clearSlot, 0x503d7c updatePilots, 0x503e10 updateVehicles, 0x503eb0 updateLaunch, 0x503fb4 onMessage (switch on
0x23281..0x232a7; case order = code order), 0x504244 setVisible, 0x504284 onPreRender, 0x504288 inspectRead, 0x504290 inspectWrite; the 0x504298 thunk is the compiler's.
All EXACT. Compiler notes: a `static` helper must be `inline` to be inlined; if/else branch order follows the retail code (the true branch first), and a pointer reused across
branches must be ONE function-level variable (updateLaunch) to be held in esi; locals order (countPilots: inv, p, noAuto); a cast in the `if` condition gives the CSE (updateVehicles).
The class needs DECLARE_PERSISTENT (slot 5 getClass 0x4c5a64 and slot 7 0x4cced4 are in another TU: the TaggedClass block); without it the vtable differed at slot 5.

## Stand-ins (workarounds; rows for tables/workarounds.csv requested)
guiSquadController_p.h declares minimal GuiVehIcon, GuiPilotSummaryCtrl, GuiVehicleSummaryCtrl, GuiTextWrap (the real classes are other files; guiVehIcon_p.h cannot be
included beside guiHeadAnimate_p.h because both declare RandomGen). Real names for the calls 0x503544 setVehicle, 0x50355c loadVehicle(const char*, const char*), 0x4d9cd0, 0x4daa30.
Blob call: loadVehicle((const char*)blobs[i].size, blobs[i].data): the retail argument a is the dword at +4 of the SaveGame blob entry; SaveGame.h calls it `size` (int): may mean it is a pointer.

## Files written
recon/include/guiSquadController_p.h (new), recon/program/code/simGuiSquadController.cpp. No other file touched. Swaps line in work/squadctrl/swaps.txt.

## Lab proposals
none

```records
class_run:
  file: simGuiSquadController.cpp
  retail_range: 0x503780-0x5042a0
  runs: squadctrl 2026-11-27d
  written: 18
  exact_swapped: 18
  exact_waiting: 0
  functional: 0
  diff: 0
  left: 0
  report: recon/notes/reports/squadctrl_2026-11-27d.md
workaround:
  kind: stand-in classes
  files: recon/include/guiSquadController_p.h
  what: minimal GuiVehIcon, GuiPilotSummaryCtrl, GuiVehicleSummaryCtrl, GuiTextWrap declared locally
  what_it_may_mean: RandomGen declared in two private headers prevents including guiVehIcon_p.h with guiHeadAnimate_p.h
  evidence: guiVehIcon_p.h:35 and guiHeadAnimate_p.h:35 both define class RandomGen
  resolution: move RandomGen into one shared header, then include the real headers
log:
  session: squadctrl 2026-11-27d
  text: GuiSquadController whole file 0x503780-0x5042a0 exact (18/18), gate passed
```
