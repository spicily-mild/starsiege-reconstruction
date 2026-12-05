# pertag8 (2026-12-04, agent): every vtable slot guiPersTags.cpp emits resolves to retail's address

Edited only `recon/include/guiPersTags_p.h` (+84 / -15 lines, by hand; gen3.py not run). tools/swaps.txt and check_state not touched.

## Result
- multi_resolve '@' lines: **26 before -> 1 after**. The one left is `@$xt$22%Resource$t9GFXBitmap%` (0x45b920 from the
  HudSimpleText::ResourceSet / HudMtrWeapDisplay::DispConsts descriptors, 0x45b970 from all others): excluded (another agent's item).
  Before: Resource xt; ActiveCtrl becomeFirstResponder/inspectRead/inspectWrite/loseFirstResponder/onAction/onKeyDown/onMouseDown/
  onMouseDragged/onMouseUp/read/write; Control onPreRender/onRemove/onWake/scroll_Line_V/setVisible; GuiIRCChannelListBox@3$vsn,
  GuiIRCPeopleListBox@3$vsn; Responder::onKeyRepeat; SimpleText inspectRead/inspectWrite/onRender/read/write; SimSet::onDeleteNotify.
- swap_preflight: before `PREFLIGHT FAIL (1 reason)` placement, ambiguous externals [Resource xt + 25 vtable names]; strict 120 of 120
  functions exact (10685 B). After: `PREFLIGHT FAIL (1 reason)`, ambiguous externals ['@$xt$22%Resource$t9GFXBitmap%'] only; strict
  **120 of 120 exact** (unchanged). Compile clean (no warnings in work/preflight/guiPersTags/guiPersTags.log).
- Full slot check (throwaway probe, appendix): every fixup of every `@X@3` vtable in the object, its retail target, and the retail/recon
  table name there. Of the 17 classes, after the edit no slot names a function other than the one retail holds, except naming-only
  rows (same address, other table name): GuiFancyScrollList::resizeChildren = table `vfunc_53` (0x4fa0c4), GuiTextList::onKeyRepeat =
  table `vfunc_69` (0x4e2f90). Against the last relink's map (work/retail_relink/x.map): 1094 slot names defined there, all at the
  address the slot holds, except 8 slots of an `@SimEvent@3` vtable (see Left). The set of emitted vtables is the same before and after.
- The Responder `$vsn` thunk blocks now resolve to one base per class (no MULTI), i.e. our thunk order matches retail's slot->thunk map.

## Added / changed per class (source header in each new comment, marked `pertag8`)
- GuiButton: inspectRead, inspectWrite, write, read (guiButton_p.h; Gui2ndCDButton's slots 0, 1, 11, 12).
- Gui2ndCDButton: fake `onAdd` removed (retail slot 13 = GuiButton::onAdd 0x4d91a8); onAction 0x4d9a5c (guiButton_p.h).
- GuiHiddenButton: fake onAdd removed (slot 13 = Control::onAdd 0x5ba3c0); onAction, inspectRead, inspectWrite, write, read
  (guiHiddenButton_p.h); NEW inline `bool loseFirstResponder() { return true; }` (0x4d54fc `mov al,1;ret`) and
  `bool becomeFirstResponder() { return false; }` (0x4d5500 `xor eax,eax;ret`): retail's bodies sit in this TU's communal block,
  Responder thunks 0x4d5504/0x4d550c jump to them; signatures from Tribes simGuiActiveCtrl.h.
- GuiPreviewWin: onRender 0x4e0824, onPreRender 0x4e081c (guiPreviewWin_p.h). Its onAdd (0x4e101c) is real and kept.
- GuiPaletteCtrl: fake onAdd removed; onWake 0x4e12e4 (FearGuiPaletteCtrl_p.h).
- GuiTextList: inspectRead, inspectWrite, onRemove, onWake, scroll_Line_V, onMouseDown, onKeyDown, becomeFirstResponder, write, read
  (guiTextEdit_p.h). **`virtual void vfunc_69()` renamed `virtual void onKeyRepeat(const Event &event)`** (slot 67 kept): retail's
  Responder vtable of GuiIRCChannelListBox has thunk 0x4d5670 -> 0x4e2f90 in the onKeyRepeat slot, and 0x4e2f90 passes edx (the event)
  on to onKeyDown when the control is first responder; the twin file recon/twins/int/code/TextList_g_4e2f90.cpp calls it onKeyRepeat too.
  guiTextEdit_p.h still says vfunc_69 (not edited: outside this task); the lead may rename it there and in function_names_recon.csv.
- GuiShapeView: onRemove, setVisible, onPreRender, onRender, onMouseDown, onMouseUp, onMouseDragged, onKeyDown, inspectRead,
  inspectWrite, becomeFirstResponder, write, read around the existing onKeyRepeat (guiShapeView_p.h, same order).
- GuiVehicleView: onRemove 0x4edddc (guiVehIcon_p.h), onDeleteNotify(SimObject*) 0x4ede24 (name from function_names_recon.csv,
  signature SimSet's in simBase.h; retail vtable 0x6d8c5c slot 18). Its fake onAdd left (VehIcon overrides onAdd; VehicleView's vtable
  is not emitted here).
- GuiVehIcon: inspectRead, inspectWrite, write, read (guiVehIcon_p.h); NEW inline `bool becomeFirstResponder() { return true; }`
  (0x4d55ec `mov al,1;ret` in the communal block, thunk 0x4d55f0).
- GuiIRCListBox: fake onAdd removed (slot 13 = GuiTextList::onAdd 0x4e2d94); onRender 0x4c4b74 (guiIRCListBox.h).
- GuiIRCChannelListBox, GuiIRCPeopleListBox: fake onAdd removed.
- GuiPlayerScrollList / GuiServerScrollList / GuiPhoneScrollList / GuiActionScrollList: fake onAdd removed (slot 13 =
  GuiFancyScrollList::onAdd 0x4f9f54); onWake 0x4e49c4 / 0x4e650c / 0x4e6fc8 / 0x5064fc (guiPlayerList_p.h, simGuiServerList.h,
  guiPhoneList_p.h, guiActionList.h).
- GuiPauseCtrl (no matched header): fake onAdd removed; onRemove 0x506e58 (name in function_names_recon.csv), onPreRender 0x506eb8,
  onWake 0x506e34 (names by Control slot 43/44, Tribes simGuiCtrl.h; retail vtable 0x6d5a1c).
- GuiPriorityDlgCtrl, GuiShutDownNotifyController, GuiTabList: fake onAdd removed (slot 13 = Control::onAdd / SimpleText::onAdd 0x5c0bdc).
- GuiIRCChannelScrollList, GuiIRCServerScrollList: already right (no change).
The "fake onAdd" lines were gen2/gen3's "first out-of-line virtual: the vtable key" device; with the vtables now emitted here they named
a non-existent X::onAdd that resolves (uniquely) to the base's address: in the relink an unresolved external. No slot count changed by
the removals (overrides only); the only slot-shaping change is vfunc_69 -> onKeyRepeat at the same position.

## Left
1. `@$xt$22%Resource$t9GFXBitmap%` (other agent).
2. An `@SimEvent@3` vtable is emitted by the object (before and after; not one of the 17): its fixups read retail bytes that are not a
   SimEvent vtable (xt site 0x4c9d80; slots resolve to Control::read 0x5b976c, GuiPopUpMenu dtor 0x4d57fc, ...), 8 slots BOUND
   ELSEWHERE vs x.map. Some inline in the TU (a SimEvent-derived ctor?) makes it; retail's TU likely has no SimEvent vtable, or another
   class there. Not looked into.
3. Name rows for the lead: GuiTextList 0x4e2f90 onKeyRepeat (guiTextEdit_p.h, function_names_recon.csv: vfunc_69);
   GuiPauseCtrl onPreRender/onWake and GuiVehicleView::onDeleteNotify have no matched header.
4. PADEXT must be re-tuned (the object's external count changed: fake onAdd externals gone, new override externals in).
5. The extern check of swap_preflight (BOUND ELSEWHERE / unresolved) cannot run until placement passes; the 0x4e2f90 name
   (TextList_g::onKeyRepeat in the twin object vs SimGui::GuiTextList::onKeyRepeat here) may then need the twin file renamed.

## Appendix: the throwaway slot probe (/tmp/vt/vtslots.py, not kept in scripts/)
Execs scripts/probes/multi_resolve.py up to its `try:` (imports `tracked`, the `last` hook), runs delink_retail.py --swap OBJ
_TEXT=.. _DATA=.. --no-link with stdout muted, then prints every (segment ending `@3`, offset, external name, retail target) with the
retail name (function_names_retail.csv col best_name, then function_names_recon.csv) and flags MULTI (name has several targets),
NAME/CLS (table name differs). Run: `.venv/bin/python -I /tmp/vt/vtslots.py <abs obj> _TEXT=4c598c _DATA=6ced48` (~1 min).
The map check: names from work/retail_relink/x.map (`0001:OFF name(`, address 0x401000+OFF) against each slot's target.
