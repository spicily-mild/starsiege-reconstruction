# Twin job job08 (job08:darkstar/Sim/code/netCSDelegate.cpp): 22 functions, 846 B

Goal: for each target below, write C++ in `work/twins/job08/code/job08.cpp` that compiles to the same code as retail.
Each target has a twin that is already reconstructed (BSim similarity given): copy the twin, then change class, names and
offsets to what the target decompilation shows. Declare only what you need (a minimal class with the members at the right
offsets is fine: pad with `char _pad[N];`). Use `__fastcall` free functions or class methods as the twin does.
Test ONE function: `.venv/bin/python -I scripts/try_func.py work/twins/job08/code/job08.cpp SYMBOL-SUBSTRING 0xADDR SIZE`
(SAME-SHAPE = done; DIFF = read the first hunk and fix; at most 4 tries per function, then move on).
Rules: never edit recon/, tools/ or docs/; no inline asm or __emit__; names you invent are guesses.
When done, append one line per target to work/twins/results.csv: `addr,job,verdict,tries,similarity,guessed_name`.

## target 0x50b8a0 (52 B), twin 0x55e5d4 @FileRStream@$bctr$qqrv (similarity 1.0)
Twin source (recon/core/code/filrstrm.cpp, symbol @FileRStream@$bctr$qqrv):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0050b8a0 @ 0x50B8A0
// [code target] call x2

/* [code target] call x2 */

undefined4 * FUN_0050b8a0(undefined4 *param_1)

{
  FUN_0050c968(param_1);
  *param_1 = &PTR_FUN_006dcec8;
  param_1[0x1b] = &PTR_FUN_006dcfdc;
  param_1[0x6c] = 0x224d6;
  *(undefined1 *)(param_1 + 0x6d) = 1;
  param_1[0x9e] = 0;
  return param_1;
}
```

## target 0x50b36c (29 B), twin 0x5c051c @SimGui@BitmapCtrl@onAdd$qqrv (similarity 1.0)
Twin source (recon/simgui/code/simGuiBitmapCtrl.cpp, symbol @SimGui@BitmapCtrl@onAdd$qqrv):
```cpp
bool BitmapCtrl::onAdd()
{
   if(!Parent::onAdd())
      return false;

   setBitmap();
   return true;
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0050b36c @ 0x50B36C
// [vtable] SimGui::HudBitmapCtrl slot 13

/* [vtable] SimGui::HudBitmapCtrl slot 13 */

undefined4 FUN_0050b36c(undefined4 param_1)

{
  char cVar1;
  
  cVar1 = FUN_0050c378(param_1);
  if (cVar1 == '\0') {
    return 0;
  }
  FUN_0050b39c(param_1);
  return 1;
}
```

## target 0x45b6c0 (79 B), twin 0x6912a8 SimStarField::~SimStarField (similarity 1.0)
Twin source (recon/simobjects/code/simStarField.cpp, symbol ?):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0045b6c0 @ 0x45B6C0
// [vtable] SimGui::HudMtrCtrl slot 7

/* [vtable] SimGui::HudMtrCtrl slot 7 */

void FUN_0045b6c0(int param_1,uint param_2)

{
  if (param_1 != 0) {
    FUN_006b00c4();
    FUN_005146a4(param_1 + 0x238,2);
    Control__Control(param_1,0);
    if ((param_2 & 1) != 0) {
      FUN_00448508();
    }
  }
  return;
}
```

## target 0x45b1bc (79 B), twin 0x6912a8 SimStarField::~SimStarField (similarity 1.0)
Twin source (recon/simobjects/code/simStarField.cpp, symbol ?):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0045b1bc @ 0x45B1BC
// [vtable] SimGui::HudMtrChatRecieve slot 7

/* [vtable] SimGui::HudMtrChatRecieve slot 7 */

void FUN_0045b1bc(int param_1,uint param_2)

{
  if (param_1 != 0) {
    FUN_006b00c4();
    FUN_005146a4(param_1 + 0x238,2);
    Control__Control(param_1,0);
    if ((param_2 & 1) != 0) {
      FUN_00448508();
    }
  }
  return;
}
```

## target 0x4c3e08 (56 B), twin 0x5c8af8 @SimGui@BitmapBox@read$qqrr8StreamIOii (similarity 1.0)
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
// ==== SimGui__GuiIRCTextEdit__write @ 0x4C3E08
// [carried:vtable-override] SimGui::GuiIRCTextEdit::write

/* [carried:vtable-override] SimGui::GuiIRCTextEdit::write */

void SimGui__GuiIRCTextEdit__write(int param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  (**(code **)(*param_2 + 0x18))(param_2,1,param_1 + 0x45c);
  FUN_005bfe8c(param_1,param_2,param_3,param_4);
  return;
}
```

## target 0x4c285c (23 B), twin 0x5a9284 @SimLight@processEvent$qqrpx8SimEvent (similarity 1.0)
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
// ==== FUN_004c285c @ 0x4C285C
// [vtable] SimGui::GuiIRCJoinControl slot 8

/* [vtable] SimGui::GuiIRCJoinControl slot 8 */

void FUN_004c285c(undefined4 param_1,int param_2)

{
  if (*(int *)(param_2 + 4) == 0x401) {
    FUN_004c2784();
    return;
  }
  Parent__processEvent();
  return;
}
```

## target 0x4dbf80 (78 B), twin 0x5c08d8 PaletteCtrl::read (similarity 1.0)
Twin source (recon/simgui/code/simGuiPaletteCtrl.cpp, symbol @SimGui@PaletteCtrl@read$qqrr8StreamIOii):
```cpp
Persistent::Base::Error PaletteCtrl::read( StreamIO &sio, int version, int user)
{
   Inspect_Str temp;

   sio.read(&palTag);
   sio.read(Inspect::MAX_STRING_LEN + 1, temp);

   return Parent::read(sio, version, user);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004dbf80 @ 0x4DBF80
// [vtable] SimGui::GuiYNButton slot 0

/* [vtable] SimGui::GuiYNButton slot 0 */

void FUN_004dbf80(int param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  (**(code **)(*param_2 + 0x1c))(param_2,4,param_1 + 0x2e0);
  (**(code **)(*param_2 + 0x1c))(param_2,4,param_1 + 0x2e4);
  FUN_005c102c(param_1,param_2,param_3,param_4);
  return;
}
```

## target 0x4f52f4 (34 B), twin 0x5cd490 @SimGui@ComboPopUp@onRender$qqrp10GFXSurface7Point2Irx5Box2I (similarity 1.0)
Twin source (recon/simgui/code/simGuiComboBox.cpp, symbol @SimGui@ComboPopUp@onRender$qqrp10GFXSurface7Point2Irx5Box2I):
```cpp
void ComboPopUp::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   renderChildControls(sfc, offset, updateRect);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004f52f4 @ 0x4F52F4
// [vtable] SimGui::GuiChatRecieve slot 30

/* [vtable] SimGui::GuiChatRecieve slot 30 */

void FUN_004f52f4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  Control__renderChildControls(param_1,param_2,param_3,param_4,param_5);
  return;
}
```

## target 0x4f59d8 (22 B), twin 0x66f2f8 EventManager::onDeleteNotify (similarity 1.0)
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
// ==== FUN_004f59d8 @ 0x4F59D8
// [vtable] SimGui::GuiChatController slot 18

/* [vtable] SimGui::GuiChatController slot 18 */

void FUN_004f59d8(int param_1,int param_2)

{
  if (param_2 == *(int *)(param_1 + 0x1ac)) {
    *(undefined4 *)(param_1 + 0x1ac) = 0;
  }
  SimSet__onDeleteNotify();
  return;
}
```

## target 0x4f59c0 (22 B), twin 0x66f2f8 EventManager::onDeleteNotify (similarity 1.0)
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
// ==== FUN_004f59c0 @ 0x4F59C0
// [vtable] SimGui::GuiChatController slot 24

/* [vtable] SimGui::GuiChatController slot 24 */

void FUN_004f59c0(int param_1,int param_2)

{
  if (param_2 == *(int *)(param_1 + 0x1ac)) {
    *(undefined4 *)(param_1 + 0x1ac) = 0;
  }
  FUN_005ba634();
  return;
}
```

## target 0x45c4d8 (20 B), twin 0x57f2d4 @SimIdGenerator@reset$qqrv (similarity 1.0)
Twin source (recon/sim/code/simBase.cpp, symbol @SimIdGenerator@reset$qqrv):
```cpp
void SimIdGenerator::reset()
{
   idBlockBase = 0;
   idBlockLimit= 0;
   nextId = 0;
   pool.clear();
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0045c4d8 @ 0x45C4D8
// [code target] call x1

/* [code target] call x1 */

void FUN_0045c4d8(undefined4 *param_1)

{
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  return;
}
```

## target 0x45c3bc (20 B), twin 0x66565c IRCClient::processEvent (similarity 1.0)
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
// ==== DustManager__processEvent @ 0x45C3BC
// [carried:vtable-override] DustManager::processEvent

/* [carried:vtable-override] DustManager::processEvent */

undefined4 DustManager__processEvent(undefined4 param_1,int param_2)

{
  undefined4 uVar1;
  
  if (*(int *)(param_2 + 4) == 0x40a) {
    uVar1 = FUN_0045c2a0();
    return uVar1;
  }
  return 0;
}
```

## target 0x45c3a8 (19 B), twin 0x6a37d0 BayWatch::processQuery (similarity 1.0)
Twin source (recon/common/code/BayWatch.cpp, symbol @BayWatch@processQuery$qqrp8SimQuery):
```cpp
bool BayWatch::processQuery( SimQuery* query )
{
   switch ( query->type )
   {
      onQuery( SimInputPriorityQuery );
   }
   return ( false );
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== DustManager__processQuery @ 0x45C3A8
// [carried:vtable-override] DustManager::processQuery

/* [carried:vtable-override] DustManager::processQuery */

undefined4 DustManager__processQuery(undefined4 param_1,int *param_2)

{
  undefined4 uVar1;
  
  if (*param_2 == 0x402) {
    uVar1 = FUN_0045bf88();
    return uVar1;
  }
  return 0;
}
```

## target 0x45bc90 (19 B), twin 0x5b4854 Canvas::paint (similarity 1.0)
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
// ==== DustManager__onRemove @ 0x45BC90
// [carried:vtable-sibling] DustManager::onRemove

/* [carried:vtable-sibling] DustManager::onRemove */

void DustManager__onRemove(undefined4 param_1)

{
  FUN_0045c3d0(param_1);
  SimContainer__onRemove(param_1);
  return;
}
```

## target 0x493fe8 (77 B), twin 0x6a36d4 BayWatch::onIDM_BW_COPY (similarity 1.0)
Twin source (recon/common/code/BayWatch.cpp, symbol @BayWatch@onIDM_BW_COPY$qqrp6HWND__ui):
```cpp
void BayWatch::onIDM_BW_COPY( HWND, UINT )
{
   
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== ESBeam__SimNetObject_vfunc_23 @ 0x493FE8
// [carried:vtable-slot] ESBeam::SimNetObject_vfunc_23

/* [carried:vtable-slot] ESBeam::SimNetObject_vfunc_23 */

void ESBeam__SimNetObject_vfunc_23(void)

{
  return;
}
```

## target 0x4e250c (51 B), twin 0x55ddfc @BlockStream@$bctr$qqrv (similarity 1.0)
Twin source (recon/core/code/blkstrm.cpp, symbol @BlockStream@$bctr$qqrv):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004e250c @ 0x4E250C
// [code target] call x3

/* [code target] call x3 */

undefined4 * FUN_004e250c(undefined4 *param_1)

{
  FUN_005bafcc(param_1);
  *param_1 = &PTR_Control__read_006d784c;
  param_1[0x1b] = &PTR_Responder__onMouseDown_006d792c;
  param_1[0x6b] = 0;
  param_1[0x6e] = 0;
  param_1[0x6d] = 0;
  return param_1;
}
```

## target 0x4e1fe4 (23 B), twin 0x5a9284 @SimLight@processEvent$qqrpx8SimEvent (similarity 1.0)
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
// ==== SimGui__SmackerCtrl__processEvent @ 0x4E1FE4
// [carried:vtable-override] SimGui::SmackerCtrl::processEvent

/* [carried:vtable-override] SimGui::SmackerCtrl::processEvent */

void SimGui__SmackerCtrl__processEvent(undefined4 param_1,int param_2)

{
  if (*(int *)(param_2 + 4) == 0x401) {
    FUN_004e1ffc();
    return;
  }
  Parent__processEvent();
  return;
}
```

## target 0x4ddc88 (39 B), twin 0x5ccd60 @SimGui@Slider@onKeyRepeat$qqrrx12SimGui@Event (similarity 1.0)
Twin source (recon/simgui/code/simGuiSlider.cpp, symbol @SimGui@Slider@onKeyRepeat$qqrrx12SimGui@Event):
```cpp
void Slider::onKeyRepeat(const Event &event)
{
   setUpdate();
   if (onKeyLine(event))
      return;

   Parent::onKeyRepeat(event);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004ddc88 @ 0x4DDC88
// [vtable] SimGui::GuiSlider slot 62

/* [vtable] SimGui::GuiSlider slot 62 */

void FUN_004ddc88(int param_1,undefined4 param_2)

{
  char cVar1;
  
  Control__setUpdate(param_1);
  cVar1 = FUN_004ddcb0(param_1,param_2);
  if (cVar1 == '\0') {
    Responder__onKeyRepeat(param_1 + 0x6c,param_2);
  }
  return;
}
```

## target 0x4dde90 (35 B), twin 0x5cce8c @SimGui@Slider@onMouseRepeat$qqrrx12SimGui@Event (similarity 1.0)
Twin source (recon/simgui/code/simGuiSlider.cpp, symbol @SimGui@Slider@onMouseRepeat$qqrrx12SimGui@Event):
```cpp
void Slider::onMouseRepeat(const Event &event)
{
   onMousePage(event);
   setUpdate();
   Parent::onMouseRepeat(event);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004dde90 @ 0x4DDE90
// [vtable] SimGui::GuiSlider slot 64

/* [vtable] SimGui::GuiSlider slot 64 */

void FUN_004dde90(int param_1,undefined4 param_2)

{
  FUN_004ddeb4(param_1,param_2);
  Control__setUpdate(param_1);
  Responder__onMouseRepeat(param_1 + 0x6c,param_2);
  return;
}
```

## target 0x66c734 (33 B), twin 0x5d85e0 @CMDerror$qpce (similarity 1.0)
Twin source (recon/console/code/scan.cpp, symbol @CMDerror$qpce):
```cpp
void CMDerror(char * s, ...)
{
   s;
   CMDConsole::getLocked()->printf("****************************************************************** %s Line: %d - SYNTAX ERROR.",
      fileName, lineIndex);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== CSDelegate__onConnectionRejected @ 0x66C734
// [carried:verified] CSDelegate::onConnectionRejected

/* [carried:verified] CSDelegate::onConnectionRejected */

void CSDelegate__onConnectionRejected(void)

{
  CMDConsole__getLocked();
  CMDConsole__dbprintf();
  return;
}
```

## target 0x66c1b0 (19 B), twin 0x5b4854 Canvas::paint (similarity 1.0)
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
// ==== CSDelegate__onConnectionError @ 0x66C1B0
// [carried:verified] CSDelegate::onConnectionError

/* [carried:verified] CSDelegate::onConnectionError */

void CSDelegate__onConnectionError(undefined4 param_1,undefined4 param_2)

{
  PacketStream__disconnect(param_2);
  SimObject__deleteObject(param_2);
  return;
}
```

## target 0x66da7c (17 B), twin 0x55f3f4 @LZHRStream@write$qqripxv (similarity 1.0)
Twin source (recon/core/code/lzhrstrm.cpp, symbol @LZHRStream@write$qqripxv):
```cpp
Bool LZHRStream::write(int, const void*)
{
	AssertFatal(0,"LZHRStream::write: Can on read from LZHRStream.");
   strm_status = STRM_ILLEGAL_CALL;
   return FALSE;
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== CSDelegate__getGameInfo @ 0x66DA7C
// [carried:verified] CSDelegate::getGameInfo

/* [carried:verified] CSDelegate::getGameInfo */

undefined4 CSDelegate__getGameInfo(undefined4 param_1,int param_2)

{
  *(undefined4 *)(param_2 + 0x108) = 0;
  return 0;
}
```

