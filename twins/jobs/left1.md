# Twin job left1: 54 leftovers of the haiku jobs (sonnet pass)

Goal and rules as in any twin job (your agent instructions). Write `work/twins/left1/code/left1.cpp` and test with
`.venv/bin/python -I scripts/try_func.py work/twins/left1/code/left1.cpp SYMBOL-SUBSTRING 0xADDR SIZE`.
Each target was tried by a cheaper agent: its best attempt is in `work/twins/<job>/code/<job>.cpp` (search for the guessed name);
start from it. The decompilation can be wrong (float code shown as an empty stub or a thunk): when the DIFF shows code the
decompilation lacks, read the retail code with `.venv/bin/python -I scripts/retdis.py 0xADDR SIZE` and write from that.
If a DIFF remains only at the very end, retry with a size up to 12 B larger (float constants after ret).
Append results with job `left1` to work/twins/results.csv. At most 4 tries per target.

Earlier: job07, DIFF, 3 tries, 59.5%, name CMDConsole_g::addConsumer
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

Earlier: job07, DIFF, 2 tries, 85.1%, name DropPod_g::~DropPod_g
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

Earlier: job07, DIFF, 1 tries, 53.5%, name SimSoundSource_g::~SimSoundSource_g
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

Earlier: job07, DIFF, 1 tries, 5.7%, name glAccum_g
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

Earlier: job07, DIFF, 1 tries, 22.2%, name BayWatch_g::onIDM_BW_DEBUG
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

Earlier: job07, DIFF, 1 tries, 13.3%, name BayWatch_g::onIDM_BW_UNK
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

Earlier: job07, DIFF, 1 tries, 4.7%, name BayWatch_g::onIDM_BW_COPY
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

Earlier: job07, DIFF, 3 tries, 71.4%, name SimActionHandler_g::processEvent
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

Earlier: job01, DIFF, 4 tries, 42.6%, name AnimateBMA::loadBma
## target 0x4f4a20 (297 B), twin 0x5b27a0 @SimGui@AnimateBMA@loadBma$qqrl (similarity 1.0)
Twin source (recon/simgui/code/SimGuiAnimateBMA.cpp, symbol @SimGui@AnimateBMA@loadBma$qqrl):
```cpp
void AnimateBMA::loadBma(Int32 _bmaTag)
{
   bmaTag = _bmaTag;
   hBma = SimResource::loadByTag(manager, bmaTag, true);
   if ((bool)hBma)
   {
      for (int i = 0; i < hBma->numBitmaps; i++)
         hBma->getBitmap(i)->attribute |= BMA_TRANSPARENT;
      extent.set(hBma->getBitmap(0)->width, hBma->getBitmap(0)->height);
   }
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004f4a20 @ 0x4F4A20
// [code target] call x2

/* [code target] call x2 */

void FUN_004f4a20(int param_1,undefined4 param_2)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  bool bVar4;
  int iVar5;
  int iVar6;
  
  *(undefined4 *)(param_1 + 0x2ec) = param_2;
  piVar1 = (int *)(param_1 + 0x2e0);
  iVar5 = SimResource__loadByTag(*(undefined4 *)(param_1 + 0x44),param_2,1);
  iVar6 = *piVar1;
  if (iVar6 != 0) {
    ResourceManager__unlock(*(undefined4 *)(iVar6 + 0x40),iVar6,0);
  }
  *piVar1 = iVar5;
  if ((*piVar1 == 0) || (*(int *)(*piVar1 + 0x14) == 0)) {
    bVar4 = false;
  }
  else {
    bVar4 = true;
  }
  if (bVar4) {
    for (iVar6 = 0; iVar6 < *(int *)(*(int *)(*(int *)(param_1 + 0x2e0) + 0x14) + 0xc);
        iVar6 = iVar6 + 1) {
      piVar1 = *(int **)(*(int *)(param_1 + 0x2e0) + 0x14);
      if (piVar1[2] == 0) {
        iVar5 = *(int *)(*piVar1 + iVar6 * 4);
      }
      else {
        iVar5 = FUN_00648254(piVar1,iVar6);
        if (iVar5 == -1) {
          iVar5 = 0;
        }
        else {
          iVar5 = *(int *)(*piVar1 + iVar5 * 4);
        }
      }
      *(uint *)(iVar5 + 0x30) = *(uint *)(iVar5 + 0x30) | 1;
    }
    piVar1 = *(int **)(*(int *)(param_1 + 0x2e0) + 0x14);
    if (piVar1[2] == 0) {
      iVar6 = *(int *)*piVar1;
    }
    else {
      iVar6 = FUN_00648254(piVar1,0);
      if (iVar6 == -1) {
        iVar6 = 0;
      }
      else {
        iVar6 = *(int *)(*piVar1 + iVar6 * 4);
      }
    }
    uVar2 = *(undefined4 *)(iVar6 + 0x10);
    piVar1 = *(int **)(*(int *)(param_1 + 0x2e0) + 0x14);
    if (piVar1[2] == 0) {
      iVar6 = *(int *)*piVar1;
    }
    else {
      iVar6 = FUN_00648254(piVar1,0);
      if (iVar6 == -1) {
        iVar6 = 0;
      }
      else {
        iVar6 = *(int *)(*piVar1 + iVar6 * 4);
      }
    }
    uVar3 = *(undefined4 *)(iVar6 + 0x14);
    *(undefined4 *)(param_1 + 0x1a4) = uVar2;
    *(undefined4 *)(param_1 + 0x1a8) = uVar3;
  }
  return;
}
```

Earlier: job01, DIFF, 4 tries, 82.6%, name AnimateBMA::onPreRender
## target 0x4f4b4c (221 B), twin 0x5b28cc @SimGui@AnimateBMA@onPreRender$qqrv (similarity 1.0)
Twin source (recon/simgui/code/SimGuiAnimateBMA.cpp, symbol @SimGui@AnimateBMA@onPreRender$qqrv):
```cpp
void AnimateBMA::onPreRender()
{
   if (!isVisible() || !(bool)hBma || (!looping && !animating))
      return;

   SimTime deltaTime = manager->getCurrentTime();
   deltaTime -= lastFrameTime;
   if (deltaTime > timePerFrame)
   {
      frame++;
      
      if (frame >= hBma->getCount() + sleepBetweenLoop)
      {
         frame = 0;
         if (!looping)
         {
            animating = false;
            setVisible(false);
         }
      }

      lastFrameTime = manager->getCurrentTime();
      setUpdate();
   }
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004f4b4c @ 0x4F4B4C
// [vtable] SimGui::GuiBmaAnimate slot 43

/* [vtable] SimGui::GuiBmaAnimate slot 43 */

void FUN_004f4b4c(int *param_1)

{
  bool bVar1;
  
  if ((*(byte *)(param_1 + 100) & 1) != 0) {
    if ((param_1[0xb8] == 0) || (*(int *)(param_1[0xb8] + 0x14) == 0)) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    if ((bVar1) && ((*(char *)((int)param_1 + 0x2f9) != '\0' || ((char)param_1[0xbe] != '\0')))) {
      if ((float)param_1[0xbc] < *(float *)(param_1[0x11] + 0x80) - (float)param_1[0xb9]) {
        param_1[0xba] = param_1[0xba] + 1;
        if ((*(int *)(*(int *)(param_1[0xb8] + 0x14) + 0xc) + param_1[0xbd] <= param_1[0xba]) &&
           (param_1[0xba] = 0, *(char *)((int)param_1 + 0x2f9) == '\0')) {
          *(undefined1 *)(param_1 + 0xbe) = 0;
          (**(code **)(*param_1 + 0x9c))(param_1,0);
        }
        param_1[0xb9] = *(int *)(param_1[0x11] + 0x80);
        Control__setUpdate(param_1);
      }
    }
  }
  return;
}
```

Earlier: job01, DIFF, 1 tries, 42.2%, name AnimateBMA::onRender
## target 0x4f4c2c (207 B), twin 0x5b29ac @SimGui@AnimateBMA@onRender$qqrp10GFXSurface7Point2Irx5Box2I (similarity 1.0)
Twin source (recon/simgui/code/SimGuiAnimateBMA.cpp, symbol @SimGui@AnimateBMA@onRender$qqrp10GFXSurface7Point2Irx5Box2I):
```cpp
void AnimateBMA::onRender(GFXSurface *sfc, Point2I offset, const Box2I &)
{
   if (!(bool)hBma)
      return;

   if (frame < hBma->getCount())
      sfc->drawBitmap2d(hBma->getBitmap(frame), &offset);
   else
      sfc->drawBitmap2d(hBma->getBitmap(hBma->getCount() - 1), &offset);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004f4c2c @ 0x4F4C2C
// [vtable] SimGui::GuiBmaAnimate slot 30

/* [vtable] SimGui::GuiBmaAnimate slot 30 */

void FUN_004f4c2c(int param_1,int param_2,undefined4 param_3,undefined1 param_4)

{
  int *piVar1;
  bool bVar2;
  int iVar3;
  undefined4 uVar4;
  
  if ((*(int *)(param_1 + 0x2e0) == 0) || (*(int *)(*(int *)(param_1 + 0x2e0) + 0x14) == 0)) {
    bVar2 = false;
  }
  else {
    bVar2 = true;
  }
  if (bVar2) {
    piVar1 = *(int **)(*(int *)(param_1 + 0x2e0) + 0x14);
    iVar3 = *(int *)(param_1 + 0x2e8);
    if (iVar3 < piVar1[3]) {
      if (piVar1[2] == 0) {
        uVar4 = *(undefined4 *)(*piVar1 + iVar3 * 4);
      }
      else {
        iVar3 = FUN_00648254(piVar1,iVar3);
        if (iVar3 == -1) {
          uVar4 = 0;
        }
        else {
          uVar4 = *(undefined4 *)(*piVar1 + iVar3 * 4);
        }
      }
      (**(code **)(*(int *)(param_2 + 4) + 0x14))(param_2,uVar4,&param_4,0);
    }
    else {
      piVar1 = *(int **)(*(int *)(param_1 + 0x2e0) + 0x14);
      if (piVar1[2] == 0) {
        uVar4 = *(undefined4 *)(*piVar1 + (piVar1[3] + -1) * 4);
      }
      else {
        iVar3 = FUN_00648254(piVar1,piVar1[3] + -1);
        if (iVar3 == -1) {
          uVar4 = 0;
        }
        else {
          uVar4 = *(undefined4 *)(*piVar1 + iVar3 * 4);
        }
      }
      (**(code **)(*(int *)(param_2 + 4) + 0x14))(param_2,uVar4,&param_4,0);
    }
  }
  return;
}
```

Earlier: job01, DIFF, 2 tries, 44.0%, name AnimateBMA::inspectWrite
## target 0x4f4da0 (207 B), twin 0x5b2b20 SimGui::AnimateBMA::onRender (similarity 1.0)
Twin source (recon/simgui/code/SimGuiAnimateBMA.cpp, symbol @SimGui@AnimateBMA@inspectWrite$qqrp7Inspect):
```cpp
void AnimateBMA::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);

   insp->write(IDITG_PBA_TAG, true, "IDPBA*" , (Int32)bmaTag);
   insp->write(IDITG_BMA_FRAME_TIME			   , timePerFrame);
   insp->write(IDITG_BMA_CONTINUOUS_PLAY     , looping);
   insp->write(IDITG_BMA_LOOP_WAIT_TIME	   , sleepBetweenLoop);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004f4da0 @ 0x4F4DA0
// [vtable] SimGui::GuiBmaAnimate slot 12

/* WARNING: Removing unreachable block (ram,0x004f4ddc) */
/* [vtable] SimGui::GuiBmaAnimate slot 12 */

void FUN_004f4da0(int param_1,undefined4 param_2)

{
  byte bVar1;
  undefined1 auStackY_c51 [3029];
  undefined4 uVar2;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined1 local_68 [4];
  undefined1 local_64;
  undefined4 local_63;
  undefined2 uStack_5f;
  undefined1 auStack_5d [77];
  undefined4 local_10;
  
  bVar1 = 0;
  SimpleText__inspectWrite(param_1,param_2);
  uVar2 = *(undefined4 *)(param_1 + 0x2ec);
  local_64 = 1;
  local_63 = DAT_006d98c1;
  *(undefined2 *)(auStack_5d + (uint)bVar1 * -8 + -2) = (&DAT_006d98c5)[(uint)bVar1 * -4];
  auStack_5d[(uint)bVar1 * -4 + (uint)bVar1 * -8] =
       (&DAT_006d98c7)[(uint)bVar1 * -4 + (uint)bVar1 * -8];
  local_10 = uVar2;
  FUN_00591e98(param_2,7,0x10c8fb,&local_64,0x58);
  local_74 = *(undefined4 *)(param_1 + 0x2f0);
  FUN_00591e98(param_2,4,0x10c8f4,&local_74,4);
  local_6c = *(undefined4 *)(param_1 + 0x2f4);
  local_70 = 0;
  FUN_00591e98(param_2,3,0x10c8f4,&local_70,8);
  local_68[0] = *(undefined1 *)(param_1 + 0x2f9);
  FUN_00591e98(param_2,5,0x10c8f4,local_68,1);
  return;
}
```

Earlier: job01, DIFF, 2 tries, 91.6%, name AnimateBMA::read
## target 0x4f4fa4 (253 B), twin 0x5b2d20 SimGui::AnimateBMA::inspectWrite (similarity 1.0)
Twin source (recon/simgui/code/SimGuiAnimateBMA.cpp, symbol @SimGui@AnimateBMA@read$qqrr8StreamIOii):
```cpp
Persistent::Base::Error AnimateBMA::read( StreamIO &sio, int version, int user)
{
   Int32 dummy;
   
   //read the bma array tag
   sio.read(&bmaTag);
   
   //read the time Per frame
   sio.read(&timePerFrame);
   
   //read the looping flag
   sio.read(&dummy);
   looping = !dummy;
   
   //read the time between loops
   sio.read(&sleepBetweenLoop);
   
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);
   sio.read(&dummy);

   return Parent::read(sio, version, user);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004f4fa4 @ 0x4F4FA4
// [vtable] SimGui::GuiBmaAnimate slot 0

/* [vtable] SimGui::GuiBmaAnimate slot 0 */

void FUN_004f4fa4(int param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  int local_c;
  undefined4 local_8;
  
  local_8 = param_3;
  (**(code **)(*param_2 + 0x1c))(param_2,4,&local_c);
  (**(code **)(*param_2 + 0x1c))(param_2,4,&local_c);
  (**(code **)(*param_2 + 0x1c))(param_2,4,&local_c);
  (**(code **)(*param_2 + 0x1c))(param_2,4,&local_c);
  (**(code **)(*param_2 + 0x1c))(param_2,4,&local_c);
  (**(code **)(*param_2 + 0x1c))(param_2,4,&local_c);
  (**(code **)(*param_2 + 0x1c))(param_2,4,&local_c);
  (**(code **)(*param_2 + 0x1c))(param_2,4,&local_c);
  (**(code **)(*param_2 + 0x1c))(param_2,4,&local_c);
  *(bool *)(param_1 + 0x2f9) = local_c == 0;
  (**(code **)(*param_2 + 0x1c))(param_2,4,param_1 + 0x2f4);
  (**(code **)(*param_2 + 0x1c))(param_2,4,param_1 + 0x2f0);
  (**(code **)(*param_2 + 0x1c))(param_2,4,param_1 + 0x2ec);
  FUN_005c102c(param_1,param_2,local_8,param_4);
  return;
}
```

Earlier: job01, DIFF, 3 tries, 86.8%, name HudButton::read
## target 0x50aaf8 (96 B), twin 0x5c7ab8 @SimGui@TSControl@read$qqrr8StreamIOii (similarity 1.0)
Twin source (recon/simgui/code/simGuiTSCtrl.cpp, symbol @SimGui@TSControl@read$qqrr8StreamIOii):
```cpp
Persistent::Base::Error TSControl::read( StreamIO &sio, int version, int user)
{
   sio.read(&produce3DMouseEvents);

   return Parent::read(sio, version, user);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0050aaf8 @ 0x50AAF8
// [vtable] SimGui::HudButton slot 0

/* [vtable] SimGui::HudButton slot 0 */

void FUN_0050aaf8(int param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  char local_d;
  int local_c;
  undefined4 local_8;
  
  local_c = param_1 + 0x2e0;
  local_d = '\0';
  local_8 = param_3;
  (**(code **)(*param_2 + 0x1c))(param_2,1,&local_d);
  *(bool *)local_c = local_d != '\0';
  FUN_005c102c(param_1,param_2,local_8,param_4);
  return;
}
```

Earlier: job01, DIFF, 4 tries, 92.7%, name HudButton::inspectWrite
## target 0x50ab84 (53 B), twin 0x5c7a10 @SimGui@TSControl@inspectWrite$qqrp7Inspect (similarity 1.0)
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
// ==== FUN_0050ab84 @ 0x50AB84
// [vtable] SimGui::HudButton slot 12

/* [vtable] SimGui::HudButton slot 12 */

void FUN_0050ab84(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 local_c;
  
  local_c = param_3;
  SimpleText__inspectWrite(param_1,param_2);
  local_c = CONCAT31(local_c._1_3_,*(undefined1 *)(param_1 + 0x2e0));
  FUN_00591e98(param_2,5,0x61a96,&local_c,1);
  return;
}
```

Earlier: job01, DIFF, 3 tries, 92.7%, name HudForceExitButton::inspectWrite
## target 0x50ac18 (53 B), twin 0x5c7a10 @SimGui@TSControl@inspectWrite$qqrp7Inspect (similarity 1.0)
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
// ==== FUN_0050ac18 @ 0x50AC18
// [vtable] SimGui::HudForceExitButton slot 12

/* [vtable] SimGui::HudForceExitButton slot 12 */

void FUN_0050ac18(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 local_c;
  
  local_c = param_3;
  FUN_0050ab84(param_1,param_2);
  local_c = CONCAT31(local_c._1_3_,*(undefined1 *)(param_1 + 0x2e4));
  FUN_00591e98(param_2,5,0x61a96,&local_c,1);
  return;
}
```

Earlier: job01, DIFF, 2 tries, 88.2%, name HudButton::inspectRead
## target 0x50ab58 (44 B), twin 0x5c7a48 @SimGui@TSControl@inspectRead$qqrp7Inspect (similarity 1.0)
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
// ==== FUN_0050ab58 @ 0x50AB58
// [vtable] SimGui::HudButton slot 11

/* [vtable] SimGui::HudButton slot 11 */

void FUN_0050ab58(int param_1,undefined4 param_2)

{
  SimpleText__inspectRead(param_1,param_2);
  FUN_00592090(param_2,5,0x61a96,param_1 + 0x2e0,1);
  return;
}
```

Earlier: job01, DIFF, 2 tries, 88.2%, name HudForceExitButton::inspectRead
## target 0x50abec (44 B), twin 0x5c7a48 @SimGui@TSControl@inspectRead$qqrp7Inspect (similarity 1.0)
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
// ==== FUN_0050abec @ 0x50ABEC
// [vtable] SimGui::HudForceExitButton slot 11

/* [vtable] SimGui::HudForceExitButton slot 11 */

void FUN_0050abec(int param_1,undefined4 param_2)

{
  FUN_0050ab58(param_1,param_2);
  FUN_00592090(param_2,5,0x61a96,param_1 + 0x2e4,1);
  return;
}
```

Earlier: job01, DIFF, 2 tries, 86.8%, name HudForceExitButton::read
## target 0x50ac94 (96 B), twin 0x5c7ab8 @SimGui@TSControl@read$qqrr8StreamIOii (similarity 1.0)
Twin source (recon/simgui/code/simGuiTSCtrl.cpp, symbol @SimGui@TSControl@read$qqrr8StreamIOii):
```cpp
Persistent::Base::Error TSControl::read( StreamIO &sio, int version, int user)
{
   sio.read(&produce3DMouseEvents);

   return Parent::read(sio, version, user);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0050ac94 @ 0x50AC94
// [vtable] SimGui::HudForceExitButton slot 0

/* [vtable] SimGui::HudForceExitButton slot 0 */

void FUN_0050ac94(int param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  char local_d;
  int local_c;
  undefined4 local_8;
  
  local_c = param_1 + 0x2e4;
  local_d = '\0';
  local_8 = param_3;
  (**(code **)(*param_2 + 0x1c))(param_2,1,&local_d);
  *(bool *)local_c = local_d != '\0';
  FUN_0050aaf8(param_1,param_2,local_8,param_4);
  return;
}
```

Earlier: job01, DIFF, 4 tries, 60.0%, name EditControl::selectionContains
## target 0x479fbc (49 B), twin 0x5bb950 @SimGui@EditControl@selectionContains$qqrp14SimGui@Control (similarity 1.0)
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
// ==== FUN_00479fbc @ 0x479FBC
// [code target] call x3

/* [code target] call x3 */

undefined4 FUN_00479fbc(int param_1,int param_2)

{
  int *piVar1;
  
  piVar1 = *(int **)(param_1 + 0x990);
  while( true ) {
    if (piVar1 == (int *)(*(int *)(param_1 + 0x984) * 4 + *(int *)(param_1 + 0x990))) {
      return 0;
    }
    if (param_2 == *piVar1) break;
    piVar1 = piVar1 + 1;
  }
  return 1;
}
```

Earlier: job03, DIFF, 1 tries, 0.0%, name BayWatch_g::onIDM_BW_COPY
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

Earlier: job03, DIFF, 1 tries, 0.0%, name BayWatch_g::onIDM_BW_COPY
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

Earlier: job03, DIFF, 3 tries, 15.6%, name ComboPopUp_g::onPreRender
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

Earlier: job03, DIFF, 1 tries, 4.8%, name BayWatch_g::onIDM_BW_DEBUG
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

Earlier: job04, DIFF, 4 tries, 90.5%, name SimpleText::setFont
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

Earlier: job04, DIFF, 1 tries, 90.5%, name SimpleText::setFont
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

Earlier: job04, DIFF, 1 tries, 90.5%, name SimpleText::setFont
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

Earlier: job04, DIFF, 1 tries, 90.5%, name SimpleText::setFont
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

Earlier: job04, DIFF, 1 tries, 90.5%, name SimpleText::setFont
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

Earlier: job04, DIFF, 4 tries, 51.5%, name TextEdit::inspectWrite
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

Earlier: job04, ERROR, 0 tries, 0%, name FunctionNotAttempted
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

Earlier: job04, DIFF, 4 tries, 96.3%, name AngleWrap::wrap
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

Earlier: job04, DIFF, 2 tries, 90.0%, name SimContainer::SimContainer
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

Earlier: job04, DIFF, 1 tries, 85.7%, name ProgressCtrl::ProgressCtrl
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

Earlier: job04, DIFF, 1 tries, 58.8%, name SoundSource::inspectWrite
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

Earlier: job04, DIFF, 2 tries, 75.8%, name PaletteCtrl::read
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

Earlier: job04, DIFF, 1 tries, 75.8%, name GuiScanxEntry::read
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

Earlier: job04, DIFF, 1 tries, 92.3%, name TextWrap::setFont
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

Earlier: job05, DIFF, 3 tries, 75.8%, name PaletteCtrl::read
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

Earlier: job05, DIFF, 1 tries, 59.6%, name TextWrap::setFont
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

Earlier: job05, DIFF, 1 tries, 84.0%, name HudMtrShields::~HudMtrShields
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

Earlier: job05, DIFF, 1 tries, 84.0%, name HudMtrSelectPopUp::~HudMtrSelectPopUp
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

Earlier: job05, DIFF, 1 tries, 93.9%, name GFXSoftwareDevice::~GFXSoftwareDevice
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

Earlier: job05, DIFF, 1 tries, 45.5%, name GFXGlideDevice::lock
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

Earlier: job05, DIFF, 1 tries, 24.4%, name CMDerror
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

Earlier: job05, DIFF, 2 tries, 91.5%, name IRCClient::findPerson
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

Earlier: job05, DIFF, 1 tries, 42.1%, name GuiFancyScrollList::GuiFancyScrollList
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

Earlier: job05, DIFF, 1 tries, 44.4%, name ArrayCtrl::onKeyRepeat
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

Earlier: job05, DIFF, 1 tries, 10.3%, name BayWatch::onIDM_BW_DEBUG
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

Earlier: job05, DIFF, 1 tries, 51.7%, name SSTimerSet::DoubleSet::onAdd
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

Earlier: job05, DIFF, 1 tries, 51.7%, name SSTimerSet::FullSet::onAdd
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

Earlier: job05, DIFF, 1 tries, 21.2%, name Shadow::blurBitmap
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

Earlier: job05, DIFF, 2 tries, 54.5%, name SimVolumetric::processEvent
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

Earlier: job05, DIFF, 2 tries, 90.0%, name SimMarker::onSimImageTransformQuery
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

