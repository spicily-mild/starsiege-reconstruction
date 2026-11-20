# Twin job job06 (job06:class:ShapeGroupRep): 20 functions, 1145 B

Goal: for each target below, write C++ in `work/twins/job06/code/job06.cpp` that compiles to the same code as retail.
Each target has a twin that is already reconstructed (BSim similarity given): copy the twin, then change class, names and
offsets to what the target decompilation shows. Declare only what you need (a minimal class with the members at the right
offsets is fine: pad with `char _pad[N];`). Use `__fastcall` free functions or class methods as the twin does.
Test ONE function: `.venv/bin/python -I scripts/try_func.py work/twins/job06/code/job06.cpp SYMBOL-SUBSTRING 0xADDR SIZE`
(SAME-SHAPE = done; DIFF = read the first hunk and fix; at most 4 tries per function, then move on).
Rules: never edit recon/, tools/ or docs/; no inline asm or __emit__; names you invent are guesses.
When done, append one line per target to work/twins/results.csv: `addr,job,verdict,tries,similarity,guessed_name`.

## target 0x40c9c0 (124 B), twin 0x59e84c SimTreePlugin::init (similarity 1.0)
Twin source (recon/simobjects/code/simTreePlugin.cpp, symbol @SimTreePlugin@init$qqrv):
```cpp
void SimTreePlugin::init()
{
   console->printf("simTreePlugin");
   console->addCommand(SimTreeCreate,     "simTreeCreate",     this);
   console->addCommand(SimTreeAddSet,   "simTreeAddSet",   this);
   console->addCommand(SimTreeRegBitmaps, "simTreeRegBitmaps", this);
   console->addCommand(SimTreeRegClass,   "simTreeRegClass",   this);
   console->addCommand(SimTreeRegScript,  "simTreeRegScript",  this);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== InputConfig__Plugin__init @ 0x40C9C0
// [carried:vtable-sibling] InputConfig::Plugin::init

/* [carried:vtable-sibling] InputConfig::Plugin::init */

void InputConfig__Plugin__init(int param_1)

{
  CMDConsole__printf();
  CMDConsole__addCommand(*(undefined4 *)(param_1 + 8),0,s_icDefaultButtonAction_006b5582,0,param_1);
  CMDConsole__addCommand(*(undefined4 *)(param_1 + 8),1,s_icDefaultAxialAction_006b5598,0,param_1);
  CMDConsole__addCommand
            (*(undefined4 *)(param_1 + 8),2,s_icEchoDefaultActionTable_006b55ad,0,param_1);
  CMDConsole__addCommand(*(undefined4 *)(param_1 + 8),3,s_icNewActionMapType_006b55c6,0,param_1);
  CMDConsole__addCommand(*(undefined4 *)(param_1 + 8),4,s_icActionAllowed_006b55d9,0,param_1);
  return;
}
```

## target 0x48eb88 (100 B), twin 0x674528 SimSoundSource::~SimSoundSource (similarity 1.0)
Twin source (recon/common/code/simSoundSource.cpp, symbol ?):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== SimCameraWaypoint___SimCameraWaypoint @ 0x48EB88
// [carried:vtable-override] SimCameraWaypoint::~SimCameraWaypoint

/* [carried:vtable-override] SimCameraWaypoint::~SimCameraWaypoint */

void SimCameraWaypoint___SimCameraWaypoint(int param_1,uint param_2)

{
  int *piVar1;
  
  if (param_1 != 0) {
    SimCollisionImage__vfunc_0(param_1 + 0x140,0);
    piVar1 = (int *)(param_1 + 0x138);
    if (*piVar1 != 0) {
      ResourceManager__unlock(*(undefined4 *)(*piVar1 + 0x40),*piVar1,0);
      *piVar1 = 0;
    }
    FUN_00680b54(param_1,0);
    if ((param_2 & 1) != 0) {
      FUN_00448508();
    }
  }
  return;
}
```

## target 0x48e3b4 (23 B), twin 0x5a9284 @SimLight@processEvent$qqrpx8SimEvent (similarity 1.0)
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
// ==== SimCameraPathRep__processEvent @ 0x48E3B4
// [carried:vtable-override] SimCameraPathRep::processEvent

/* [carried:vtable-override] SimCameraPathRep::processEvent */

void SimCameraPathRep__processEvent(undefined4 param_1,int param_2)

{
  if (*(int *)(param_2 + 4) == 0x473) {
    fire_cameraWaypoint();
    return;
  }
  SimObject__processEvent();
  return;
}
```

## target 0x40f84c (122 B), twin 0x6a36d4 BayWatch::onIDM_BW_COPY (similarity 1.0)
Twin source (recon/common/code/BayWatch.cpp, symbol @BayWatch@onIDM_BW_COPY$qqrp6HWND__ui):
```cpp
void BayWatch::onIDM_BW_COPY( HWND, UINT )
{
   
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0040f84c @ 0x40F84C
// [code target] call x1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* [code target] call x1 */

void FUN_0040f84c(void)

{
  return;
}
```

## target 0x4e4500 (117 B), twin 0x6365d0 GFXCDSSurface::GFXCDSSurface (similarity 0.992)
Twin source (recon/gfx/code/g_cds.cpp, symbol @GFXCDSSurface@$bctr$qqrv):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004e4500 @ 0x4E4500
// [code target] call x2

/* [code target] call x2 */

undefined4 * FUN_004e4500(undefined4 *param_1)

{
  FUN_004f7804(param_1);
  *param_1 = &PTR_SimGui__GuiFancyList__read_006d7e80;
  param_1[0x1b] = &PTR_FUN_006d7fac;
  param_1[0xb9] = 3;
  param_1[0xbc] = 1;
  param_1[0xbd] = 0;
  param_1[0x70] = 0x251de;
  param_1[0x71] = 0x251df;
  param_1[0xbf] = 0;
  param_1[0xcf] = s__client__GFLPlayerList_006d7dc7;
  param_1[0x21] = 0x230ff;
  *(undefined1 *)(param_1 + 0xca) = 0;
  param_1[0xd8] = 0;
  return param_1;
}
```

## target 0x4ac80c (117 B), twin 0x6a54d0 @EditNet@removeNode$qqrp8EditNode (similarity 1.0)
Twin source (recon/common/code/BWEditNet.cpp, symbol @EditNet@removeNode$qqrp8EditNode):
```cpp
void EditNet::removeNode( EditNode*en )
{
   for ( iterator itr=nodeList.begin(); itr!=nodeList.end(); itr++ )
      if ( *itr == en )
      {
         (*itr)->detach();
         nodeList.erase( itr );
         break;
      }
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004ac80c @ 0x4AC80C
// [code target] call x2

/* [code target] call x2 */

void FUN_004ac80c(int param_1,int param_2)

{
  int *piVar1;
  int *piVar2;
  
  piVar2 = *(int **)(param_1 + 0x760);
  while( true ) {
    piVar1 = (int *)(param_1 + 0x754);
    if (piVar2 == (int *)(*(int *)(param_1 + 0x760) + *piVar1 * 4)) {
      return;
    }
    if (param_2 == *piVar2) break;
    piVar2 = piVar2 + 1;
  }
  FUN_00448508();
  FUN_006a66c8();
  if (*piVar1 < 1) {
    return;
  }
  *piVar1 = *piVar1 + -1;
  return;
}
```

## target 0x4e9a10 (56 B), twin 0x5c8af8 @SimGui@BitmapBox@read$qqrr8StreamIOii (similarity 1.0)
Twin source (recon/simgui/code/simGuiBitmapBox.cpp, symbol @SimGui@BitmapBox@read$qqrr8StreamIOii):
```cpp
Persistent::Base::Error BitmapBox::read( StreamIO &sio, int version, int user)
{
   sio.read(&bmaTag);
   return Parent::read(sio, version, user);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== SimGui__GuiCompList__read @ 0x4E9A10
// [carried:vtable-override] SimGui::GuiCompList::read

/* [carried:vtable-override] SimGui::GuiCompList::read */

void SimGui__GuiCompList__read(int param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  (**(code **)(*param_2 + 0x1c))(param_2,8,param_1 + 0x2e0);
  FUN_004e775c(param_1,param_2,param_3,param_4);
  return;
}
```

## target 0x4e99d8 (56 B), twin 0x5c8af8 @SimGui@BitmapBox@read$qqrr8StreamIOii (similarity 1.0)
Twin source (recon/simgui/code/simGuiBitmapBox.cpp, symbol @SimGui@BitmapBox@read$qqrr8StreamIOii):
```cpp
Persistent::Base::Error BitmapBox::read( StreamIO &sio, int version, int user)
{
   sio.read(&bmaTag);
   return Parent::read(sio, version, user);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== SimGui__GuiCompList__write @ 0x4E99D8
// [carried:vtable-override] SimGui::GuiCompList::write

/* [carried:vtable-override] SimGui::GuiCompList::write */

void SimGui__GuiCompList__write(int param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  (**(code **)(*param_2 + 0x18))(param_2,8,param_1 + 0x2e0);
  FUN_004e7718(param_1,param_2,param_3,param_4);
  return;
}
```

## target 0x404988 (87 B), twin 0x57e860 SimPalette::~SimPalette (similarity 1.0)
Twin source (recon/sim/code/simPalette.cpp, symbol @SimPalette@$bdtr$qqrv):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== SimCameraOrbit___SimCameraOrbit @ 0x404988
// [carried:vtable-override] SimCameraOrbit::~SimCameraOrbit

/* [carried:vtable-override] SimCameraOrbit::~SimCameraOrbit */

void SimCameraOrbit___SimCameraOrbit(undefined4 *param_1,uint param_2)

{
  int iVar1;
  
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &PTR_SimNetObject__read_006b5214;
    iVar1 = param_1[0x108];
    if (iVar1 != 0) {
      ResourceManager__unlock(*(undefined4 *)(iVar1 + 0x40),iVar1,0);
      param_1[0x108] = 0;
    }
    SimCollisionImage__vfunc_0(param_1 + 0x80,0);
    FUN_00680b54(param_1,0);
    if ((param_2 & 1) != 0) {
      FUN_00448508();
    }
  }
  return;
}
```

## target 0x4055c8 (23 B), twin 0x674138 SimMarker::onSimImageTransformQuery (similarity 1.0)
Twin source (recon/common/code/simMarker.cpp, symbol @SimMarker@onSimImageTransformQuery$qqrp22SimImageTransformQ):
```cpp
bool SimMarker::onSimImageTransformQuery(SimImageTransformQuery* query)
{
   query->transform = getTransform();
   return true;
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004055c8 @ 0x4055C8

undefined4 FUN_004055c8(int param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = (undefined4 *)(param_1 + 0x94);
  for (iVar1 = 0xd; param_2 = param_2 + 1, iVar1 != 0; iVar1 = iVar1 + -1) {
    *param_2 = *puVar2;
    puVar2 = puVar2 + 1;
  }
  return 1;
}
```

## target 0x4fc40c (72 B), twin 0x57480c @SimCollisionTS3Image@$bctr$qqrv (similarity 1.0)
Twin source (recon/sim/code/simCollisionImages.cpp, symbol @SimCollisionTS3Image@$bctr$qqrv):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004fc40c @ 0x4FC40C
// [code target] call x1

/* [code target] call x1 */

undefined4 * FUN_004fc40c(undefined4 *param_1)

{
  FUN_004f631c(param_1);
  *param_1 = &PTR_FUN_006da6b0;
  param_1[0x1b] = &PTR_Responder__onMouseDown_006da788;
  param_1[0x887] = 0;
  param_1[0x86b] = 3;
  param_1[0x871] = 0;
  *(undefined1 *)(param_1 + 0x872) = 0;
  param_1[0x888] = 0xfffffffd;
  return param_1;
}
```

## target 0x4faedc (18 B), twin 0x56e168 SimTerrain::updateBoundingBox (similarity 1.0)
Twin source (recon/sim/code/simTerrain.cpp, symbol @SimTerrain@getScopeDistance$qqrv):
```cpp
float SimTerrain::getScopeDistance()
{
   float dist = getVisibleDistance() * 1.5f;
   if (sky)
   {
      float skyDist = sky->getVisibleRadius();
      return max(skyDist, dist) + 1.1f;
   }
   return dist + 1.1f;
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004faedc @ 0x4FAEDC
// [code target] call x1

/* [code target] call x1 */

void FUN_004faedc(int param_1)

{
  if (*(int *)(param_1 + 0x1ac) != 0) {
    FUN_004fbfdc(*(int *)(param_1 + 0x1ac));
  }
  return;
}
```

## target 0x4faec8 (18 B), twin 0x56e168 SimTerrain::updateBoundingBox (similarity 1.0)
Twin source (recon/sim/code/simTerrain.cpp, symbol @SimTerrain@getScopeDistance$qqrv):
```cpp
float SimTerrain::getScopeDistance()
{
   float dist = getVisibleDistance() * 1.5f;
   if (sky)
   {
      float skyDist = sky->getVisibleRadius();
      return max(skyDist, dist) + 1.1f;
   }
   return dist + 1.1f;
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004faec8 @ 0x4FAEC8
// [code target] call x2

/* [code target] call x2 */

void FUN_004faec8(int param_1)

{
  if (*(int *)(param_1 + 0x1ac) != 0) {
    FUN_004fbdbc(*(int *)(param_1 + 0x1ac));
  }
  return;
}
```

## target 0x43b1c4 (53 B), twin 0x6a36d4 BayWatch::onIDM_BW_COPY (similarity 1.0)
Twin source (recon/common/code/BayWatch.cpp, symbol @BayWatch@onIDM_BW_COPY$qqrp6HWND__ui):
```cpp
void BayWatch::onIDM_BW_COPY( HWND, UINT )
{
   
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0043b1c4 @ 0x43B1C4
// [code target] call x1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* [code target] call x1 */

void FUN_0043b1c4(void)

{
  return;
}
```

## target 0x43760c (31 B), twin 0x5aa42c MissionEditor::SelectionSet::onDeleteNotify (similarity 1.0)
Twin source (recon/simobjects/code/MissionSelect.cpp, symbol @MissionEditor@SelectionSet@onDeleteNotify$qqrp9SimObject):
```cpp
void MissionEditor::SelectionSet::onDeleteNotify(SimObject* obj)
{
	objectList.removeStable(obj);
	Parent::onDeleteNotify(obj);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== Flyer__onDeleteNotify @ 0x43760C
// [carried:vtable-sibling] Flyer::onDeleteNotify

/* [carried:vtable-sibling] Flyer::onDeleteNotify */

void Flyer__onDeleteNotify(int param_1,undefined4 param_2)

{
  FUN_00440008(param_1 + 0xce4,param_2);
  Vehicle__onDeleteNotify(param_1,param_2);
  return;
}
```

## target 0x4386cc (22 B), twin 0x6972e8 @SimMovingInterior@onSimTimerEvent$qqrpx13SimTimerEvent (similarity 1.0)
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
// ==== Flyer__onSimMessageEvent @ 0x4386CC
// [carried:code-analysis] Flyer::onSimMessageEvent

/* [carried:code-analysis] Flyer::onSimMessageEvent */

undefined1 Flyer__onSimMessageEvent(undefined4 param_1,int param_2)

{
  undefined1 uVar1;
  
  if (*(int *)(param_2 + 0x20) == 1) {
    FUN_0043c3cc();
    return 1;
  }
  uVar1 = FUN_0046ab2c();
  return uVar1;
}
```

## target 0x44fbb4 (34 B), twin 0x5b9044 @SimGui@TextFormat@write$qqrr8StreamIOii (similarity 1.0)
Twin source (recon/simgui/code/SimGuiTextFormat.cpp, symbol @SimGui@TextFormat@write$qqrr8StreamIOii):
```cpp
Persistent::Base::Error TextFormat::write( StreamIO &sio, int a, int b)
{
   return Parent::write(sio, a, b);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== ShapeGroupRep__write @ 0x44FBB4
// [carried:vtable-override] ShapeGroupRep::write

/* [carried:vtable-override] ShapeGroupRep::write */

void ShapeGroupRep__write
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  SimShapeGroupRep__write(param_1,param_2,param_3,param_4);
  return;
}
```

## target 0x44fb90 (34 B), twin 0x5b9044 @SimGui@TextFormat@write$qqrr8StreamIOii (similarity 1.0)
Twin source (recon/simgui/code/SimGuiTextFormat.cpp, symbol @SimGui@TextFormat@write$qqrr8StreamIOii):
```cpp
Persistent::Base::Error TextFormat::write( StreamIO &sio, int a, int b)
{
   return Parent::write(sio, a, b);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== ShapeGroupRep__read @ 0x44FB90
// [carried:vtable-override] ShapeGroupRep::read

/* [carried:vtable-override] ShapeGroupRep::read */

void ShapeGroupRep__read(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4
                        )

{
  SimShapeGroupRep__read(param_1,param_2,param_3,param_4);
  return;
}
```

## target 0x44fb2c (19 B), twin 0x5b4854 Canvas::paint (similarity 1.0)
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
// ==== ShapeGroupRep___removeObject @ 0x44FB2C
// [carried:vtable-override] ShapeGroupRep::_removeObject

/* [carried:vtable-override] ShapeGroupRep::_removeObject */

void ShapeGroupRep___removeObject(undefined4 param_1)

{
  SimShapeGroupRep___addObject(param_1);
  FUN_0044fabc(param_1);
  return;
}
```

## target 0x44fb18 (19 B), twin 0x5b4854 Canvas::paint (similarity 1.0)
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
// ==== ShapeGroupRep___addObject @ 0x44FB18
// [carried:vtable-override] ShapeGroupRep::_addObject

/* [carried:vtable-override] ShapeGroupRep::_addObject */

void ShapeGroupRep___addObject(undefined4 param_1)

{
  SimShapeGroupRep___addObject(param_1);
  FUN_0044fabc(param_1);
  return;
}
```

