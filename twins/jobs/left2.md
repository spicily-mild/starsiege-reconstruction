# Twin job left2: 40 leftovers of the haiku jobs job06, job08, job09, job10, job11, job12 (sonnet pass)

Goal and rules as in any twin job (your agent instructions). Write `work/twins/left2/code/left2.cpp` and test with
`.venv/bin/python -I scripts/try_func.py work/twins/left2/code/left2.cpp SYMBOL-SUBSTRING 0xADDR SIZE`.
Each target was tried by a cheaper agent: its best attempt is in `work/twins/<job>/code/<job>.cpp` (search for the guessed name);
start from it. The decompilation can be wrong (float code shown as an empty stub or a thunk): when the DIFF shows code the
decompilation lacks, read the retail code with `.venv/bin/python -I scripts/retdis.py 0xADDR SIZE` and write from that.
If a DIFF remains only at the very end, retry with a size up to 12 B larger (float constants after ret).
Append results with job `left2` to work/twins/results.csv. At most 4 tries per target.

Earlier: job06, DIFF, 4 tries, 56.8%, name SimCameraWaypoint::~SimCameraWaypoint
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

Earlier: job06, DIFF, 4 tries, 71.7%, name EditNet::removeNode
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

Earlier: job06, DIFF, 4 tries, 68.6%, name SimCameraOrbit::~SimCameraOrbit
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

Earlier: job06, DIFF, 3 tries, 78.8%, name SimCollisionTS3Image::SimCollisionTS3Image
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

Earlier: job06, DIFF, 3 tries, 50.0%, name SimTerrainSky::callFirst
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

Earlier: job06, DIFF, 2 tries, 50.0%, name SimTerrainSky::callSecond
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

Earlier: job06, DIFF, 3 tries, 53.3%, name ShapeGroupRep::write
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

Earlier: job06, DIFF, 1 tries, 53.3%, name ShapeGroupRep::read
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

Earlier: job08, DIFF, 2 tries, 85.7%, name FileRStream_g::FileRStream_g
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

Earlier: job08, DIFF, 1 tries, 84.0%, name StarField_g::~StarField_g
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

Earlier: job08, DIFF, 1 tries, 84.0%, name HudMtrChat_g::~HudMtrChat_g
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

Earlier: job08, DIFF, 1 tries, 75.8%, name PaletteCtrl_g::read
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

Earlier: job08, DIFF, 2 tries, 74.1%, name ComboPopUp_g::onRender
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

Earlier: job08, DIFF, 3 tries, 71.4%, name DustManager_g::processEvent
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

Earlier: job08, DIFF, 3 tries, 71.4%, name DustManager_g::processQuery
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

Earlier: job08, DIFF, 3 tries, 44.4%, name ESBeam_g::slot23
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

Earlier: job08, DIFF, 1 tries, 75.0%, name BlockStream_g::BlockStream_g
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

Earlier: job08, DIFF, 1 tries, 50.0%, name CMDerror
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

Earlier: job08, DIFF, 2 tries, 50.0%, name CSDelegate_g::getGameInfo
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

Earlier: job09, DIFF, 4 tries, 53.3%, name SimGui::HudTitleWin::write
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

Earlier: job09, DIFF, 4 tries, 53.3%, name SimGui::HudTitleWin::write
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

Earlier: job09, DIFF, 4 tries, 53.3%, name ESDropPointGroup::write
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

Earlier: job09, DIFF, 4 tries, 53.3%, name ESDropPointGroup::read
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

Earlier: job09, DIFF, 4 tries, 31.6%, name SimGui::ArrayCtrl::onKeyRepeat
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

Earlier: job09, DIFF, 3 tries, 11.1%, name BayWatch::onIDM_BW_COPY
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

Earlier: job09, DIFF, 4 tries, 50.0%, name SimMovingInterior::onSimTimerEvent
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

Earlier: job09, DIFF, 4 tries, 52.6%, name SimGui::ProgressCtrl::ProgressCtrl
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

Earlier: job09, DIFF, 3 tries, 59.5%, name ToolPlugin::ListBox::addItem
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

Earlier: job09, DIFF, 3 tries, 66.7%, name ToolPlugin::EditBox::setTexts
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

Earlier: job09, DIFF, 3 tries, 75.0%, name SimCameraEasy::processQuery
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

Earlier: job09, DIFF, 3 tries, 72.7%, name GFXPalette::stripQuantizationInfo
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

Earlier: job09, DIFF, 3 tries, 87.0%, name ESBeam::processEvent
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

Earlier: job09, DIFF, 3 tries, 76.9%, name ESBeam::processQuery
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

Earlier: job09, DIFF, 3 tries, 48.3%, name HostilitiesChangedEvent::unpack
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

Earlier: job10, DIFF, 3 tries, 35.9%, name J10C407854::check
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

Earlier: job10, DIFF, 3 tries, 50%, name J10H48cf30::sendf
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

Earlier: job10, DIFF, 3 tries, 81.5%, name J10N557d4c::J10N557d4c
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

Earlier: job10, DIFF, 4 tries, 70.6%, name J10T430318::onSimTimerEvent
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

Earlier: job12, DIFF, 4 tries, 71.4%, name J12Snd::processEvent
## target 0x54ee30 (20 B), twin 0x66565c IRCClient::processEvent (similarity 1.0)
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
// ==== SimSoundCockpit__processEvent @ 0x54EE30
// [carried:vtable-override] SimSoundCockpit::processEvent

/* [carried:vtable-override] SimSoundCockpit::processEvent */

undefined4 SimSoundCockpit__processEvent(undefined4 param_1,int param_2)

{
  undefined4 uVar1;
  
  if (*(int *)(param_2 + 4) == 0x420) {
    uVar1 = FUN_0054ef0c();
    return uVar1;
  }
  return 0;
}
```

Earlier: job12, DIFF, 4 tries, 14.3%, name J12C5::onActivate
## target 0x4bec80 (18 B), twin 0x6a36e0 BayWatch::onIDM_BW_DEBUG (similarity 1.0)
Twin source (recon/common/code/BayWatch.cpp, symbol @BayWatch@onIDM_BW_DEBUG$qqrp6HWND__ui):
```cpp
void BayWatch::onIDM_BW_DEBUG( HWND, UINT )
{
   DebugBreak();      
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== SimGui__GuiCanvas__onActivate @ 0x4BEC80
// [carried:vtable-override] SimGui::GuiCanvas::onActivate

/* [carried:vtable-override] SimGui::GuiCanvas::onActivate */

void SimGui__GuiCanvas__onActivate(void)

{
  FUN_00568fb0();
  return;
}
```
