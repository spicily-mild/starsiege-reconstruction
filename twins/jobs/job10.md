# Twin job job10 (job10:class:Tank): 21 functions, 829 B

Goal: for each target below, write C++ in `work/twins/job10/code/job10.cpp` that compiles to the same code as retail.
Each target has a twin that is already reconstructed (BSim similarity given): copy the twin, then change class, names and
offsets to what the target decompilation shows. Declare only what you need (a minimal class with the members at the right
offsets is fine: pad with `char _pad[N];`). Use `__fastcall` free functions or class methods as the twin does.
Test ONE function: `.venv/bin/python -I scripts/try_func.py work/twins/job10/code/job10.cpp SYMBOL-SUBSTRING 0xADDR SIZE`
(SAME-SHAPE = done; DIFF = read the first hunk and fix; at most 4 tries per function, then move on).
Rules: never edit recon/, tools/ or docs/; no inline asm or __emit__; names you invent are guesses.
When done, append one line per target to work/twins/results.csv: `addr,job,verdict,tries,similarity,guessed_name`.

## target 0x503780 (51 B), twin 0x55ddfc @BlockStream@$bctr$qqrv (similarity 1.0)
Twin source (recon/core/code/blkstrm.cpp, symbol @BlockStream@$bctr$qqrv):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_00503780 @ 0x503780
// [code target] call x1

/* [code target] call x1 */

undefined4 * FUN_00503780(undefined4 *param_1)

{
  Control__Control(param_1);
  *param_1 = &PTR_Control__read_006db760;
  param_1[0x1b] = &PTR_Responder__onMouseDown_006db838;
  param_1[0x6d] = 0;
  param_1[0x6e] = 0;
  param_1[0x6f] = 0;
  return param_1;
}
```

## target 0x5cacec (50 B), twin 0x55ddfc @BlockStream@$bctr$qqrv (similarity 1.0)
Twin source (recon/core/code/blkstrm.cpp, symbol @BlockStream@$bctr$qqrv):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_005cacec @ 0x5CACEC
// [code target] call x1

/* [code target] call x1 */

undefined4 * FUN_005cacec(undefined4 *param_1)

{
  FUN_005c8c68(param_1);
  *param_1 = &PTR_FUN_006f97a0;
  param_1[0x1b] = &PTR_FUN_006f98ac;
  param_1[0x99] = 0;
  param_1[0x9a] = 0;
  param_1[0x6d] = 0;
  return param_1;
}
```

## target 0x407854 (50 B), twin 0x5c7bd8 ? (similarity 1.0)
Twin source (recon/simgui/code/simGuiTSCtrl.cpp, symbol ?):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_00407854 @ 0x407854
// [code target] call x59

/* [code target] call x59 */

undefined4 FUN_00407854(int *param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = (**(code **)(*param_1 + 0x68))();
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = FUN_006a9464();
  }
  return uVar2;
}
```

## target 0x4c0c7c (49 B), twin 0x5744b4 @SimCollisionTerrImage@$bctr$qqrv (similarity 1.0)
Twin source (recon/sim/code/simCollisionImages.cpp, symbol @SimCollisionTerrImage@$bctr$qqrv):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004c0c7c @ 0x4C0C7C
// [code target] call x1

/* [code target] call x1 */

undefined4 * FUN_004c0c7c(undefined4 *param_1)

{
  Control__Control(param_1);
  *param_1 = &PTR_Control__read_006cdbcc;
  param_1[0x1b] = &PTR_Responder__onMouseDown_006cdca4;
  param_1[0x6b] = 0;
  *(undefined1 *)(param_1 + 0x6c) = 0;
  *(undefined1 *)((int)param_1 + 0x1b1) = 0;
  return param_1;
}
```

## target 0x446fc4 (49 B), twin 0x5bb950 @SimGui@EditControl@selectionContains$qqrp14SimGui@Control (similarity 1.0)
Twin source (recon/simgui/code/simGuiEditCtrl.cpp, symbol @SimGui@EditControl@selectionContains$qqrp14SimGui@Control):
```cpp
bool EditControl::selectionContains(Control *ctrl)
{
   Vector<Control *>::iterator i;
   for(i = selectedControls.begin(); i != selectedControls.end(); i++)
      if(ctrl == *i) return true;
   return false;
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_00446fc4 @ 0x446FC4
// [code target] call x2

/* [code target] call x2 */

undefined4 FUN_00446fc4(int param_1,int param_2)

{
  int *piVar1;
  
  piVar1 = *(int **)(param_1 + 0x1020);
  while( true ) {
    if (piVar1 == (int *)(*(int *)(param_1 + 0x1014) * 4 + *(int *)(param_1 + 0x1020))) {
      return 0;
    }
    if (param_2 == *piVar1) break;
    piVar1 = piVar1 + 1;
  }
  return 1;
}
```

## target 0x4e0308 (48 B), twin 0x5cb61c @SimGui@TextList@onAdd$qqrv (similarity 1.0)
Twin source (recon/simgui/code/simGuiTextList.cpp, symbol @SimGui@TextList@onAdd$qqrv):
```cpp
bool TextList::onAdd()
{
   if (! Parent::onAdd()) return FALSE;
   
   setFont(fontNameTag);
   setFontHL(fontNameTagHL);
   
   return TRUE;
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004e0308 @ 0x4E0308
// [vtable] SimGui::GuiTitleWin slot 13

/* [vtable] SimGui::GuiTitleWin slot 13 */

undefined4 FUN_004e0308(int param_1)

{
  char cVar1;
  
  cVar1 = SimpleText__onAdd(param_1);
  if (cVar1 == '\0') {
    return 0;
  }
  FUN_004e0248(param_1,*(undefined4 *)(param_1 + 0x2f0));
  FUN_004e01d8(param_1,*(undefined4 *)(param_1 + 0x2f8));
  return 1;
}
```

## target 0x48d554 (48 B), twin 0x56ab08 @GWToolWin@$bctr$qqrv (similarity 1.0)
Twin source (recon/window/code/gwtool.cpp, symbol @GWToolWin@$bctr$qqrv):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0048d554 @ 0x48D554
// [code target] call x1

/* [code target] call x1 */

undefined4 * FUN_0048d554(undefined4 *param_1)

{
  ESFTrailImage__ESFTrailImage(param_1);
  *param_1 = &PTR_SimCameraWaypoint__read_006c73d0;
  param_1[0x65] = 0x3f19999a;
  param_1[0x66] = 0x41a00000;
  param_1[0x67] = 0;
  return param_1;
}
```

## target 0x48cf30 (47 B), twin 0x664bb4 IRCClient::_sendf (similarity 1.0)
Twin source (recon/common/code/ircClient.cpp, symbol @IRCClient@_sendf$qpxce):
```cpp
void IRCClient::_sendf(const char *format, ...)
{
   char buffer[2048];
   va_list pArgs;
   va_start(pArgs, format);
   vsprintf(buffer, format, pArgs);
   _send( buffer );
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0048cf30 @ 0x48CF30

void FUN_0048cf30(undefined4 param_1)

{
  undefined1 local_10 [12];
  
  FUN_0064d7c0();
  FUN_0048cf60(param_1,local_10);
  return;
}
```

## target 0x44cc30 (47 B), twin 0x678020 SimInteriorShape::processEvent (similarity 1.0)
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
// ==== Projectile__processEvent @ 0x44CC30
// [carried:vtable-override] Projectile::processEvent

/* [carried:vtable-override] Projectile::processEvent */

void Projectile__processEvent(undefined4 param_1,int param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_2 + 4);
  if (iVar1 == 0x401) {
    FUN_0044d030();
    return;
  }
  if (iVar1 == 0x40a) {
    FUN_0044d044();
    return;
  }
  if (iVar1 == 0x433) {
    FUN_0044d038();
    return;
  }
  SimObject__processEvent();
  return;
}
```

## target 0x45c808 (46 B), twin 0x5ceabc ? (similarity 1.0)
Twin source (recon/console/code/tagDictionary.cpp, symbol ?):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0045c808 @ 0x45C808

int FUN_0045c808(void)

{
  int *in_stack_00000004;
  int *in_stack_00000008;
  
  return *in_stack_00000008 - *in_stack_00000004;
}
```

## target 0x4be084 (45 B), twin 0x56ab08 @GWToolWin@$bctr$qqrv (similarity 1.0)
Twin source (recon/window/code/gwtool.cpp, symbol @GWToolWin@$bctr$qqrv):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004be084 @ 0x4BE084
// [code target] call x1

/* [code target] call x1 */

undefined4 * FUN_004be084(undefined4 *param_1)

{
  FUN_005bffe4(param_1);
  *param_1 = &PTR_FUN_006cce48;
  param_1[0x1b] = &PTR_LAB_006ccf48;
  param_1[0x73] = 0;
  param_1[0x74] = 0x100;
  return param_1;
}
```

## target 0x52b18c (23 B), twin 0x5a9284 @SimLight@processEvent$qqrpx8SimEvent (similarity 1.0)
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
// ==== SimGui__IRCDelegate__processEvent @ 0x52B18C
// [carried:vtable-override] SimGui::IRCDelegate::processEvent

/* [carried:vtable-override] SimGui::IRCDelegate::processEvent */

void SimGui__IRCDelegate__processEvent(undefined4 param_1,int param_2)

{
  if (*(int *)(param_2 + 4) == 0x401) {
    FUN_0052aee4();
    return;
  }
  SimObject__processEvent();
  return;
}
```

## target 0x52ac5c (21 B), twin 0x6a36e0 BayWatch::onIDM_BW_DEBUG (similarity 1.0)
Twin source (recon/common/code/BayWatch.cpp, symbol @BayWatch@onIDM_BW_DEBUG$qqrp6HWND__ui):
```cpp
void BayWatch::onIDM_BW_DEBUG( HWND, UINT )
{
   DebugBreak();      
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0052ac5c @ 0x52AC5C
// [code target] call x3

/* [code target] call x3 */

void FUN_0052ac5c(void)

{
  CMDConsole__evaluatef();
  return;
}
```

## target 0x557d4c (43 B), twin 0x682988 @SimExplosionTable@$bctr$qqrv (similarity 1.0)
Twin source (recon/simobjects/code/simExplosionTable.cpp, symbol @SimExplosionTable@$bctr$qqrv):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_00557d4c @ 0x557D4C
// [code target] call x1

/* [code target] call x1 */

undefined4 * FUN_00557d4c(undefined4 *param_1)

{
  SimObject__SimObject(param_1);
  *param_1 = &PTR_SimObject__read_006e8dbc;
  FUN_00402558(param_1 + 0x13,5);
  param_1[0xf] = 0x286;
  return param_1;
}
```

## target 0x4fa8c4 (43 B), twin 0x56ab08 @GWToolWin@$bctr$qqrv (similarity 1.0)
Twin source (recon/window/code/gwtool.cpp, symbol @GWToolWin@$bctr$qqrv):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004fa8c4 @ 0x4FA8C4
// [code target] call x1

/* [code target] call x1 */

undefined4 * FUN_004fa8c4(undefined4 *param_1)

{
  Control__Control(param_1);
  *param_1 = &PTR_Control__read_006da2b0;
  param_1[0x1b] = &PTR_Responder__onMouseDown_006da384;
  param_1[0x6c] = 0;
  param_1[0x6b] = 0;
  return param_1;
}
```

## target 0x4023c0 (43 B), twin 0x55de28 BlockStream::~BlockStream (similarity 1.0)
Twin source (recon/core/code/blkstrm.cpp, symbol @BlockStream@$bdtr$qqrv):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== NetStats___NetStats @ 0x4023C0
// [carried:vtable-override] NetStats::~NetStats

/* [carried:vtable-override] NetStats::~NetStats */

void NetStats___NetStats(undefined4 *param_1,uint param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &PTR_SimObject__read_006b4ad4;
    SimObject__SimObject(param_1,0);
    if ((param_2 & 1) != 0) {
      FUN_00448508();
    }
  }
  return;
}
```

## target 0x40193c (43 B), twin 0x55de28 BlockStream::~BlockStream (similarity 1.0)
Twin source (recon/core/code/blkstrm.cpp, symbol @BlockStream@$bdtr$qqrv):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== ESMain__GWMain_vfunc_0 @ 0x40193C
// [carried:vtable-slot] ESMain::GWMain_vfunc_0

/* [carried:vtable-slot] ESMain::GWMain_vfunc_0 */

void ESMain__GWMain_vfunc_0(undefined4 *param_1,uint param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &PTR_ESMain__GWMain_vfunc_0_006b4bcc;
    GWMain__vfunc_0(param_1,0);
    if ((param_2 & 1) != 0) {
      FUN_00448508();
    }
  }
  return;
}
```

## target 0x4ef274 (22 B), twin 0x66f2f8 EventManager::onDeleteNotify (similarity 1.0)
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
// ==== SimGui__GuiVehCustController__onDeleteNotify @ 0x4EF274
// [carried:vtable-override] SimGui::GuiVehCustController::onDeleteNotify

/* [carried:vtable-override] SimGui::GuiVehCustController::onDeleteNotify */

void SimGui__GuiVehCustController__onDeleteNotify(int param_1,int param_2)

{
  if (param_2 == *(int *)(param_1 + 0x1ac)) {
    *(undefined4 *)(param_1 + 0x1ac) = 0;
  }
  SimSet__onDeleteNotify();
  return;
}
```

## target 0x4f09d8 (20 B), twin 0x56b4b8 GWTreeView::hasChildren (similarity 1.0)
Twin source (recon/window/code/GWTreeView.cpp, symbol @GWTreeView@hasChildren$qqrp9_TV_ITEMA):
```cpp
bool GWTreeView::hasChildren( TV_ITEM *tvi )
{
   return ( tvi->cChildren != 0 );
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004f09d8 @ 0x4F09D8
// [code target] call x3

/* [code target] call x3 */

bool FUN_004f09d8(int param_1)

{
  return *(int *)(param_1 + 0x1d8) != 0x22556;
}
```

## target 0x430318 (22 B), twin 0x6972e8 @SimMovingInterior@onSimTimerEvent$qqrpx13SimTimerEvent (similarity 1.0)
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
// ==== FUN_00430318 @ 0x430318
// [code target] call x1

/* [code target] call x1 */

undefined1 FUN_00430318(undefined4 param_1,int param_2)

{
  undefined1 uVar1;
  
  if (*(int *)(param_2 + 0x20) == 1) {
    FUN_004336e8();
    return 1;
  }
  uVar1 = FUN_0046ab2c();
  return uVar1;
}
```

## target 0x42fcd4 (19 B), twin 0x5b4854 Canvas::paint (similarity 1.0)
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
// ==== Tank__onRemove @ 0x42FCD4
// [carried:vtable-sibling] Tank::onRemove

/* [carried:vtable-sibling] Tank::onRemove */

void Tank__onRemove(undefined4 param_1)

{
  Vehicle__onRemove(param_1);
  FUN_0042fadc(param_1);
  return;
}
```

