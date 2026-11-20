# Twin job job04 (job04:class:SimGui::GuiScanxEntry): 22 functions, 1254 B

Goal: for each target below, write C++ in `work/twins/job04/code/job04.cpp` that compiles to the same code as retail.
Each target has a twin that is already reconstructed (BSim similarity given): copy the twin, then change class, names and
offsets to what the target decompilation shows. Declare only what you need (a minimal class with the members at the right
offsets is fine: pad with `char _pad[N];`). Use `__fastcall` free functions or class methods as the twin does.
Test ONE function: `.venv/bin/python -I scripts/try_func.py work/twins/job04/code/job04.cpp SYMBOL-SUBSTRING 0xADDR SIZE`
(SAME-SHAPE = done; DIFF = read the first hunk and fix; at most 4 tries per function, then move on).
Rules: never edit recon/, tools/ or docs/; no inline asm or __emit__; names you invent are guesses.
When done, append one line per target to work/twins/results.csv: `addr,job,verdict,tries,similarity,guessed_name`.

## target 0x4d74fc (52 B), twin 0x5c09c4 SimpleText::setFont (similarity 1.0)
Twin source (recon/simgui/code/simGuiSimpleText.cpp, symbol @SimGui@SimpleText@setFont$qqrl):
```cpp
void SimpleText::setFont(Int32 tag)
{
   fontNameTag = tag;
   hFont = SimResource::loadByTag(manager, fontNameTag, true);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004d74fc @ 0x4D74FC
// [code target] call x1

/* [code target] call x1 */

void FUN_004d74fc(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  
  *(undefined4 *)(param_1 + 0x370) = param_2;
  iVar2 = SimResource__loadByTag(*(undefined4 *)(param_1 + 0x44),param_2,1);
  iVar1 = *(int *)(param_1 + 0x3d4);
  if (iVar1 != 0) {
    ResourceManager__unlock(*(undefined4 *)(iVar1 + 0x40),iVar1,0);
  }
  *(int *)(param_1 + 0x3d4) = iVar2;
  return;
}
```

## target 0x4d74c8 (52 B), twin 0x5c09c4 SimpleText::setFont (similarity 1.0)
Twin source (recon/simgui/code/simGuiSimpleText.cpp, symbol @SimGui@SimpleText@setFont$qqrl):
```cpp
void SimpleText::setFont(Int32 tag)
{
   fontNameTag = tag;
   hFont = SimResource::loadByTag(manager, fontNameTag, true);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004d74c8 @ 0x4D74C8
// [code target] call x1

/* [code target] call x1 */

void FUN_004d74c8(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  
  *(undefined4 *)(param_1 + 0x368) = param_2;
  iVar2 = SimResource__loadByTag(*(undefined4 *)(param_1 + 0x44),param_2,1);
  iVar1 = *(int *)(param_1 + 0x3d0);
  if (iVar1 != 0) {
    ResourceManager__unlock(*(undefined4 *)(iVar1 + 0x40),iVar1,0);
  }
  *(int *)(param_1 + 0x3d0) = iVar2;
  return;
}
```

## target 0x4d7414 (52 B), twin 0x5c09c4 SimpleText::setFont (similarity 1.0)
Twin source (recon/simgui/code/simGuiSimpleText.cpp, symbol @SimGui@SimpleText@setFont$qqrl):
```cpp
void SimpleText::setFont(Int32 tag)
{
   fontNameTag = tag;
   hFont = SimResource::loadByTag(manager, fontNameTag, true);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004d7414 @ 0x4D7414
// [code target] call x2

/* [code target] call x2 */

void FUN_004d7414(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  
  *(undefined4 *)(param_1 + 0x2fc) = param_2;
  iVar2 = SimResource__loadByTag(*(undefined4 *)(param_1 + 0x44),param_2,1);
  iVar1 = *(int *)(param_1 + 0x364);
  if (iVar1 != 0) {
    ResourceManager__unlock(*(undefined4 *)(iVar1 + 0x40),iVar1,0);
  }
  *(int *)(param_1 + 0x364) = iVar2;
  return;
}
```

## target 0x4d73e0 (52 B), twin 0x5c09c4 SimpleText::setFont (similarity 1.0)
Twin source (recon/simgui/code/simGuiSimpleText.cpp, symbol @SimGui@SimpleText@setFont$qqrl):
```cpp
void SimpleText::setFont(Int32 tag)
{
   fontNameTag = tag;
   hFont = SimResource::loadByTag(manager, fontNameTag, true);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004d73e0 @ 0x4D73E0
// [code target] call x2

/* [code target] call x2 */

void FUN_004d73e0(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  
  *(undefined4 *)(param_1 + 0x2f8) = param_2;
  iVar2 = SimResource__loadByTag(*(undefined4 *)(param_1 + 0x44),param_2,1);
  iVar1 = *(int *)(param_1 + 0x360);
  if (iVar1 != 0) {
    ResourceManager__unlock(*(undefined4 *)(iVar1 + 0x40),iVar1,0);
  }
  *(int *)(param_1 + 0x360) = iVar2;
  return;
}
```

## target 0x4d73ac (52 B), twin 0x5c09c4 SimpleText::setFont (similarity 1.0)
Twin source (recon/simgui/code/simGuiSimpleText.cpp, symbol @SimGui@SimpleText@setFont$qqrl):
```cpp
void SimpleText::setFont(Int32 tag)
{
   fontNameTag = tag;
   hFont = SimResource::loadByTag(manager, fontNameTag, true);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004d73ac @ 0x4D73AC
// [code target] call x2

/* [code target] call x2 */

void FUN_004d73ac(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  
  *(undefined4 *)(param_1 + 0x2f4) = param_2;
  iVar2 = SimResource__loadByTag(*(undefined4 *)(param_1 + 0x44),param_2,1);
  iVar1 = *(int *)(param_1 + 0x35c);
  if (iVar1 != 0) {
    ResourceManager__unlock(*(undefined4 *)(iVar1 + 0x40),iVar1,0);
  }
  *(int *)(param_1 + 0x35c) = iVar2;
  return;
}
```

## target 0x50c8bc (97 B), twin 0x5bfe0c @SimGui@TextEdit@inspectWrite$qqrp7Inspect (similarity 1.0)
Twin source (recon/simgui/code/simGuiTextEdit.cpp, symbol @SimGui@TextEdit@inspectWrite$qqrp7Inspect):
```cpp
void TextEdit::inspectWrite(Inspect *inspector)
{
   Parent::inspectWrite(inspector);
   inspector->write(IDITG_TEXT_NUMBERS_ONLY, mbNumbersOnly);
   inspector->write(IDITG_MAX_STR_LEN, (Int32)maxStrLen);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0050c8bc @ 0x50C8BC
// [vtable] SimGui::HudBaseCtrl slot 12

/* [vtable] SimGui::HudBaseCtrl slot 12 */

void FUN_0050c8bc(int param_1,undefined4 param_2)

{
  undefined4 local_14;
  undefined4 local_10;
  undefined1 local_c [4];
  
  ActiveCtrl__inspectWrite(param_1,param_2);
  local_10 = *(undefined4 *)(param_1 + 0x1e4);
  local_14 = 0;
  FUN_00591e98(param_2,3,0x61aae,&local_14,8);
  local_c[0] = *(undefined1 *)(param_1 + 0x1c8);
  FUN_00591e98(param_2,5,0x61aaf,local_c,1);
  return;
}
```

## target 0x50c780 (89 B), twin 0x5bcfc8 @SimGui@ActiveCtrl@write$qqrr8StreamIOii (similarity 1.0)
Twin source (recon/simgui/code/simGuiActiveCtrl.cpp, symbol @SimGui@ActiveCtrl@write$qqrr8StreamIOii):
```cpp
Persistent::Base::Error ActiveCtrl::write( StreamIO &sio, int version, int user )
{
   sio.write(active);
   sio.write(message);
   
   return Parent::write(sio, version, user);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0050c780 @ 0x50C780
// [vtable] SimGui::HudBaseCtrl slot 1

/* [vtable] SimGui::HudBaseCtrl slot 1 */

void FUN_0050c780(int param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 local_d;
  undefined4 local_c;
  undefined4 local_8;
  
  local_c = *(undefined4 *)(param_1 + 0x1e4);
  local_8 = param_3;
  (**(code **)(*param_2 + 0x18))(param_2,4,&local_c);
  local_d = *(undefined1 *)(param_1 + 0x1c8);
  (**(code **)(*param_2 + 0x18))(param_2,1,&local_d);
  FUN_005bcfc8(param_1,param_2,local_8,param_4);
  return;
}
```

## target 0x50dc4c (49 B), twin 0x682a14 @SimExplosionTable@lookup$qqrl (similarity 1.0)
Twin source (recon/simobjects/code/simExplosionTable.cpp, symbol @SimExplosionTable@lookup$qqrl):
```cpp
const SimExplosionRecord* SimExplosionTable::lookup(Int32 id, SimManager* io_pManager)
{
	SimExplosionTable * et = SimExplosionTable::find(io_pManager);
	AssertFatal(et,"SimExplosionTable::lookup: no explosion table loaded");
	return et->lookup(id);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0050dc4c @ 0x50DC4C
// [code target] call x1

/* [code target] call x1 */

int FUN_0050dc4c(int param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = 0;
  piVar2 = *(int **)(param_1 + 0x1b8);
  while( true ) {
    if (*(int *)(param_1 + 0x1ac) <= iVar1) {
      return 0;
    }
    if (param_2 == *piVar2) break;
    iVar1 = iVar1 + 1;
    piVar2 = piVar2 + 0x18;
  }
  return *(int *)(param_1 + 0x1b8) + iVar1 * 0x60;
}
```

## target 0x50d6a4 (18 B), twin 0x5a9284 @SimLight@processEvent$qqrpx8SimEvent (similarity 1.0)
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
// ==== FUN_0050d6a4 @ 0x50D6A4

void FUN_0050d6a4(undefined4 param_1,int param_2)

{
  if (*(int *)(param_2 + 0x50) == 0) {
    FUN_0050d6b8();
    return;
  }
  FUN_0050d9b8();
  return;
}
```

## target 0x481d10 (70 B), twin 0x671c14 ? (similarity 1.0)
Twin source (recon/common/code/simDamageEv.cpp, symbol ?):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_00481d10 @ 0x481D10
// [code target] .data pointer x1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* [code target] .data pointer x1 */

void FUN_00481d10(void)

{
  undefined4 uVar1;
  
  FUN_00564cb8(&DAT_006c66d0);
  _DAT_006c66d0 = &PTR_FUN_006c6794;
  _DAT_006c6760 = 0x49484556;
  _DAT_006c6764 = 0;
  FUN_00564aec(&DAT_006c66d0);
  uVar1 = FUN_006a918f();
  FUN_005649a4(uVar1,&DAT_006c66d4,&PTR_PTR_006c6768);
  return;
}
```

## target 0x47e534 (64 B), twin 0x6a36d4 BayWatch::onIDM_BW_COPY (similarity 1.0)
Twin source (recon/common/code/BayWatch.cpp, symbol @BayWatch@onIDM_BW_COPY$qqrp6HWND__ui):
```cpp
void BayWatch::onIDM_BW_COPY( HWND, UINT )
{
   
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0047e534 @ 0x47E534

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0047e534(void)

{
  return;
}
```

## target 0x4391ac (28 B), twin 0x66bc50 DNet::IPXVC::DNet::VC_vfunc_1 (similarity 1.0)
Twin source (recon/dnet/code/ipxnet.cpp, symbol @DNet@IPXVC@getDataBuffer$qqrv):
```cpp
BYTE *IPXVC::getDataBuffer()
{
   return packetBuffer + MaxHeaderSize;
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== Vehicle__vfunc_63 @ 0x4391AC
// [carried:vtable-slot] Vehicle::vfunc_63

/* [carried:vtable-slot] Vehicle::vfunc_63 */

undefined1 * Vehicle__vfunc_63(void)

{
  undefined1 local_c [12];
  
  return local_c;
}
```

## target 0x47b0a8 (19 B), twin 0x572b5c SimSky::setMaterialListTag (similarity 1.0)
Twin source (recon/simobjects/code/simSky.cpp, symbol @SimSky@setMaterialListTag$qqri):
```cpp
void SimSky::setMaterialListTag(int _matListTag)
{
   matListTag = _matListTag;
   if (manager)
      load();
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0047b0a8 @ 0x47B0A8
// [code target] call x4

/* [code target] call x4 */

void FUN_0047b0a8(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x9bc) = param_2;
  if (*(int *)(param_1 + 0x44) != 0) {
    Vehicle__loadAIData();
  }
  return;
}
```

## target 0x47efd4 (18 B), twin 0x56e168 SimTerrain::updateBoundingBox (similarity 1.0)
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
// ==== FUN_0047efd4 @ 0x47EFD4
// [code target] call x1

/* [code target] call x1 */

void FUN_0047efd4(int param_1)

{
  if (*(int *)(param_1 + 0x770) != 0) {
    BayesNetInstance__evaluate(*(int *)(param_1 + 0x770));
  }
  return;
}
```

## target 0x513504 (115 B), twin 0x579cdc @SimContainer@$bctr$qqrv (similarity 0.991)
Twin source (recon/sim/code/simContainer.cpp, symbol @SimContainer@$bctr$qqrv):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_00513504 @ 0x513504
// [code target] call x2

/* [code target] call x2 */

undefined4 * FUN_00513504(undefined4 *param_1)

{
  FUN_004dca3c(param_1);
  *param_1 = &PTR_FUN_006ddcdc;
  param_1[0x1b] = &PTR_FUN_006dddf4;
  param_1[0xb8] = 0x29857;
  param_1[0xb9] = 0xf6;
  param_1[0xba] = 0xf5;
  param_1[0xbb] = 0xfb;
  param_1[0xbc] = 0xf7;
  param_1[0xbd] = 0xf7;
  param_1[0x6f] = 0x24a47;
  param_1[0x70] = 0x24a47;
  param_1[0xb6] = 0;
  return param_1;
}
```

## target 0x5134c0 (67 B), twin 0x5c5064 @SimGui@ProgressCtrl@$bctr$qqrv (similarity 1.0)
Twin source (recon/simgui/code/simGuiProgressCtrl.cpp, symbol @SimGui@ProgressCtrl@$bctr$qqrv):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_005134c0 @ 0x5134C0
// [code target] call x1

/* [code target] call x1 */

undefined4 * FUN_005134c0(undefined4 *param_1)

{
  FUN_004dc22c(param_1);
  *param_1 = &PTR_Control__read_006dde44;
  param_1[0x1b] = &PTR_FUN_006ddf24;
  param_1[0x6b] = 0x2983d;
  param_1[0x6c] = 0x27195;
  param_1[0x6e] = 0xf7;
  param_1[0x6d] = 0xf6;
  return param_1;
}
```

## target 0x4be338 (103 B), twin 0x674368 SimSoundSource::inspectWrite (similarity 1.0)
Twin source (recon/common/code/simSoundSource.cpp, symbol @SimSoundSource@inspectWrite$qqrp7Inspect):
```cpp
void SimSoundSource::inspectWrite(Inspect* insp)
{
	Parent::inspectWrite(insp);

   insp->write(IDCOMEDIT_ITG_SOUND, (Int32)soundId);
   insp->write(IDCOMEDIT_ITG_CHANNEL, channel);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004be338 @ 0x4BE338
// [vtable] SimGui::GuiBitmapCtrl slot 12

/* [vtable] SimGui::GuiBitmapCtrl slot 12 */

void FUN_004be338(int param_1,undefined4 param_2)

{
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  FUN_005c0498(param_1,param_2);
  uStack_14 = *(undefined4 *)(param_1 + 0x1cc);
  uStack_18 = 0;
  FUN_00591e98(param_2,3,0x62267,&uStack_18,8);
  uStack_c = *(undefined4 *)(param_1 + 0x1d0);
  uStack_10 = 0;
  FUN_00591e98(param_2,3,0x62268,&uStack_10,8);
  return;
}
```

## target 0x4be3a0 (78 B), twin 0x5c08d8 PaletteCtrl::read (similarity 1.0)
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
// ==== FUN_004be3a0 @ 0x4BE3A0
// [vtable] SimGui::GuiBitmapCtrl slot 0

/* [vtable] SimGui::GuiBitmapCtrl slot 0 */

void FUN_004be3a0(int param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  (**(code **)(*param_2 + 0x1c))(param_2,4,param_1 + 0x1cc);
  (**(code **)(*param_2 + 0x1c))(param_2,4,param_1 + 0x1d0);
  FUN_005c0668(param_1,param_2,param_3,param_4);
  return;
}
```

## target 0x501ca0 (78 B), twin 0x5c08d8 PaletteCtrl::read (similarity 1.0)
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
// ==== FUN_00501ca0 @ 0x501CA0
// [vtable] SimGui::GuiScanxEntry slot 0

/* [vtable] SimGui::GuiScanxEntry slot 0 */

void FUN_00501ca0(int param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  (**(code **)(*param_2 + 0x1c))(param_2,4,param_1 + 0x1bc);
  (**(code **)(*param_2 + 0x1c))(param_2,4,param_1 + 0x1dc);
  FUN_005bd024(param_1,param_2,param_3,param_4);
  return;
}
```

## target 0x501474 (63 B), twin 0x5cc544 TextWrap::setFont (similarity 1.0)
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
// ==== FUN_00501474 @ 0x501474
// [code target] call x2

/* [code target] call x2 */

void FUN_00501474(int param_1,undefined4 param_2)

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
  FUN_00501404(param_1);
  return;
}
```

## target 0x5014b4 (19 B), twin 0x5b4854 Canvas::paint (similarity 1.0)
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
// ==== FUN_005014b4 @ 0x5014B4
// [vtable] SimGui::GuiScanxEntry slot 32

/* [vtable] SimGui::GuiScanxEntry slot 32 */

void FUN_005014b4(undefined4 param_1)

{
  Control__resize(param_1);
  FUN_00501404(param_1);
  return;
}
```

## target 0x501460 (19 B), twin 0x5b4854 Canvas::paint (similarity 1.0)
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
// ==== FUN_00501460 @ 0x501460
// [vtable] SimGui::GuiScanxEntry slot 31

/* [vtable] SimGui::GuiScanxEntry slot 31 */

void FUN_00501460(undefined4 param_1)

{
  Control__editResized(param_1);
  FUN_00501404(param_1);
  return;
}
```

