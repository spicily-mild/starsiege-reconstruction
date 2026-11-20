# Twin job job05 (job05:darkstar/common/Sim/Code/simVolumetric.cpp): 22 functions, 1449 B

Goal: for each target below, write C++ in `work/twins/job05/code/job05.cpp` that compiles to the same code as retail.
Each target has a twin that is already reconstructed (BSim similarity given): copy the twin, then change class, names and
offsets to what the target decompilation shows. Declare only what you need (a minimal class with the members at the right
offsets is fine: pad with `char _pad[N];`). Use `__fastcall` free functions or class methods as the twin does.
Test ONE function: `.venv/bin/python -I scripts/try_func.py work/twins/job05/code/job05.cpp SYMBOL-SUBSTRING 0xADDR SIZE`
(SAME-SHAPE = done; DIFF = read the first hunk and fix; at most 4 tries per function, then move on).
Rules: never edit recon/, tools/ or docs/; no inline asm or __emit__; names you invent are guesses.
When done, append one line per target to work/twins/results.csv: `addr,job,verdict,tries,similarity,guessed_name`.

## target 0x501068 (78 B), twin 0x5c08d8 PaletteCtrl::read (similarity 1.0)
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
// ==== FUN_00501068 @ 0x501068
// [vtable] SimGui::GuiEncyEntry slot 0

/* [vtable] SimGui::GuiEncyEntry slot 0 */

void FUN_00501068(int param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  (**(code **)(*param_2 + 0x1c))(param_2,4,param_1 + 0x1bc);
  (**(code **)(*param_2 + 0x1c))(param_2,4,param_1 + 0x1d8);
  FUN_005bd024(param_1,param_2,param_3,param_4);
  return;
}
```

## target 0x500834 (63 B), twin 0x5cc544 TextWrap::setFont (similarity 1.0)
Twin source (recon/simgui/code/simGuiTextWrap.cpp, symbol @SimGui@TextWrap@setFont$qqrl):
```cpp
void TextWrap::setFont(Int32 tag)
{
   fontNameTag = tag;
   hFont = SimResource::loadByTag(manager, fontNameTag, true);
   setUpdate();
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_00500834 @ 0x500834
// [code target] call x2

/* [code target] call x2 */

void FUN_00500834(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  
  *(undefined4 *)(param_1 + 0x1bc) = param_2;
  iVar2 = SimResource__loadByTag(*(undefined4 *)(param_1 + 0x44),param_2,1);
  iVar1 = *(int *)(param_1 + 0x1cc);
  if (iVar1 != 0) {
    ResourceManager__unlock(*(undefined4 *)(iVar1 + 0x40),iVar1,0);
  }
  *(int *)(param_1 + 0x1cc) = iVar2;
  FUN_00500758(param_1);
  return;
}
```

## target 0x500874 (19 B), twin 0x5b4854 Canvas::paint (similarity 1.0)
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
// ==== FUN_00500874 @ 0x500874
// [vtable] SimGui::GuiEncyEntry slot 32

/* [vtable] SimGui::GuiEncyEntry slot 32 */

void FUN_00500874(undefined4 param_1)

{
  Control__resize(param_1);
  FUN_00500758(param_1);
  return;
}
```

## target 0x500820 (19 B), twin 0x5b4854 Canvas::paint (similarity 1.0)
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
// ==== FUN_00500820 @ 0x500820
// [vtable] SimGui::GuiEncyEntry slot 31

/* [vtable] SimGui::GuiEncyEntry slot 31 */

void FUN_00500820(undefined4 param_1)

{
  Control__editResized(param_1);
  FUN_00500758(param_1);
  return;
}
```

## target 0x4cb024 (79 B), twin 0x6912a8 SimStarField::~SimStarField (similarity 1.0)
Twin source (recon/simobjects/code/simStarField.cpp, symbol ?):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004cb024 @ 0x4CB024
// [vtable] SimGui::HudMtrShields slot 7

/* [vtable] SimGui::HudMtrShields slot 7 */

void FUN_004cb024(int param_1,uint param_2)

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

## target 0x4cadc4 (79 B), twin 0x6912a8 SimStarField::~SimStarField (similarity 1.0)
Twin source (recon/simobjects/code/simStarField.cpp, symbol ?):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004cadc4 @ 0x4CADC4
// [vtable] SimGui::HudMtrSelectPopUp slot 7

/* [vtable] SimGui::HudMtrSelectPopUp slot 7 */

void FUN_004cadc4(int param_1,uint param_2)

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

## target 0x6260ec (60 B), twin 0x635778 GFXSoftwareDevice::GFXSoftwareDevice (similarity 1.0)
Twin source (recon/gfx/code/gsdevice.cpp, symbol @GFXSoftwareDevice@$bdtr$qqrv):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== GFXGlideDevice__GFXDevice_vfunc_1 @ 0x6260EC
// [carried:vtable-slot] GFXGlideDevice::GFXDevice_vfunc_1

/* [carried:vtable-slot] GFXGlideDevice::GFXDevice_vfunc_1 */

void GFXGlideDevice__GFXDevice_vfunc_1(int *param_1,uint param_2)

{
  if (param_1 != (int *)0x0) {
    *param_1 = (int)&PTR_GFXDevice__vfunc_0_00701874;
    if ((char)param_1[5] != '\0') {
      (**(code **)(*param_1 + 0x20))();
    }
    FUN_006263e4(param_1 + 6,2);
    if ((param_2 & 1) != 0) {
      FUN_00448508();
    }
  }
  return;
}
```

## target 0x6261bc (40 B), twin 0x635928 GFXSoftwareDevice::create (similarity 1.0)
Twin source (recon/gfx/code/gsdevice.cpp, symbol @GFXSoftwareDevice@create$qqrp6HWND__t1):
```cpp
GFXDevice* GFXSoftwareDevice::create( HWND hApp, HWND hSurface )
{
   GFXDevice *gwsurface = new GFXSoftwareDevice(hApp, hSurface);
   return gwsurface;
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_006261bc @ 0x6261BC
// [code target] call x1

/* [code target] call x1 */

undefined4 FUN_006261bc(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_00448474();
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = FUN_00625ecc(iVar1,param_1,param_2);
  }
  return uVar2;
}
```

## target 0x626220 (31 B), twin 0x645bbc OGLDevice::disable (similarity 1.0)
Twin source (recon/gfx/code/gOGLDev.cpp, symbol @OGLDevice@disable$qqrv):
```cpp
OGLDevice::disable()
{
   // Deactivate and delete the currently active surface, if any...
   //
   delete m_pSurface;
   m_pSurface = NULL;
   enabled    = false;
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== GFXGlideDevice__disable @ 0x626220
// [carried:vtable-sibling] GFXGlideDevice::disable

/* [carried:vtable-sibling] GFXGlideDevice::disable */

void GFXGlideDevice__disable(int param_1)

{
  int *piVar1;
  
  piVar1 = *(int **)(param_1 + 0x3c);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 0x10))(piVar1,3);
  }
  *(undefined4 *)(param_1 + 0x3c) = 0;
  *(undefined1 *)(param_1 + 0x14) = 0;
  return;
}
```

## target 0x626128 (25 B), twin 0x6355e8 GFXSoftwareDevice::GFXDevice_vfunc_11 (similarity 1.0)
Twin source (recon/gfx/code/gsdevice.cpp, symbol @GFXSoftwareDevice@lock$qqrx11GFXLockMode):
```cpp
GFXSoftwareDevice::lock(const GFXLockMode in_lockMode)
{
   if (m_pSurface)
      m_pSurface->lock(in_lockMode);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== GFXGlideDevice__GFXDevice_vfunc_11 @ 0x626128
// [carried:vtable-slot] GFXGlideDevice::GFXDevice_vfunc_11

/* [carried:vtable-slot] GFXGlideDevice::GFXDevice_vfunc_11 */

void GFXGlideDevice__GFXDevice_vfunc_11(int param_1)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = *(int **)(param_1 + 0x3c);
  if ((piVar1 != (int *)0x0) && (iVar2 = piVar1[0x17], piVar1[0x17] = piVar1[0x17] + 1, iVar2 == 0))
  {
    (**(code **)(*piVar1 + 8))();
  }
  return;
}
```

## target 0x5afa68 (85 B), twin 0x5d85e0 @CMDerror$qpce (similarity 1.0)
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
// ==== FUN_005afa68 @ 0x5AFA68
// [code target] call x6

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* [code target] call x6 */

void FUN_005afa68(void)

{
  FUN_006addd4();
  FUN_006addd4();
  return;
}
```

## target 0x5aed14 (67 B), twin 0x665670 IRCClient::findPerson (similarity 1.0)
Twin source (recon/common/code/ircClient.cpp, symbol @IRCClient@findPerson$qqrpxc):
```cpp
IRCClient::Person* IRCClient::findPerson(const char *nick)
{
   if (*nick == '@' || *nick == '+')
      nick++;

   VectorPtr<Person*>::iterator itr = people.begin();
   for (; itr != people.end(); itr++)
      if (stricmp((*itr)->nick, nick) == 0)
         return (*itr);
   return (NULL);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_005aed14 @ 0x5AED14
// [code target] call x1

/* [code target] call x1 */

undefined4 FUN_005aed14(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = *(undefined4 **)(param_1 + 0xac);
  while( true ) {
    if (puVar2 == (undefined4 *)(*(int *)(param_1 + 0xa0) * 4 + *(int *)(param_1 + 0xac))) {
      return 0;
    }
    iVar1 = FUN_00671af8();
    if (iVar1 == 0) break;
    puVar2 = puVar2 + 1;
  }
  return *puVar2;
}
```

## target 0x4f9ee0 (113 B), twin 0x579cdc @SimContainer@$bctr$qqrv (similarity 1.0)
Twin source (recon/sim/code/simContainer.cpp, symbol @SimContainer@$bctr$qqrv):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004f9ee0 @ 0x4F9EE0
// [code target] call x11

/* [code target] call x11 */

undefined4 * FUN_004f9ee0(undefined4 *param_1)

{
  Control__Control(param_1);
  *param_1 = &PTR_SimGui__GuiFancyScrollList__read_006d9fe8;
  param_1[0x1b] = &PTR_Responder__onMouseDown_006da0c0;
  param_1[0x6b] = 0;
  param_1[0x6d] = 0;
  param_1[0x6c] = 0;
  param_1[0x6e] = 0;
  param_1[0x6f] = 0;
  param_1[0x72] = 0;
  param_1[0x73] = 0;
  param_1[0x76] = 0x29811;
  param_1[0x74] = 0xf0;
  param_1[0x75] = 0xee;
  return param_1;
}
```

## target 0x4f7ffc (30 B), twin 0x5bdd64 @SimGui@ArrayCtrl@onKeyRepeat$qqrrx12SimGui@Event (similarity 1.0)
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
// ==== SimGui__GuiFancyList__vfunc_72 @ 0x4F7FFC
// [carried:vtable-slot] SimGui::GuiFancyList::vfunc_72

/* [carried:vtable-slot] SimGui::GuiFancyList::vfunc_72 */

void SimGui__GuiFancyList__vfunc_72(int *param_1)

{
  if (*(int **)(param_1[0x20] + 0x268) == param_1 + 0x1b) {
    (**(code **)(*param_1 + 0xec))();
  }
  return;
}
```

## target 0x517170 (95 B), twin 0x6a36e0 BayWatch::onIDM_BW_DEBUG (similarity 1.0)
Twin source (recon/common/code/BayWatch.cpp, symbol @BayWatch@onIDM_BW_DEBUG$qqrp6HWND__ui):
```cpp
void BayWatch::onIDM_BW_DEBUG( HWND, UINT )
{
   DebugBreak();      
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_00517170 @ 0x517170
// [code target] call x1

/* [code target] call x1 */

void FUN_00517170(void)

{
  m_Point3F_lenf();
  return;
}
```

## target 0x51f820 (43 B), twin 0x6531ac SimTed::onAdd (similarity 1.0)
Twin source (recon/ted/code/simTed.cpp, symbol @SimTed@onAdd$qqrv):
```cpp
bool SimTed::onAdd()
{
   if( !SimObject::onAdd() )
      return( false );
   
   addToSet( SimInputConsumerSetId );
	addToSet( SimRenderSetId );
   
   return( true );
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0051f820 @ 0x51F820
// [vtable] SimGui::HudMtrAimReticle slot 13

/* [vtable] SimGui::HudMtrAimReticle slot 13 */

undefined4 FUN_0051f820(undefined4 param_1)

{
  char cVar1;
  
  cVar1 = FUN_00514290(param_1);
  if (cVar1 == '\0') {
    return 0;
  }
  FUN_0051f69c(param_1,0);
  FUN_0051f69c(param_1,1);
  return 1;
}
```

## target 0x461ba8 (133 B), twin 0x5892b8 SimTimerSet::onAdd (similarity 1.0)
Twin source (recon/sim/code/simTimerGrp.cpp, symbol @SimTimerSet@onAdd$qqrv):
```cpp
bool SimTimerSet::onAdd()
{
   SimTimeEvent::post(this,(float)manager->getCurrentTime() + timerInterval);
   return Parent::onAdd();
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== SSTimerSet__DoubleSet__onAdd @ 0x461BA8
// [carried:vtable-override] SSTimerSet::DoubleSet::onAdd

/* [carried:vtable-override] SSTimerSet::DoubleSet::onAdd */

void SSTimerSet__DoubleSet__onAdd(int *param_1)

{
  float fVar1;
  float fVar2;
  undefined4 *puVar3;
  
  fVar1 = *(float *)(param_1[0x11] + 0x80);
  fVar2 = (float)param_1[0x18];
  puVar3 = (undefined4 *)FUN_00448474();
  if (puVar3 != (undefined4 *)0x0) {
    *puVar3 = &PTR_Persistent__Base__vfunc_0_006b51bc;
    *puVar3 = &PTR_Persistent__Base__vfunc_0_006b51e0;
    puVar3[2] = 0;
    puVar3[4] = 0;
    puVar3[5] = 0xffffffff;
    puVar3[6] = 0;
    *puVar3 = &PTR_Persistent__Base__vfunc_0_006c4d8c;
    puVar3[1] = 0x400;
  }
  puVar3[3] = fVar1 + fVar2;
  (**(code **)(*param_1 + 0x50))(param_1,puVar3,0);
  SimSet__onAdd(param_1);
  return;
}
```

## target 0x4619d8 (133 B), twin 0x5892b8 SimTimerSet::onAdd (similarity 1.0)
Twin source (recon/sim/code/simTimerGrp.cpp, symbol @SimTimerSet@onAdd$qqrv):
```cpp
bool SimTimerSet::onAdd()
{
   SimTimeEvent::post(this,(float)manager->getCurrentTime() + timerInterval);
   return Parent::onAdd();
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== SSTimerSet__FullSet__onAdd @ 0x4619D8
// [carried:vtable-override] SSTimerSet::FullSet::onAdd

/* [carried:vtable-override] SSTimerSet::FullSet::onAdd */

void SSTimerSet__FullSet__onAdd(int *param_1)

{
  float fVar1;
  float fVar2;
  undefined4 *puVar3;
  
  fVar1 = *(float *)(param_1[0x11] + 0x80);
  fVar2 = (float)param_1[0x18];
  puVar3 = (undefined4 *)FUN_00448474();
  if (puVar3 != (undefined4 *)0x0) {
    *puVar3 = &PTR_Persistent__Base__vfunc_0_006b51bc;
    *puVar3 = &PTR_Persistent__Base__vfunc_0_006b51e0;
    puVar3[2] = 0;
    puVar3[4] = 0;
    puVar3[5] = 0xffffffff;
    puVar3[6] = 0;
    *puVar3 = &PTR_Persistent__Base__vfunc_0_006c4d8c;
    puVar3[1] = 0x400;
  }
  puVar3[3] = fVar1 + fVar2;
  (**(code **)(*param_1 + 0x50))(param_1,puVar3,0);
  SimSet__onAdd(param_1);
  return;
}
```

## target 0x40fe7c (131 B), twin 0x613f44 @TS@Shadow@blurBitmap$qqri (similarity 1.0)
Twin source (recon/ts3/code/ts_shadow.cpp, symbol @TS@Shadow@blurBitmap$qqri):
```cpp
void Shadow::blurBitmap(int blurMethod)
{
   switch (blurMethod)
   {
      case  2 :  blurBitmap2(); return;
      case  3 :  blurBitmap3(); return;
      case  5 :  blurBitmap5(); return;
      case 23 : blurBitmap23(); return;
   }
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0040fe7c @ 0x40FE7C
// [code target] call x1

/* [code target] call x1 */

void FUN_0040fe7c(undefined4 param_1,int param_2)

{
  if (param_2 == 1) {
    CMDConsole__printf();
    return;
  }
  if (param_2 == 2) {
    CMDConsole__printf();
    return;
  }
  if (param_2 == 3) {
    CMDConsole__printf();
    return;
  }
  if (param_2 == 4) {
    CMDConsole__printf();
    return;
  }
  return;
}
```

## target 0x66091c (70 B), twin 0x5b2618 SimPlaceContainer::SimContainer_vfunc_40 (similarity 1.0)
Twin source (recon/simobjects/code/SimPlaceContainer.cpp, symbol @SimPlaceContainer@leaveContainer$qqrp12SimContainer):
```cpp
void SimPlaceContainer::leaveContainer(SimContainer* obj)
{
	if (SimMovement* mobj = dynamic_cast<SimMovement*>(obj))
		mobj->removeForce(SimMovementGravityForce);
	Parent::leaveContainer(obj);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== SimVolumetric__leaveContainer @ 0x66091C
// [carried:verified] SimVolumetric::leaveContainer

/* [carried:verified] SimVolumetric::leaveContainer */

void SimVolumetric__leaveContainer(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = FUN_006a9464();
  if (iVar1 != 0) {
    FUN_005859cc(iVar1,2);
  }
  SimContainer__vfunc_29(param_1,param_2);
  return;
}
```

## target 0x660584 (33 B), twin 0x5b1994 @SimSoundSequence@processEvent$qqrpx8SimEvent (similarity 1.0)
Twin source (recon/simobjects/code/simSoundSequence.cpp, symbol @SimSoundSequence@processEvent$qqrpx8SimEvent):
```cpp
bool SimSoundSequence::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
   	onEvent(SimSoundSequenceEvent);
      onEvent(SimTimeEvent);
	}
	return false;
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== SimVolumetric__processEvent @ 0x660584
// [carried:verified] SimVolumetric::processEvent

/* [carried:verified] SimVolumetric::processEvent */

undefined4 SimVolumetric__processEvent(undefined4 param_1,int param_2)

{
  undefined4 uVar1;
  
  if (*(int *)(param_2 + 4) == 0x405) {
    uVar1 = SimVolumetric__onSimObjectTransformEvent();
    return uVar1;
  }
  if (*(int *)(param_2 + 4) == 0x419) {
    uVar1 = SimVolumetric__onSimEditEvent();
    return uVar1;
  }
  return 0;
}
```

## target 0x6603dc (23 B), twin 0x674138 SimMarker::onSimImageTransformQuery (similarity 1.0)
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
// ==== FUN_006603dc @ 0x6603DC
// [code target] call x1

/* [code target] call x1 */

undefined4 FUN_006603dc(int param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = (undefined4 *)(param_1 + 0x110);
  for (iVar1 = 0xd; param_2 = param_2 + 1, iVar1 != 0; iVar1 = iVar1 + -1) {
    *param_2 = *puVar2;
    puVar2 = puVar2 + 1;
  }
  return 1;
}
```

