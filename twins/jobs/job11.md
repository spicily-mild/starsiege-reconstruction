# Twin job job11 (job11:class:SmokePuff): 20 functions, 539 B

Goal: for each target below, write C++ in `work/twins/job11/code/job11.cpp` that compiles to the same code as retail.
Each target has a twin that is already reconstructed (BSim similarity given): copy the twin, then change class, names and
offsets to what the target decompilation shows. Declare only what you need (a minimal class with the members at the right
offsets is fine: pad with `char _pad[N];`). Use `__fastcall` free functions or class methods as the twin does.
Test ONE function: `.venv/bin/python -I scripts/try_func.py work/twins/job11/code/job11.cpp SYMBOL-SUBSTRING 0xADDR SIZE`
(SAME-SHAPE = done; DIFF = read the first hunk and fix; at most 4 tries per function, then move on).
Rules: never edit recon/, tools/ or docs/; no inline asm or __emit__; names you invent are guesses.
When done, append one line per target to work/twins/results.csv: `addr,job,verdict,tries,similarity,guessed_name`.

## target 0x419a58 (39 B), twin 0x667aa4 IRCClient::setNotifyObject (similarity 1.0)
Twin source (recon/common/code/ircClient.cpp, symbol @IRCClient@setNotifyObject$qqrp9SimObject):
```cpp
void IRCClient::setNotifyObject(SimObject *obj)
{
   if (notifyObject)   
      clearNotify(notifyObject);
   notifyObject = obj;
   deleteNotify(notifyObject);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_00419a58 @ 0x419A58
// [code target] call x2

/* [code target] call x2 */

void FUN_00419a58(int param_1,undefined4 param_2)

{
  if (*(int *)(param_1 + 0x68) != 0) {
    SimObject__clearNotify(param_1,*(int *)(param_1 + 0x68));
  }
  *(undefined4 *)(param_1 + 0x68) = param_2;
  SimObject__deleteNotify(param_1,param_2);
  return;
}
```

## target 0x4f2838 (35 B), twin 0x5c8a90 @SimGui@BitmapBox@onAdd$qqrv (similarity 1.0)
Twin source (recon/simgui/code/simGuiBitmapBox.cpp, symbol @SimGui@BitmapBox@onAdd$qqrv):
```cpp
bool BitmapBox::onAdd()
{
   if(!Parent::onAdd())
      return false;
   setBitmapArray(bmaTag);
   return true;
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004f2838 @ 0x4F2838
// [vtable] SimGui::GuiStatusDisp slot 13

/* [vtable] SimGui::GuiStatusDisp slot 13 */

undefined4 FUN_004f2838(int param_1)

{
  char cVar1;
  
  cVar1 = SimpleText__onAdd(param_1);
  if (cVar1 == '\0') {
    return 0;
  }
  FUN_004f2920(param_1,*(undefined4 *)(param_1 + 0x2f0));
  return 1;
}
```

## target 0x4e404c (35 B), twin 0x5c8a90 @SimGui@BitmapBox@onAdd$qqrv (similarity 1.0)
Twin source (recon/simgui/code/simGuiBitmapBox.cpp, symbol @SimGui@BitmapBox@onAdd$qqrv):
```cpp
bool BitmapBox::onAdd()
{
   if(!Parent::onAdd())
      return false;
   setBitmapArray(bmaTag);
   return true;
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004e404c @ 0x4E404C
// [vtable] SimGui::GuiAddrList slot 13

/* [vtable] SimGui::GuiAddrList slot 13 */

undefined4 FUN_004e404c(int param_1)

{
  char cVar1;
  
  cVar1 = SimGui__GuiTextList__onAdd(param_1);
  if (cVar1 == '\0') {
    return 0;
  }
  FUN_004e3fa8(param_1,*(undefined4 *)(param_1 + 0x300));
  return 1;
}
```

## target 0x53b188 (32 B), twin 0x56d534 @SimTerrain@processEvent$qqrpx8SimEvent (similarity 1.0)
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
// ==== SimGui__MainMenuDelegate__processEvent @ 0x53B188
// [carried:vtable-override] SimGui::MainMenuDelegate::processEvent

/* [carried:vtable-override] SimGui::MainMenuDelegate::processEvent */

void SimGui__MainMenuDelegate__processEvent(undefined4 param_1,int param_2)

{
  if (*(int *)(param_2 + 4) == 0x400) {
    FUN_0053b154();
    return;
  }
  if (*(int *)(param_2 + 4) == 0x401) {
    FUN_0053b13c();
    return;
  }
  SimObject__processEvent();
  return;
}
```

## target 0x4ed474 (30 B), twin 0x5bdd64 @SimGui@ArrayCtrl@onKeyRepeat$qqrrx12SimGui@Event (similarity 1.0)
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
// ==== FUN_004ed474 @ 0x4ED474
// [vtable] SimGui::GuiShapeView slot 62

/* [vtable] SimGui::GuiShapeView slot 62 */

void FUN_004ed474(int *param_1)

{
  if (*(int **)(param_1[0x20] + 0x268) == param_1 + 0x1b) {
    (**(code **)(*param_1 + 0xec))();
  }
  return;
}
```

## target 0x48f368 (30 B), twin 0x68801c SimDebris::processQuery (similarity 1.0)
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
// ==== SimCameraSpline__processQuery @ 0x48F368
// [carried:vtable-override] SimCameraSpline::processQuery

/* [carried:vtable-override] SimCameraSpline::processQuery */

undefined4 SimCameraSpline__processQuery(undefined4 param_1,int *param_2)

{
  undefined4 uVar1;
  
  if (*param_2 == 0x400) {
    uVar1 = FUN_0048f388();
    return uVar1;
  }
  if (*param_2 == 0x401) {
    uVar1 = FUN_0048f5bc();
    return uVar1;
  }
  return 0;
}
```

## target 0x53e8ac (29 B), twin 0x5a889c ? (similarity 1.0)
Twin source (recon/simobjects/code/simPath.cpp, symbol ?):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0053e8ac @ 0x53E8AC
// [code target] call x1

/* [code target] call x1 */

void FUN_0053e8ac(undefined4 *param_1,int param_2)

{
  undefined4 uVar1;
  char cVar2;
  
  if ((int)param_1[1] < param_2) {
    uVar1 = *param_1;
    cVar2 = FUN_0053e8cc(param_1);
    if (cVar2 != '\0') {
      *param_1 = uVar1;
    }
  }
  return;
}
```

## target 0x4d63d4 (29 B), twin 0x6a36e0 BayWatch::onIDM_BW_DEBUG (similarity 1.0)
Twin source (recon/common/code/BayWatch.cpp, symbol @BayWatch@onIDM_BW_DEBUG$qqrp6HWND__ui):
```cpp
void BayWatch::onIDM_BW_DEBUG( HWND, UINT )
{
   DebugBreak();      
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004d63d4 @ 0x4D63D4

void FUN_004d63d4(void)

{
  FUN_00671af8();
  return;
}
```

## target 0x423234 (29 B), twin 0x5a889c ? (similarity 1.0)
Twin source (recon/simobjects/code/simPath.cpp, symbol ?):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_00423234 @ 0x423234
// [code target] call x2

/* [code target] call x2 */

void FUN_00423234(undefined4 *param_1,int param_2)

{
  undefined4 uVar1;
  char cVar2;
  
  if ((int)param_1[1] < param_2) {
    uVar1 = *param_1;
    cVar2 = FUN_00423254(param_1);
    if (cVar2 != '\0') {
      *param_1 = uVar1;
    }
  }
  return;
}
```

## target 0x5e4448 (23 B), twin 0x68c6f4 @SimPartDebrisCloud@setBreakProbability$qqrf (similarity 1.0)
Twin source (recon/simobjects/code/SimPartDebris.cpp, symbol @SimPartDebrisCloud@setBreakProbability$qqrf):
```cpp
void SimPartDebrisCloud::setBreakProbability(float p)
{
   useBreakP = true;
   breakP = p;
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== GridRender__setScreenSize @ 0x5E4448
// [carried:verified] GridRender::setScreenSize

/* [carried:verified] GridRender::setScreenSize */

void GridRender__setScreenSize(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  *(undefined1 *)(param_1 + 0x24c) = 0;
  *(undefined4 *)(param_1 + 0x238) = param_4;
  return;
}
```

## target 0x548614 (23 B), twin 0x5a9284 @SimLight@processEvent$qqrpx8SimEvent (similarity 1.0)
Twin source (recon/simobjects/code/simLight.cpp, symbol @SimLight@processEvent$qqrpx8SimEvent):
```cpp
bool SimLight::processEvent(const SimEvent* event)
{
   switch (event->type)
   {
      onEvent(SimTriggerEvent);   // retail 1.000 (0x5a9284): the only event
   }
   return Parent::processEvent(event);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== SimGui__InputConfigDelegate__processEvent @ 0x548614
// [carried:vtable-override] SimGui::InputConfigDelegate::processEvent

/* [carried:vtable-override] SimGui::InputConfigDelegate::processEvent */

void SimGui__InputConfigDelegate__processEvent(undefined4 param_1,int param_2)

{
  if (*(int *)(param_2 + 4) == 0x416) {
    FUN_0054862c();
    return;
  }
  SimObject__processEvent();
  return;
}
```

## target 0x527b10 (23 B), twin 0x5a9284 @SimLight@processEvent$qqrpx8SimEvent (similarity 1.0)
Twin source (recon/simobjects/code/simLight.cpp, symbol @SimLight@processEvent$qqrpx8SimEvent):
```cpp
bool SimLight::processEvent(const SimEvent* event)
{
   switch (event->type)
   {
      onEvent(SimTriggerEvent);   // retail 1.000 (0x5a9284): the only event
   }
   return Parent::processEvent(event);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== SimGui__HudMtrCommand__processEvent @ 0x527B10
// [carried:vtable-override] SimGui::HudMtrCommand::processEvent

/* [carried:vtable-override] SimGui::HudMtrCommand::processEvent */

void SimGui__HudMtrCommand__processEvent(undefined4 param_1,int param_2)

{
  if (*(int *)(param_2 + 4) == 0x40b) {
    FUN_00527b28();
    return;
  }
  Parent__processEvent();
  return;
}
```

## target 0x509d90 (23 B), twin 0x5a9284 @SimLight@processEvent$qqrpx8SimEvent (similarity 1.0)
Twin source (recon/simobjects/code/simLight.cpp, symbol @SimLight@processEvent$qqrpx8SimEvent):
```cpp
bool SimLight::processEvent(const SimEvent* event)
{
   switch (event->type)
   {
      onEvent(SimTriggerEvent);   // retail 1.000 (0x5a9284): the only event
   }
   return Parent::processEvent(event);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== SimGui__HudManager__processEvent @ 0x509D90
// [carried:vtable-override] SimGui::HudManager::processEvent

/* [carried:vtable-override] SimGui::HudManager::processEvent */

void SimGui__HudManager__processEvent(undefined4 param_1,int param_2)

{
  if (*(int *)(param_2 + 4) == 0x40b) {
    FUN_00509da8();
    return;
  }
  FUN_005c7600();
  return;
}
```

## target 0x4bfc44 (23 B), twin 0x5a9284 @SimLight@processEvent$qqrpx8SimEvent (similarity 1.0)
Twin source (recon/simobjects/code/simLight.cpp, symbol @SimLight@processEvent$qqrpx8SimEvent):
```cpp
bool SimLight::processEvent(const SimEvent* event)
{
   switch (event->type)
   {
      onEvent(SimTriggerEvent);   // retail 1.000 (0x5a9284): the only event
   }
   return Parent::processEvent(event);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== SimGui__GuiIRCBanControl__processEvent @ 0x4BFC44
// [carried:vtable-override] SimGui::GuiIRCBanControl::processEvent

/* [carried:vtable-override] SimGui::GuiIRCBanControl::processEvent */

void SimGui__GuiIRCBanControl__processEvent(undefined4 param_1,int param_2)

{
  if (*(int *)(param_2 + 4) == 0x401) {
    FGIRCBanControl__onSimMessageEvent();
    return;
  }
  Parent__processEvent();
  return;
}
```

## target 0x497964 (23 B), twin 0x5a9284 @SimLight@processEvent$qqrpx8SimEvent (similarity 1.0)
Twin source (recon/simobjects/code/simLight.cpp, symbol @SimLight@processEvent$qqrpx8SimEvent):
```cpp
bool SimLight::processEvent(const SimEvent* event)
{
   switch (event->type)
   {
      onEvent(SimTriggerEvent);   // retail 1.000 (0x5a9284): the only event
   }
   return Parent::processEvent(event);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== Weapon__processEvent @ 0x497964
// [carried:vtable-override] Weapon::processEvent

/* [carried:vtable-override] Weapon::processEvent */

void Weapon__processEvent(undefined4 param_1,int param_2)

{
  if (*(int *)(param_2 + 4) == 0x401) {
    FUN_00497958();
    return;
  }
  SimObject__processEvent();
  return;
}
```

## target 0x4588f0 (23 B), twin 0x5a9284 @SimLight@processEvent$qqrpx8SimEvent (similarity 1.0)
Twin source (recon/simobjects/code/simLight.cpp, symbol @SimLight@processEvent$qqrpx8SimEvent):
```cpp
bool SimLight::processEvent(const SimEvent* event)
{
   switch (event->type)
   {
      onEvent(SimTriggerEvent);   // retail 1.000 (0x5a9284): the only event
   }
   return Parent::processEvent(event);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== OneShotScoper__processEvent @ 0x4588F0
// [carried:vtable-override] OneShotScoper::processEvent

/* [carried:vtable-override] OneShotScoper::processEvent */

void OneShotScoper__processEvent(undefined4 param_1,int param_2)

{
  if (*(int *)(param_2 + 4) == 0x401) {
    FUN_00458a30();
    return;
  }
  SimObject__processEvent();
  return;
}
```

## target 0x40c4f0 (23 B), twin 0x6690e8 DNet::VC::vfunc_0 (similarity 1.0)
Twin source (recon/dnet/code/DNet.cpp, symbol @DNet@VC@$bdtr$qqrv):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0040c4f0 @ 0x40C4F0
// [vtable] TS::RenderItem slot 0

/* [vtable] TS::RenderItem slot 0 */

void FUN_0040c4f0(undefined4 *param_1,byte param_2)

{
  if ((param_1 != (undefined4 *)0x0) && (*param_1 = &PTR_FUN_006b5530, (param_2 & 1) != 0)) {
    FUN_00448508();
  }
  return;
}
```

## target 0x408138 (23 B), twin 0x6690e8 DNet::VC::vfunc_0 (similarity 1.0)
Twin source (recon/dnet/code/DNet.cpp, symbol @DNet@VC@$bdtr$qqrv):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_00408138 @ 0x408138
// [vtable] SimEvent slot 9

/* [vtable] SimEvent slot 9 */

void FUN_00408138(undefined4 *param_1,byte param_2)

{
  if ((param_1 != (undefined4 *)0x0) &&
     (*param_1 = &PTR_Persistent__Base__vfunc_0_006b51e0, (param_2 & 1) != 0)) {
    FUN_00448508();
  }
  return;
}
```

## target 0x4fc5e4 (22 B), twin 0x66f2f8 EventManager::onDeleteNotify (similarity 1.0)
Twin source (recon/sim/code/netEventManager.cpp, symbol @Net@EventManager@onDeleteNotify$qqrp9SimObject):
```cpp
void EventManager::onDeleteNotify(SimObject *object)
{
   if(object == polledSet)
      polledSet = NULL;
   Parent::onDeleteNotify(object);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004fc5e4 @ 0x4FC5E4
// [vtable] SimGui::GuiFireChainController slot 18

/* [vtable] SimGui::GuiFireChainController slot 18 */

void FUN_004fc5e4(int param_1,int param_2)

{
  if (param_2 == *(int *)(param_1 + 0x21c4)) {
    *(undefined4 *)(param_1 + 0x21c4) = 0;
  }
  FUN_004f6438();
  return;
}
```

## target 0x44f98c (22 B), twin 0x674dc8 SimShape::processQuery (similarity 1.0)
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
// ==== SmokePuff__processQuery @ 0x44F98C
// [carried:vtable-override] SmokePuff::processQuery

/* [carried:vtable-override] SmokePuff::processQuery */

void SmokePuff__processQuery(undefined4 param_1,int *param_2)

{
  if (*param_2 == 0x402) {
    FUN_0044f7fc();
    return;
  }
  SimObject__processQuery();
  return;
}
```

