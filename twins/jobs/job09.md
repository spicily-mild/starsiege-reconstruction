# Twin job job09 (job09:class:SimGui::GuiIRCView+SimGui::GuiIRCListBox+SimGui::GuiIRCPeopleListBox+SimGui::GuiIRCChannelListBox): 20 functions, 631 B

Goal: for each target below, write C++ in `work/twins/job09/code/job09.cpp` that compiles to the same code as retail.
Each target has a twin that is already reconstructed (BSim similarity given): copy the twin, then change class, names and
offsets to what the target decompilation shows. Declare only what you need (a minimal class with the members at the right
offsets is fine: pad with `char _pad[N];`). Use `__fastcall` free functions or class methods as the twin does.
Test ONE function: `.venv/bin/python -I scripts/try_func.py work/twins/job09/code/job09.cpp SYMBOL-SUBSTRING 0xADDR SIZE`
(SAME-SHAPE = done; DIFF = read the first hunk and fix; at most 4 tries per function, then move on).
Rules: never edit recon/, tools/ or docs/; no inline asm or __emit__; names you invent are guesses.
When done, append one line per target to work/twins/results.csv: `addr,job,verdict,tries,similarity,guessed_name`.

## target 0x50b298 (34 B), twin 0x5b9044 @SimGui@TextFormat@write$qqrr8StreamIOii (similarity 1.0)
Twin source (recon/simgui/code/SimGuiTextFormat.cpp, symbol @SimGui@TextFormat@write$qqrr8StreamIOii):
```cpp
Persistent::Base::Error TextFormat::write( StreamIO &sio, int a, int b)
{
   return Parent::write(sio, a, b);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0050b298 @ 0x50B298
// [vtable] SimGui::HudTitleWin slot 0

/* [vtable] SimGui::HudTitleWin slot 0 */

void FUN_0050b298(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  FUN_0050cd70(param_1,param_2,param_3,param_4);
  return;
}
```

## target 0x50b274 (34 B), twin 0x5b9044 @SimGui@TextFormat@write$qqrr8StreamIOii (similarity 1.0)
Twin source (recon/simgui/code/SimGuiTextFormat.cpp, symbol @SimGui@TextFormat@write$qqrr8StreamIOii):
```cpp
Persistent::Base::Error TextFormat::write( StreamIO &sio, int a, int b)
{
   return Parent::write(sio, a, b);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0050b274 @ 0x50B274
// [vtable] SimGui::HudTitleWin slot 1

/* [vtable] SimGui::HudTitleWin slot 1 */

void FUN_0050b274(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  FUN_0050ccac(param_1,param_2,param_3,param_4);
  return;
}
```

## target 0x4881b0 (34 B), twin 0x5b9044 @SimGui@TextFormat@write$qqrr8StreamIOii (similarity 1.0)
Twin source (recon/simgui/code/SimGuiTextFormat.cpp, symbol @SimGui@TextFormat@write$qqrr8StreamIOii):
```cpp
Persistent::Base::Error TextFormat::write( StreamIO &sio, int a, int b)
{
   return Parent::write(sio, a, b);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== ESDropPointGroup__write @ 0x4881B0
// [carried:vtable-override] ESDropPointGroup::write

/* [carried:vtable-override] ESDropPointGroup::write */

void ESDropPointGroup__write
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  SimGroup__write(param_1,param_2,param_3,param_4);
  return;
}
```

## target 0x48818c (34 B), twin 0x5b9044 @SimGui@TextFormat@write$qqrr8StreamIOii (similarity 1.0)
Twin source (recon/simgui/code/SimGuiTextFormat.cpp, symbol @SimGui@TextFormat@write$qqrr8StreamIOii):
```cpp
Persistent::Base::Error TextFormat::write( StreamIO &sio, int a, int b)
{
   return Parent::write(sio, a, b);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== ESDropPointGroup__read @ 0x48818C
// [carried:vtable-override] ESDropPointGroup::read

/* [carried:vtable-override] ESDropPointGroup::read */

void ESDropPointGroup__read
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  SimGroup__read(param_1,param_2,param_3,param_4);
  return;
}
```

## target 0x5c9940 (30 B), twin 0x5bdd64 @SimGui@ArrayCtrl@onKeyRepeat$qqrrx12SimGui@Event (similarity 1.0)
Twin source (recon/simgui/code/simGuiArrayCtrl.cpp, symbol @SimGui@ArrayCtrl@onKeyRepeat$qqrrx12SimGui@Event):
```cpp
void ArrayCtrl::onKeyRepeat(const Event &event)
{
   if(root->getFirstResponder() == this)
      onKeyDown(event);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_005c9940 @ 0x5C9940
// [vtable] SimGui::GuiScrollCtrl slot 56

/* [vtable] SimGui::GuiScrollCtrl slot 56 */

void FUN_005c9940(int *param_1)

{
  if (*(int **)(param_1[0x20] + 0x268) == param_1 + 0x1b) {
    (**(code **)(*param_1 + 0xdc))();
  }
  return;
}
```

## target 0x5c8fa4 (19 B), twin 0x5b4854 Canvas::paint (similarity 1.0)
Twin source (recon/simgui/code/simGuiCanvas.cpp, symbol @SimGui@Canvas@paint$qqrv):
```cpp
void Canvas::paint()
{
   resetUpdateRegions();
   GWCanvas::paint();
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_005c8fa4 @ 0x5C8FA4
// [vtable] SimGui::ScrollCtrl slot 44

/* [vtable] SimGui::ScrollCtrl slot 44 */

void FUN_005c8fa4(undefined4 param_1)

{
  Control__onWake(param_1);
  FUN_005c9038(param_1);
  return;
}
```

## target 0x5c8d68 (19 B), twin 0x5b4854 Canvas::paint (similarity 1.0)
Twin source (recon/simgui/code/simGuiCanvas.cpp, symbol @SimGui@Canvas@paint$qqrv):
```cpp
void Canvas::paint()
{
   resetUpdateRegions();
   GWCanvas::paint();
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_005c8d68 @ 0x5C8D68
// [vtable] SimGui::GuiScrollCtrl slot 32

/* [vtable] SimGui::GuiScrollCtrl slot 32 */

void FUN_005c8d68(undefined4 param_1)

{
  Control__resize(param_1);
  FUN_005c9038(param_1);
  return;
}
```

## target 0x559674 (47 B), twin 0x678020 SimInteriorShape::processEvent (similarity 1.0)
Twin source (recon/common/code/simInteriorShape.cpp, symbol @SimInteriorShape@processEvent$qqrpx8SimEvent):
```cpp
SimInteriorShape::processEvent(const SimEvent* event)
{
   switch (event->type) {
      onEvent(SimEditEvent);
      onEvent(SimTimerEvent);
      onEvent(SimTriggerEvent);

     default:
      return Parent::processEvent(event);
   }
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== ChatScheduler__processEvent @ 0x559674
// [carried:vtable-override] ChatScheduler::processEvent

/* [carried:vtable-override] ChatScheduler::processEvent */

void ChatScheduler__processEvent(undefined4 param_1,int param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_2 + 4);
  if (iVar1 == 0x401) {
    FUN_005594bc();
    return;
  }
  if (iVar1 == 0x450) {
    FUN_00558f2c();
    return;
  }
  if (iVar1 == 0x46c) {
    FUN_00559328();
    return;
  }
  SimObject__processEvent();
  return;
}
```

## target 0x5589cc (19 B), twin 0x5b4854 Canvas::paint (similarity 1.0)
Twin source (recon/simgui/code/simGuiCanvas.cpp, symbol @SimGui@Canvas@paint$qqrv):
```cpp
void Canvas::paint()
{
   resetUpdateRegions();
   GWCanvas::paint();
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== ChatScheduler__onRemove @ 0x5589CC
// [carried:vtable-sibling] ChatScheduler::onRemove

/* [carried:vtable-sibling] ChatScheduler::onRemove */

void ChatScheduler__onRemove(undefined4 param_1)

{
  SimObject__vfunc_14(param_1);
  FUN_005589e0(param_1);
  return;
}
```

## target 0x49c490 (43 B), twin 0x6a36d4 BayWatch::onIDM_BW_COPY (similarity 1.0)
Twin source (recon/common/code/BayWatch.cpp, symbol @BayWatch@onIDM_BW_COPY$qqrp6HWND__ui):
```cpp
void BayWatch::onIDM_BW_COPY( HWND, UINT )
{
   
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== Herc__Vehicle_vfunc_68 @ 0x49C490
// [carried:vtable-slot] Herc::Vehicle_vfunc_68

/* [carried:vtable-slot] Herc::Vehicle_vfunc_68 */

void Herc__Vehicle_vfunc_68(void)

{
  return;
}
```

## target 0x49be10 (22 B), twin 0x6972e8 @SimMovingInterior@onSimTimerEvent$qqrpx13SimTimerEvent (similarity 1.0)
Twin source (recon/simobjects/code/simMovingInterior.cpp, symbol @SimMovingInterior@onSimTimerEvent$qqrpx13SimTimerEvent):
```cpp
bool SimMovingInterior::onSimTimerEvent(const SimTimerEvent* event)
{
	if (event->timerId == SimTimerSetId) {
		updateMoveState(event->timerInterval);
		return true;
	}

	// We happen to know the base class process timer events:
	return Parent::onSimTimerEvent(event);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0049be10 @ 0x49BE10

undefined1 FUN_0049be10(undefined4 param_1,int param_2)

{
  undefined1 uVar1;
  
  if (*(int *)(param_2 + 0x20) == 1) {
    FUN_0049d1b8();
    return 1;
  }
  uVar1 = FUN_0046ab2c();
  return uVar1;
}
```

## target 0x507f20 (63 B), twin 0x5c5064 @SimGui@ProgressCtrl@$bctr$qqrv (similarity 1.0)
Twin source (recon/simgui/code/simGuiProgressCtrl.cpp, symbol @SimGui@ProgressCtrl@$bctr$qqrv):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_00507f20 @ 0x507F20
// [code target] call x1

/* [code target] call x1 */

undefined4 * FUN_00507f20(undefined4 *param_1)

{
  ActiveCtrl__ActiveCtrl(param_1);
  *param_1 = &PTR_FUN_006dc130;
  param_1[0x1b] = &PTR_FUN_006dc230;
  param_1[0x6f] = 0;
  param_1[0x70] = 0;
  param_1[0x71] = 0;
  param_1[0x72] = 0;
  return param_1;
}
```

## target 0x5a3df0 (40 B), twin 0x5d44b0 CMDConsole::addConsumer (similarity 1.0)
Twin source (recon/console/code/console.cpp, symbol @CMDConsole@addConsumer$qqrp11CMDConsumer):
```cpp
void CMDConsole::addConsumer(CMDConsumer *consumer)
{
   consumerList.push_back(consumer);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== ToolPlugin__ListBox__addItem @ 0x5A3DF0
// [carried:ordered-fit] ToolPlugin::ListBox::addItem

/* [carried:ordered-fit] ToolPlugin::ListBox::addItem */

void ToolPlugin__ListBox__addItem(int param_1,undefined4 param_2)

{
  int *piVar1;
  
  piVar1 = (int *)(param_1 + 0x13c);
  *piVar1 = *piVar1 + 1;
  if (*(int *)(param_1 + 0x140) < *piVar1) {
    FUN_0042341c(piVar1,*piVar1);
  }
  *(undefined4 *)(*(int *)(param_1 + 0x148) + -4 + *piVar1 * 4) = param_2;
  return;
}
```

## target 0x5a3a94 (23 B), twin 0x6a589c NodeEditor::setNode (similarity 1.0)
Twin source (recon/common/code/BWNEdit.cpp, symbol @NodeEditor@setNode$qqrp8EditNode):
```cpp
void NodeEditor::setNode( EditNode *_en )
{
   en = _en;
   refresh();
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== ToolPlugin__EditBox__setTexts @ 0x5A3A94
// [carried:ordered-fit] ToolPlugin::EditBox::setTexts

/* [carried:ordered-fit] ToolPlugin::EditBox::setTexts */

void ToolPlugin__EditBox__setTexts
               (int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  *(undefined4 *)(param_1 + 0x13c) = param_4;
  ToolPlugin__BaseBox__setTexts();
  return;
}
```

## target 0x4095a8 (30 B), twin 0x68801c SimDebris::processQuery (similarity 1.0)
Twin source (recon/simobjects/code/simdebris.cpp, symbol @SimDebris@processQuery$qqrp8SimQuery):
```cpp
bool SimDebris::processQuery( SimQuery *query )
{
   switch (query->type)
   {
      onQuery(SimRenderQueryImage);
      onQuery(SimCollisionImageQuery);
      default:
         return false;
   }
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== SimCameraEasy__processQuery @ 0x4095A8
// [carried:vtable-override] SimCameraEasy::processQuery

/* [carried:vtable-override] SimCameraEasy::processQuery */

undefined4 SimCameraEasy__processQuery(undefined4 param_1,int *param_2)

{
  undefined4 uVar1;
  
  if (*param_2 == 0x400) {
    uVar1 = FUN_004095c8();
    return uVar1;
  }
  if (*param_2 == 0x401) {
    uVar1 = FUN_00409860();
    return uVar1;
  }
  return 0;
}
```

## target 0x40a1ac (29 B), twin 0x64a890 @GFXPalette@stripQuantizationInfo$qqrv (similarity 1.0)
Twin source (recon/gfx/code/g_pal.cpp, symbol @GFXPalette@stripQuantizationInfo$qqrv):
```cpp
GFXPalette::stripQuantizationInfo()
{
   delete [] m_pColorWeights;
   m_pColorWeights = NULL;
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0040a1ac @ 0x40A1AC
// [code target] call x3

/* [code target] call x3 */

void FUN_0040a1ac(int param_1)

{
  FUN_006a6714();
  *(undefined4 *)(param_1 + 0x4c) = 0;
  return;
}
```

## target 0x493170 (34 B), twin 0x56d534 @SimTerrain@processEvent$qqrpx8SimEvent (similarity 1.0)
Twin source (recon/sim/code/simTerrain.cpp, symbol @SimTerrain@processEvent$qqrpx8SimEvent):
```cpp
bool SimTerrain::processEvent(const SimEvent* event)
{
	switch (event->type)
	{
		onEvent(SimActionEvent);
      onEvent(SimMessageEvent);
	}
	// SimContainer base wants delete notifys.
	return Parent::processEvent(event);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== ESBeam__processEvent @ 0x493170
// [carried:vtable-override] ESBeam::processEvent

/* [carried:vtable-override] ESBeam::processEvent */

void ESBeam__processEvent(undefined4 param_1,int param_2)

{
  if (*(int *)(param_2 + 4) == 0x401) {
    FUN_0049328c();
    return;
  }
  if (*(int *)(param_2 + 4) == 0x40a) {
    FUN_00493360();
    return;
  }
  SimObject__processEvent();
  return;
}
```

## target 0x4933b0 (22 B), twin 0x674dc8 SimShape::processQuery (similarity 1.0)
Twin source (recon/common/code/simShape.cpp, symbol @SimShape@processQuery$qqrp8SimQuery):
```cpp
SimShape::processQuery(SimQuery* query)
{
   switch (query->type) {
      onQuery(SimObjectTransformQuery);

     default:
      return Parent::processQuery(query);
   }
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== ESBeam__processQuery @ 0x4933B0
// [carried:vtable-override] ESBeam::processQuery

/* [carried:vtable-override] ESBeam::processQuery */

void ESBeam__processQuery(undefined4 param_1,int *param_2)

{
  if (*param_2 == 0x402) {
    FUN_004933c8();
    return;
  }
  SimObject__processQuery();
  return;
}
```

## target 0x4c4fb0 (36 B), twin 0x4223fc HostilitiesChangedEvent::unpack (similarity 1.0)
Twin source (recon/program/code/PlayerManager_e5.cpp, symbol @HostilitiesChangedEvent@unpack$qqrp10SimManagerp16Net@Packe):
```cpp
void HostilitiesChangedEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   unpackHostilities(bs);
   address.set(PlayerManagerId, 0);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004c4fb0 @ 0x4C4FB0
// [code target] call x1

/* [code target] call x1 */

void FUN_004c4fb0(int param_1)

{
  FUN_004e3260(param_1);
  *(undefined4 *)(param_1 + 0x304) = 0;
  *(undefined4 *)(param_1 + 0x314) = 0;
  *(undefined4 *)(param_1 + 0x324) = 0;
  return;
}
```

## target 0x4c4890 (19 B), twin 0x5b4854 Canvas::paint (similarity 1.0)
Twin source (recon/simgui/code/simGuiCanvas.cpp, symbol @SimGui@Canvas@paint$qqrv):
```cpp
void Canvas::paint()
{
   resetUpdateRegions();
   GWCanvas::paint();
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004c4890 @ 0x4C4890
// [vtable] SimGui::GuiIRCView slot 14

/* [vtable] SimGui::GuiIRCView slot 14 */

void FUN_004c4890(undefined4 param_1)

{
  FUN_004c47d8(param_1);
  Control__onRemove(param_1);
  return;
}
```

