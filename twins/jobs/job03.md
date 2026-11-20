# Twin job job03 (job03:class:Redbook): 20 functions, 1315 B

Goal: for each target below, write C++ in `work/twins/job03/code/job03.cpp` that compiles to the same code as retail.
Each target has a twin that is already reconstructed (BSim similarity given): copy the twin, then change class, names and
offsets to what the target decompilation shows. Declare only what you need (a minimal class with the members at the right
offsets is fine: pad with `char _pad[N];`). Use `__fastcall` free functions or class methods as the twin does.
Test ONE function: `.venv/bin/python -I scripts/try_func.py work/twins/job03/code/job03.cpp SYMBOL-SUBSTRING 0xADDR SIZE`
(SAME-SHAPE = done; DIFF = read the first hunk and fix; at most 4 tries per function, then move on).
Rules: never edit recon/, tools/ or docs/; no inline asm or __emit__; names you invent are guesses.
When done, append one line per target to work/twins/results.csv: `addr,job,verdict,tries,similarity,guessed_name`.

## target 0x4e77a0 (103 B), twin 0x674368 SimSoundSource::inspectWrite (similarity 1.0)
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
// ==== FUN_004e77a0 @ 0x4E77A0
// [vtable] SimGui::GuiCellList slot 12

/* [vtable] SimGui::GuiCellList slot 12 */

void FUN_004e77a0(int param_1,undefined4 param_2)

{
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  
  SimpleText__inspectWrite(param_1,param_2);
  local_14 = *(undefined4 *)(param_1 + 0x2f0);
  local_18 = 0;
  FUN_00591e98(param_2,3,0x10c8fd,&local_18,8);
  local_c = *(undefined4 *)(param_1 + 0x2e8);
  local_10 = 0;
  FUN_00591e98(param_2,3,0x10c8fd,&local_10,8);
  return;
}
```

## target 0x4e7d54 (74 B), twin 0x5c08d8 PaletteCtrl::read (similarity 1.0)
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
// ==== FUN_004e7d54 @ 0x4E7D54
// [vtable] SimGui::GuiBmpList slot 0

/* [vtable] SimGui::GuiBmpList slot 0 */

void FUN_004e7d54(int param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  (**(code **)(*param_2 + 0x1c))(param_2,8,param_1 + 0x2e0);
  (**(code **)(*param_2 + 0x1c))(param_2,0x51,param_1 + 0x2f4);
  FUN_004e775c(param_1,param_2,param_3,param_4);
  return;
}
```

## target 0x4e7d08 (74 B), twin 0x5c08d8 PaletteCtrl::read (similarity 1.0)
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
// ==== FUN_004e7d08 @ 0x4E7D08
// [vtable] SimGui::GuiBmpList slot 1

/* [vtable] SimGui::GuiBmpList slot 1 */

void FUN_004e7d08(int param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  (**(code **)(*param_2 + 0x18))(param_2,8,param_1 + 0x2e0);
  (**(code **)(*param_2 + 0x18))(param_2,0x51,param_1 + 0x2f4);
  FUN_004e7718(param_1,param_2,param_3,param_4);
  return;
}
```

## target 0x4e7718 (65 B), twin 0x5c8ab4 @SimGui@BitmapBox@write$qqrr8StreamIOii (similarity 1.0)
Twin source (recon/simgui/code/simGuiBitmapBox.cpp, symbol @SimGui@BitmapBox@write$qqrr8StreamIOii):
```cpp
Persistent::Base::Error BitmapBox::write( StreamIO &sio, int version, int user )
{
   sio.write(bmaTag);
   return Parent::write(sio, version, user);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004e7718 @ 0x4E7718
// [vtable] SimGui::GuiCellList slot 1

/* [vtable] SimGui::GuiCellList slot 1 */

void FUN_004e7718(int param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 local_c;
  undefined4 local_8;
  
  local_c = *(undefined4 *)(param_1 + 0x2f0);
  local_8 = param_3;
  (**(code **)(*param_2 + 0x18))(param_2,4,&local_c);
  FUN_005c0f1c(param_1,param_2,local_8,param_4);
  return;
}
```

## target 0x4e71fc (30 B), twin 0x5bdd64 @SimGui@ArrayCtrl@onKeyRepeat$qqrrx12SimGui@Event (similarity 1.0)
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
// ==== FUN_004e71fc @ 0x4E71FC
// [vtable] SimGui::GuiCellList slot 68

/* [vtable] SimGui::GuiCellList slot 68 */

void FUN_004e71fc(int *param_1)

{
  if (*(int **)(param_1[0x20] + 0x268) == param_1 + 0x1b) {
    (**(code **)(*param_1 + 0xec))();
  }
  return;
}
```

## target 0x4e795c (29 B), twin 0x5c051c @SimGui@BitmapCtrl@onAdd$qqrv (similarity 1.0)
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
// ==== FUN_004e795c @ 0x4E795C
// [vtable] SimGui::GuiBmpList slot 13

/* [vtable] SimGui::GuiBmpList slot 13 */

undefined4 FUN_004e795c(undefined4 param_1)

{
  char cVar1;
  
  cVar1 = SimpleText__onAdd(param_1);
  if (cVar1 == '\0') {
    return 0;
  }
  FUN_004e797c(param_1);
  return 1;
}
```

## target 0x446370 (146 B), twin 0x6a36d4 BayWatch::onIDM_BW_COPY (similarity 1.0)
Twin source (recon/common/code/BayWatch.cpp, symbol @BayWatch@onIDM_BW_COPY$qqrp6HWND__ui):
```cpp
void BayWatch::onIDM_BW_COPY( HWND, UINT )
{
   
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_00446370 @ 0x446370

void FUN_00446370(void)

{
  return;
}
```

## target 0x443c74 (64 B), twin 0x6a36d4 BayWatch::onIDM_BW_COPY (similarity 1.0)
Twin source (recon/common/code/BayWatch.cpp, symbol @BayWatch@onIDM_BW_COPY$qqrp6HWND__ui):
```cpp
void BayWatch::onIDM_BW_COPY( HWND, UINT )
{
   
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_00443c74 @ 0x443C74
// [code target] call x3

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* [code target] call x3 */

void FUN_00443c74(void)

{
  return;
}
```

## target 0x443a4c (58 B), twin 0x672990 SimTrigger::processQuery (similarity 1.0)
Twin source (recon/common/code/simTrigger.cpp, symbol @SimTrigger@processQuery$qqrp8SimQuery):
```cpp
bool SimTrigger::processQuery(SimQuery *query)
{
   switch (query->type)
   {
      onQuery(SimObjectTransformQuery);
      onQuery(SimCollisionImageQuery);
      onQuery(SimRenderQueryImage);
      onQuery(SimImageTransformQuery);
   }
   return (Parent::processQuery(query));
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== Turret__processQuery @ 0x443A4C
// [carried:vtable-override] Turret::processQuery

/* [carried:vtable-override] Turret::processQuery */

void Turret__processQuery(undefined4 param_1,int *param_2)

{
  int iVar1;
  
  iVar1 = *param_2;
  if (iVar1 == 0x402) {
    FUN_00443a2c();
    return;
  }
  if (iVar1 == 0x407) {
    FUN_00443b78();
    return;
  }
  if (iVar1 == 0x493) {
    FUN_00443ac0();
    return;
  }
  if (iVar1 == 0x494) {
    FUN_00443a88();
    return;
  }
  FUN_0045171c();
  return;
}
```

## target 0x4453a4 (49 B), twin 0x5bb950 @SimGui@EditControl@selectionContains$qqrp14SimGui@Control (similarity 1.0)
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
// ==== FUN_004453a4 @ 0x4453A4

undefined4 FUN_004453a4(int param_1,int param_2)

{
  int *piVar1;
  
  piVar1 = *(int **)(param_1 + 0x1010);
  while( true ) {
    if (piVar1 == (int *)(*(int *)(param_1 + 0x1004) * 4 + *(int *)(param_1 + 0x1010))) {
      return 0;
    }
    if (param_2 == *piVar1) break;
    piVar1 = piVar1 + 1;
  }
  return 1;
}
```

## target 0x444da4 (19 B), twin 0x5b4854 Canvas::paint (similarity 1.0)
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
// ==== FUN_00444da4 @ 0x444DA4
// [code target] call x1

/* [code target] call x1 */

void FUN_00444da4(undefined4 param_1)

{
  FUN_004455e0(param_1);
  FUN_004467c4(param_1);
  return;
}
```

## target 0x4dc410 (120 B), twin 0x5cb36c @SimGui@TextList@clearEntry$qqrp21SimGui@TextList@Entry (similarity 1.0)
Twin source (recon/simgui/code/simGuiTextList.cpp, symbol @SimGui@TextList@clearEntry$qqrp21SimGui@TextList@Entry):
```cpp
void TextList::clearEntry(TextList::Entry *entry)
{
   if (entry->text)
      delete[] entry->text; 
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== SimGui__GuiComboPopUp__onPreRender @ 0x4DC410
// [carried:vtable-override] SimGui::GuiComboPopUp::onPreRender

/* [carried:vtable-override] SimGui::GuiComboPopUp::onPreRender */

void SimGui__GuiComboPopUp__onPreRender(int param_1)

{
  if (*(int *)(param_1 + 0x1c0) != 0) {
    Control__setUpdateRegion();
  }
  return;
}
```

## target 0x4dc8c0 (58 B), twin 0x5cd6a4 @SimGui@ComboPopUp@onDeleteNotify$qqrp9SimObject (similarity 1.0)
Twin source (recon/simgui/code/simGuiComboBox.cpp, symbol @SimGui@ComboPopUp@onDeleteNotify$qqrp9SimObject):
```cpp
void ComboPopUp::onDeleteNotify(SimObject *object)
{
   if (object == parentCb)
      parentCb = NULL;
   if (object == ac)
      ac = NULL;
   if (object == sc)
      sc = NULL;

   Parent::onDeleteNotify(object);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== SimGui__GuiComboPopUp__onDeleteNotify @ 0x4DC8C0
// [carried:vtable-override] SimGui::GuiComboPopUp::onDeleteNotify

/* [carried:vtable-override] SimGui::GuiComboPopUp::onDeleteNotify */

void SimGui__GuiComboPopUp__onDeleteNotify(int param_1,int param_2)

{
  if (param_2 == *(int *)(param_1 + 0x1bc)) {
    *(undefined4 *)(param_1 + 0x1bc) = 0;
  }
  if (param_2 == *(int *)(param_1 + 0x1c4)) {
    *(undefined4 *)(param_1 + 0x1c4) = 0;
  }
  if (param_2 == *(int *)(param_1 + 0x1c0)) {
    *(undefined4 *)(param_1 + 0x1c0) = 0;
  }
  SimSet__onDeleteNotify();
  return;
}
```

## target 0x4dd4bc (45 B), twin 0x5cd7e0 @SimGui@ComboBox@onDeleteNotify$qqrp9SimObject (similarity 1.0)
Twin source (recon/simgui/code/simGuiComboBox.cpp, symbol @SimGui@ComboBox@onDeleteNotify$qqrp9SimObject):
```cpp
void ComboBox::onDeleteNotify(SimObject *object)
{
   if (object == popUpCtrl)
   {
      clearNotify(popUpCtrl);
      popUpCtrl = NULL;
   }
   Parent::onDeleteNotify(object);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004dd4bc @ 0x4DD4BC
// [vtable] SimGui::GuiComboBox slot 18

/* [vtable] SimGui::GuiComboBox slot 18 */

void FUN_004dd4bc(int param_1,int param_2)

{
  if (param_2 == *(int *)(param_1 + 0x300)) {
    SimObject__clearNotify(param_1,*(int *)(param_1 + 0x300));
    *(undefined4 *)(param_1 + 0x300) = 0;
  }
  SimSet__onDeleteNotify(param_1,param_2);
  return;
}
```

## target 0x4dd3b8 (34 B), twin 0x5cd968 @SimGui@ComboBox@updateFromArrayCtrl$qqrv (similarity 1.0)
Twin source (recon/simgui/code/simGuiComboBox.cpp, symbol @SimGui@ComboBox@updateFromArrayCtrl$qqrv):
```cpp
void ComboBox::updateFromArrayCtrl()
{
   AssertFatal(popUpCtrl && popUpCtrl->getArrayCtrl(), "pop up control is missing a text list");
   TextList *tl = (TextList*)(popUpCtrl->getArrayCtrl());
   setText(tl->getSelectedText());
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004dd3b8 @ 0x4DD3B8
// [code target] call x19

/* [code target] call x19 */

void FUN_004dd3b8(int *param_1)

{
  undefined4 uVar1;
  
  uVar1 = FUN_004e388c(*(undefined4 *)(param_1[0xc0] + 0x1c4));
  (**(code **)(*param_1 + 0x104))(param_1,uVar1);
  return;
}
```

## target 0x4dd49c (32 B), twin 0x5cd7c0 @SimGui@ComboBox@onRemove$qqrv (similarity 1.0)
Twin source (recon/simgui/code/simGuiComboBox.cpp, symbol @SimGui@ComboBox@onRemove$qqrv):
```cpp
void ComboBox::onRemove()
{
   if (popUpCtrl)
      manager->deleteObject(popUpCtrl);

   Parent::onRemove();
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004dd49c @ 0x4DD49C
// [vtable] SimGui::GuiComboBox slot 14

/* [vtable] SimGui::GuiComboBox slot 14 */

void FUN_004dd49c(int param_1)

{
  if (*(int *)(param_1 + 0x300) != 0) {
    SimManager__deleteObject(*(undefined4 *)(param_1 + 0x44),*(int *)(param_1 + 0x300));
  }
  Control__onRemove(param_1);
  return;
}
```

## target 0x4dc3f0 (29 B), twin 0x5cd470 @SimGui@ComboPopUp@setPos$qqrll (similarity 1.0)
Twin source (recon/simgui/code/simGuiComboBox.cpp, symbol @SimGui@ComboPopUp@setPos$qqrll):
```cpp
void ComboPopUp::setPos(Int32 x, Int32 y)
{
   if (sc)
      sc->position.set(x,y);
   setUpdate();
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004dc3f0 @ 0x4DC3F0
// [code target] call x1

/* [code target] call x1 */

void FUN_004dc3f0(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x1c0);
  if (iVar1 != 0) {
    *(undefined4 *)(iVar1 + 0x19c) = param_2;
    *(undefined4 *)(iVar1 + 0x1a0) = param_3;
  }
  Control__setUpdate();
  return;
}
```

## target 0x4dc884 (18 B), twin 0x56e168 SimTerrain::updateBoundingBox (similarity 1.0)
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
// ==== SimGui__GuiComboPopUp__vfunc_54 @ 0x4DC884
// [carried:vtable-slot] SimGui::GuiComboPopUp::vfunc_54

/* [carried:vtable-slot] SimGui::GuiComboPopUp::vfunc_54 */

void SimGui__GuiComboPopUp__vfunc_54(int param_1)

{
  if (*(int *)(param_1 + 0x1bc) != 0) {
    FUN_004dd34c(*(int *)(param_1 + 0x1bc));
  }
  return;
}
```

## target 0x426a54 (250 B), twin 0x6a36e0 BayWatch::onIDM_BW_DEBUG (similarity 1.0)
Twin source (recon/common/code/BayWatch.cpp, symbol @BayWatch@onIDM_BW_DEBUG$qqrp6HWND__ui):
```cpp
void BayWatch::onIDM_BW_DEBUG( HWND, UINT )
{
   DebugBreak();      
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_00426a54 @ 0x426A54

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00426a54(void)

{
  FUN_0064d4a5();
  return;
}
```

## target 0x42d8f0 (18 B), twin 0x57c380 ? (similarity 1.0)
Twin source (recon/sim/code/simContainer.cpp, symbol ?):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0042d8f0 @ 0x42D8F0
// [code target] call x11

/* [code target] call x11 */

void FUN_0042d8f0(int *param_1,int *param_2,int *param_3)

{
  for (; (param_2 != param_1 && (*param_3 != *param_1)); param_1 = param_1 + 1) {
  }
  return;
}
```

