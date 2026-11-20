# Twin job job07 (job07:class:SimActionEvent+SimActionEvent::Persistent+SimActionMap::Persistent+SimActionMap+SimActionHandler): 20 functions, 893 B

Goal: for each target below, write C++ in `work/twins/job07/code/job07.cpp` that compiles to the same code as retail.
Each target has a twin that is already reconstructed (BSim similarity given): copy the twin, then change class, names and
offsets to what the target decompilation shows. Declare only what you need (a minimal class with the members at the right
offsets is fine: pad with `char _pad[N];`). Use `__fastcall` free functions or class methods as the twin does.
Test ONE function: `.venv/bin/python -I scripts/try_func.py work/twins/job07/code/job07.cpp SYMBOL-SUBSTRING 0xADDR SIZE`
(SAME-SHAPE = done; DIFF = read the first hunk and fix; at most 4 tries per function, then move on).
Rules: never edit recon/, tools/ or docs/; no inline asm or __emit__; names you invent are guesses.
When done, append one line per target to work/twins/results.csv: `addr,job,verdict,tries,similarity,guessed_name`.

## target 0x4616dc (56 B), twin 0x421288 PlayerSuicideEvent::pack (similarity 1.0)
Twin source (recon/program/code/PlayerManager_p1.cpp, symbol @PlayerSuicideEvent@pack$qqrp10SimManagerp16Net@PacketStream):
```cpp
void PlayerSuicideEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   bs->write(playerId);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== SplineUpdateEvent__pack @ 0x4616DC
// [carried:vtable-override] SplineUpdateEvent::pack

/* [carried:vtable-override] SplineUpdateEvent::pack */

void SplineUpdateEvent__pack(int param_1,undefined4 param_2,undefined4 param_3,int *param_4)

{
  undefined4 local_c;
  undefined4 local_8;
  
  local_8 = param_3;
  SimEvent__pack(param_1,param_2,param_3,param_4);
  local_c = *(undefined4 *)(param_1 + 0x20);
  (**(code **)(*param_4 + 0x18))(param_4,4,&local_c);
  return;
}
```

## target 0x461714 (49 B), twin 0x421254 PlayerSuicideEvent::unpack (similarity 1.0)
Twin source (recon/program/code/PlayerManager_p1.cpp, symbol @PlayerSuicideEvent@unpack$qqrp10SimManagerp16Net@PacketStre):
```cpp
void PlayerSuicideEvent::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   bs->read(&playerId);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== SplineUpdateEvent__unpack @ 0x461714
// [carried:vtable-override] SplineUpdateEvent::unpack

/* [carried:vtable-override] SplineUpdateEvent::unpack */

void SplineUpdateEvent__unpack(int param_1,undefined4 param_2,undefined4 param_3,int *param_4)

{
  SimEvent__unpackAddress(param_1,param_2,param_3,param_4);
  (**(code **)(*param_4 + 0x1c))(param_4,4,param_1 + 0x20);
  return;
}
```

## target 0x49a170 (65 B), twin 0x42242c HudMapViewOffsetEvent::pack (similarity 1.0)
Twin source (recon/program/code/PlayerManager_e5.cpp, symbol @HudMapViewOffsetEvent@pack$qqrp10SimManagerp16Net@PacketStr):
```cpp
void HudMapViewOffsetEvent::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   bs->write(offset.x);
   bs->write(offset.y);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== WeaponArrayMountEvent__pack @ 0x49A170
// [carried:vtable-override] WeaponArrayMountEvent::pack

/* [carried:vtable-override] WeaponArrayMountEvent::pack */

void WeaponArrayMountEvent__pack(int param_1,undefined4 param_2,undefined4 param_3,int *param_4)

{
  undefined4 local_c;
  undefined4 local_8;
  
  local_8 = *(undefined4 *)(param_1 + 0x20);
  (**(code **)(*param_4 + 0x18))(param_4,4,&local_8);
  local_c = *(undefined4 *)(param_1 + 0x24);
  (**(code **)(*param_4 + 0x18))(param_4,4,&local_c);
  return;
}
```

## target 0x49a5f0 (37 B), twin 0x5d44b0 CMDConsole::addConsumer (similarity 1.0)
Twin source (recon/console/code/console.cpp, symbol @CMDConsole@addConsumer$qqrp11CMDConsumer):
```cpp
void CMDConsole::addConsumer(CMDConsumer *consumer)
{
   consumerList.push_back(consumer);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0049a5f0 @ 0x49A5F0
// [code target] call x1

/* [code target] call x1 */

void FUN_0049a5f0(int param_1,undefined4 param_2)

{
  int *piVar1;
  
  piVar1 = (int *)(param_1 + 4);
  *piVar1 = *piVar1 + 1;
  if (*(int *)(param_1 + 8) < *piVar1) {
    FUN_004974ec(piVar1,*piVar1);
  }
  *(undefined4 *)(*(int *)(param_1 + 0x10) + -4 + *piVar1 * 4) = param_2;
  return;
}
```

## target 0x4add14 (56 B), twin 0x5fc164 ITRMissionLighting::ITRLighting_vfunc_7 (similarity 1.0)
Twin source (recon/interior/code/itrlighting.cpp, symbol @ITRMissionLighting@$bdtr$qqrv):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== DropPod___DropPod @ 0x4ADD14
// [carried:vtable-override] DropPod::~DropPod

/* [carried:vtable-override] DropPod::~DropPod */

void DropPod___DropPod(undefined4 *param_1,uint param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &PTR_SimNetObject__read_006c95b4;
    FUN_0058be6c(param_1 + 0x16,2);
    SimObject__SimObject(param_1,0);
    if ((param_2 & 1) != 0) {
      FUN_00448508();
    }
  }
  return;
}
```

## target 0x4ae19c (23 B), twin 0x5a9284 @SimLight@processEvent$qqrpx8SimEvent (similarity 1.0)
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
// ==== DropPod__processEvent @ 0x4AE19C
// [carried:vtable-override] DropPod::processEvent

/* [carried:vtable-override] DropPod::processEvent */

void DropPod__processEvent(undefined4 param_1,int param_2)

{
  if (*(int *)(param_2 + 4) == 0x40a) {
    FUN_004ae1b4();
    return;
  }
  SimObject__processEvent();
  return;
}
```

## target 0x4adfbc (22 B), twin 0x66f2f8 EventManager::onDeleteNotify (similarity 1.0)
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
// ==== DropPod__onDeleteNotify @ 0x4ADFBC
// [carried:vtable-sibling] DropPod::onDeleteNotify

/* [carried:vtable-sibling] DropPod::onDeleteNotify */

void DropPod__onDeleteNotify(int param_1,int param_2)

{
  if (param_2 == *(int *)(param_1 + 0x90)) {
    *(undefined4 *)(param_1 + 0x90) = 0;
  }
  FUN_0057f7bc();
  return;
}
```

## target 0x47a850 (100 B), twin 0x674528 SimSoundSource::~SimSoundSource (similarity 1.0)
Twin source (recon/common/code/simSoundSource.cpp, symbol ?):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0047a850 @ 0x47A850
// [vtable] SimDropPoint slot 7

/* [vtable] SimDropPoint slot 7 */

void FUN_0047a850(int param_1,uint param_2)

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

## target 0x628544 (61 B), twin 0x633158 glAccum (similarity 1.0)
Twin source (recon/gfx/code/glLoader.cpp, symbol glAccum):
```cpp
void APIENTRY glAccum (GLenum op, GLfloat value)
{
   GLV.glAccum (op,value);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_00628544 @ 0x628544
// [code target] .data pointer x1

/* [code target] .data pointer x1 */

void FUN_00628544(void)

{
  (*DAT_00701ab4)();
  return;
}
```

## target 0x626e3c (39 B), twin 0x636fe0 GFXCDSSurface::setSurfaceAlphaBlend (similarity 1.0)
Twin source (recon/gfx/code/g_cds.cpp, symbol @GFXCDSSurface@setSurfaceAlphaBlend$qqrp6ColorFf):
```cpp
void GFXCDSSurface::setSurfaceAlphaBlend(ColorF *color, float alpha)
{
   alphaColor = *color;
   alphaBlend = alpha;
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== Surface__setSurfaceAlphaBlend @ 0x626E3C
// [carried:verified] Surface::setSurfaceAlphaBlend

/* [carried:verified] Surface::setSurfaceAlphaBlend */

void Surface__setSurfaceAlphaBlend
               (int param_1,undefined4 *param_2,undefined4 param_3,undefined4 param_4)

{
  *(undefined4 *)(param_1 + 0x7c) = *param_2;
  *(undefined4 *)(param_1 + 0x80) = param_2[1];
  *(undefined4 *)(param_1 + 0x84) = param_2[2];
  *(undefined4 *)(param_1 + 0x88) = param_4;
  return;
}
```

## target 0x500538 (53 B), twin 0x5c7a10 @SimGui@TSControl@inspectWrite$qqrp7Inspect (similarity 1.0)
Twin source (recon/simgui/code/simGuiTSCtrl.cpp, symbol @SimGui@TSControl@inspectWrite$qqrp7Inspect):
```cpp
void TSControl::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);

   insp->write(IDITG_PRODUCE_3D_EVENTS, produce3DMouseEvents);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_00500538 @ 0x500538
// [vtable] SimGui::GuiHiddenButton slot 12

/* [vtable] SimGui::GuiHiddenButton slot 12 */

void FUN_00500538(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 local_c;
  
  local_c = param_3;
  ActiveCtrl__inspectWrite(param_1,param_2);
  local_c = CONCAT31(local_c._1_3_,*(undefined1 *)(param_1 + 0x1bc));
  FUN_00591e98(param_2,5,0x62251,&local_c,1);
  return;
}
```

## target 0x50050c (44 B), twin 0x5c7a48 @SimGui@TSControl@inspectRead$qqrp7Inspect (similarity 1.0)
Twin source (recon/simgui/code/simGuiTSCtrl.cpp, symbol @SimGui@TSControl@inspectRead$qqrp7Inspect):
```cpp
void TSControl::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);

   insp->read(IDITG_PRODUCE_3D_EVENTS, produce3DMouseEvents);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0050050c @ 0x50050C
// [vtable] SimGui::GuiHiddenButton slot 11

/* [vtable] SimGui::GuiHiddenButton slot 11 */

void FUN_0050050c(int param_1,undefined4 param_2)

{
  FUN_005bcf1c(param_1,param_2);
  FUN_00592090(param_2,5,0x62251,param_1 + 0x1bc,1);
  return;
}
```

## target 0x4657bc (45 B), twin 0x6a36e0 BayWatch::onIDM_BW_DEBUG (similarity 1.0)
Twin source (recon/common/code/BayWatch.cpp, symbol @BayWatch@onIDM_BW_DEBUG$qqrp6HWND__ui):
```cpp
void BayWatch::onIDM_BW_DEBUG( HWND, UINT )
{
   DebugBreak();      
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004657bc @ 0x4657BC
// [code target] call x2

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* [code target] call x2 */

void FUN_004657bc(void)

{
  FUN_006adc90();
  return;
}
```

## target 0x465818 (34 B), twin 0x6a36e0 BayWatch::onIDM_BW_DEBUG (similarity 1.0)
Twin source (recon/common/code/BayWatch.cpp, symbol @BayWatch@onIDM_BW_DEBUG$qqrp6HWND__ui):
```cpp
void BayWatch::onIDM_BW_DEBUG( HWND, UINT )
{
   DebugBreak();      
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_00465818 @ 0x465818
// [code target] call x4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* [code target] call x4 */

void FUN_00465818(void)

{
  FUN_00465738();
  return;
}
```

## target 0x466fd4 (18 B), twin 0x5e2c20 @HiresLightMap@$bctr$qqrv (similarity 1.0)
Twin source (recon/terrain/code/grdHRLM.cpp, symbol @HiresLightMap@$bctr$qqrv):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_00466fd4 @ 0x466FD4

int FUN_00466fd4(int param_1)

{
  FUN_0055dcb8(param_1);
  *(undefined1 *)(param_1 + 0x18) = 0;
  return param_1;
}
```

## target 0x484658 (96 B), twin 0x6a36d4 BayWatch::onIDM_BW_COPY (similarity 1.0)
Twin source (recon/common/code/BayWatch.cpp, symbol @BayWatch@onIDM_BW_COPY$qqrp6HWND__ui):
```cpp
void BayWatch::onIDM_BW_COPY( HWND, UINT )
{
   
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_00484658 @ 0x484658
// [code target] call x2

/* [code target] call x2 */

void FUN_00484658(void)

{
  return;
}
```

## target 0x58b0c0 (27 B), twin 0x66eb44 PacketStream::onDeleteNotify (similarity 1.0)
Twin source (recon/sim/code/netPacketStream.cpp, symbol @Net@PacketStream@onDeleteNotify$qqrp9SimObject):
```cpp
void PacketStream::onDeleteNotify(SimObject *obj)
{
   ClearNotifies((PacketStreamClient *) obj);
   Parent::onDeleteNotify(obj);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== SimActionHandler__onDeleteNotify @ 0x58B0C0
// [carried:vtable-sibling] SimActionHandler::onDeleteNotify

/* [carried:vtable-sibling] SimActionHandler::onDeleteNotify */

void SimActionHandler__onDeleteNotify(undefined4 param_1,undefined4 param_2)

{
  FUN_0058b3a8(param_1,param_2);
  FUN_0057f7bc(param_1,param_2);
  return;
}
```

## target 0x58b0f0 (24 B), twin 0x58f0d0 SimGame::vfunc_6 (similarity 1.0)
Twin source (recon/sim/code/simGame.cpp, symbol @SimGame@processQuery$qqrp8SimQuery):
```cpp
bool SimGame::processQuery(SimQuery *query)
{
   if (query->type == SimInputPriorityQueryType)
   {
      SimInputPriorityQuery *q = (SimInputPriorityQuery*)query;
         q->priority = SI_PRIORITY_FILTER;
      return (true);
   }
   return false;
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== SimActionHandler__processQuery @ 0x58B0F0
// [carried:vtable-override] SimActionHandler::processQuery

/* [carried:vtable-override] SimActionHandler::processQuery */

undefined4 SimActionHandler__processQuery(undefined4 param_1,int *param_2)

{
  if (*param_2 == 0x409) {
    param_2[1] = 2000;
    return 1;
  }
  return 0;
}
```

## target 0x58b0a8 (24 B), twin 0x5cc84c @SimGui@TextWrap@onRemove$qqrv (similarity 1.0)
Twin source (recon/simgui/code/simGuiTextWrap.cpp, symbol @SimGui@TextWrap@onRemove$qqrv):
```cpp
void TextWrap::onRemove()
{
   setText(NULL);

   Parent::onRemove();
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== SimActionHandler__onAdd @ 0x58B0A8
// [carried:vtable-sibling] SimActionHandler::onAdd

/* [carried:vtable-sibling] SimActionHandler::onAdd */

void SimActionHandler__onAdd(undefined4 param_1)

{
  SimObject__addToSet(param_1,0x19);
  SimObject__vfunc_13(param_1);
  return;
}
```

## target 0x58b0dc (20 B), twin 0x66565c IRCClient::processEvent (similarity 1.0)
Twin source (recon/common/code/ircClient.cpp, symbol @IRCClient@processEvent$qqrpx8SimEvent):
```cpp
bool IRCClient::processEvent(const SimEvent* event)
{
   switch (event->type)
   {
      onEvent(SimFrameEndNotifyEvent);
      default:
         return (false);
   }
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== SimActionHandler__processEvent @ 0x58B0DC
// [carried:vtable-override] SimActionHandler::processEvent

/* [carried:vtable-override] SimActionHandler::processEvent */

undefined4 SimActionHandler__processEvent(undefined4 param_1,int param_2)

{
  undefined4 uVar1;
  
  if (*(int *)(param_2 + 4) == 0x416) {
    uVar1 = FUN_0058af58();
    return uVar1;
  }
  return 0;
}
```

