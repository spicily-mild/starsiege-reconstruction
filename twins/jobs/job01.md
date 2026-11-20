# Twin job job01 (job01:class:SimGui::HudButton+SimGui::HudForceExitButton): 21 functions, 3629 B

Goal: for each target below, write C++ in `work/twins/job01/code/job01.cpp` that compiles to the same code as retail.
Each target has a twin that is already reconstructed (BSim similarity given): copy the twin, then change class, names and
offsets to what the target decompilation shows. Declare only what you need (a minimal class with the members at the right
offsets is fine: pad with `char _pad[N];`). Use `__fastcall` free functions or class methods as the twin does.
Test ONE function: `.venv/bin/python -I scripts/try_func.py work/twins/job01/code/job01.cpp SYMBOL-SUBSTRING 0xADDR SIZE`
(SAME-SHAPE = done; DIFF = read the first hunk and fix; at most 4 tries per function, then move on).
Rules: never edit recon/, tools/ or docs/; no inline asm or __emit__; names you invent are guesses.
When done, append one line per target to work/twins/results.csv: `addr,job,verdict,tries,similarity,guessed_name`.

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

## target 0x4f49dc (67 B), twin 0x5b275c @SimGui@AnimateBMA@onAdd$qqrv (similarity 1.0)
Twin source (recon/simgui/code/SimGuiAnimateBMA.cpp, symbol @SimGui@AnimateBMA@onAdd$qqrv):
```cpp
bool AnimateBMA::onAdd()
{
   if (!Parent::onAdd()) return (false);

   lastFrameTime = manager->getCurrentTime();
   loadBma(bmaTag);
   if (!looping)
      doNotLoop();

   return (true);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004f49dc @ 0x4F49DC
// [vtable] SimGui::GuiBmaAnimate slot 13

/* [vtable] SimGui::GuiBmaAnimate slot 13 */

undefined4 FUN_004f49dc(int param_1)

{
  char cVar1;
  
  cVar1 = SimpleText__onAdd(param_1);
  if (cVar1 == '\0') {
    return 0;
  }
  *(undefined4 *)(param_1 + 0x2e4) = *(undefined4 *)(*(int *)(param_1 + 0x44) + 0x80);
  FUN_004f4a20(param_1,*(undefined4 *)(param_1 + 0x2ec));
  if (*(char *)(param_1 + 0x2f9) == '\0') {
    FUN_004f49bc(param_1);
  }
  return 1;
}
```

## target 0x4504cc (513 B), twin 0x672054 SimTrigger::fnLookup (similarity 1.0)
Twin source (recon/common/code/simTrigger.cpp, symbol @SimTrigger@fnLookup$qqrpxct1ppc):
```cpp
void SimTrigger::fnLookup(const char *fn, const char *name, char **result)
{
   *result = NULL;
   char function[256];
   if (name)
   {
      strcpy(function,name);
      strcat(function,"::");
      strcat(function,fn);
      if (Console->isFunction(function))
         *result = strnew(function);
   }
   if (!*result && className)
   {
      strcpy(function,className);
      strcat(function,"::");
      strcat(function,fn);
      if (Console->isFunction(function))
         *result = strnew(function);
   }
   if (!*result)
   {
      if (Console->isFunction(fn))
         *result = strnew(fn);
   }
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004504cc @ 0x4504CC
// [code target] call x2

/* [code target] call x2 */

void FUN_004504cc(int param_1,char *param_2,char *param_3,int *param_4)

{
  char cVar1;
  char *pcVar2;
  uint uVar3;
  uint uVar4;
  char *pcVar5;
  char *pcVar6;
  byte bVar7;
  undefined1 uStack00000000;
  char local_108 [256];
  char *local_8;
  
  bVar7 = 0;
  *param_4 = 0;
  local_8 = param_3;
  if (param_3 != (char *)0x0) {
    uVar3 = 0xffffffff;
    do {
      pcVar5 = param_3;
      if (uVar3 == 0) break;
      uVar3 = uVar3 - 1;
      pcVar5 = param_3 + 1;
      cVar1 = *param_3;
      param_3 = pcVar5;
    } while (cVar1 != '\0');
    uVar3 = ~uVar3;
    pcVar5 = pcVar5 + -uVar3;
    pcVar2 = local_108;
    for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
      *(undefined4 *)pcVar2 = *(undefined4 *)pcVar5;
      pcVar5 = pcVar5 + 4;
      pcVar2 = pcVar2 + 4;
    }
    for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
      *pcVar2 = *pcVar5;
      pcVar5 = pcVar5 + 1;
      pcVar2 = pcVar2 + 1;
    }
    FUN_006a67b8();
    FUN_006a67b8();
    cVar1 = CMDConsole__isFunction(DAT_006fb57c,local_108);
    if (cVar1 != '\0') {
      if (&uStack00000000 == (undefined1 *)0x108) {
        pcVar2 = (char *)0x0;
      }
      else {
        FUN_006a6894();
        pcVar2 = (char *)FUN_004484b8();
        uVar3 = 0xffffffff;
        pcVar5 = local_108;
        do {
          pcVar6 = pcVar5;
          if (uVar3 == 0) break;
          uVar3 = uVar3 - 1;
          pcVar6 = pcVar5 + (uint)bVar7 * -2 + 1;
          cVar1 = *pcVar5;
          pcVar5 = pcVar6;
        } while (cVar1 != '\0');
        uVar3 = ~uVar3;
        pcVar5 = pcVar6 + -uVar3;
        pcVar6 = pcVar2;
        for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
          *(undefined4 *)pcVar6 = *(undefined4 *)pcVar5;
          pcVar5 = pcVar5 + ((uint)bVar7 * -2 + 1) * 4;
          pcVar6 = pcVar6 + ((uint)bVar7 * -2 + 1) * 4;
        }
        for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
          *pcVar6 = *pcVar5;
          pcVar5 = pcVar5 + (uint)bVar7 * -2 + 1;
          pcVar6 = pcVar6 + (uint)bVar7 * -2 + 1;
        }
      }
      *param_4 = (int)pcVar2;
    }
  }
  if ((*param_4 == 0) && (*(int *)(param_1 + 0x344) != 0)) {
    uVar3 = 0xffffffff;
    pcVar5 = *(char **)(param_1 + 0x344);
    do {
      pcVar2 = pcVar5;
      if (uVar3 == 0) break;
      uVar3 = uVar3 - 1;
      pcVar2 = pcVar5 + (uint)bVar7 * -2 + 1;
      cVar1 = *pcVar5;
      pcVar5 = pcV
```

## target 0x4506d0 (234 B), twin 0x672258 SimTrigger::fnResolve (similarity 1.0)
Twin source (recon/common/code/simTrigger.cpp, symbol @SimTrigger@fnResolve$qqrv):
```cpp
void SimTrigger::fnResolve()
{
   if (resolve)
   {
      delete [] onEnterFn;
      delete [] onContactFn;
      delete [] onLeaveFn;
      delete [] onAddFn;
      delete [] onEnabledFn;
      delete [] onDisabledFn;

      const char *name = getName();
      //-------------------------------------- resolve onEnter_
      fnLookup("trigger::onEnter", name, &onEnterFn);
      fnLookup("trigger::onContact", name, &onContactFn);
      fnLookup("trigger::onLeave", name, &onLeaveFn);
      fnLookup("trigger::onAdd", name, &onAddFn);
      fnLookup("trigger::onEnabled", name, &onEnabledFn);
      fnLookup("trigger::onDisabled", name, &onDisabledFn);
      resolve = false;
   }
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== StaticShape__vfunc_65 @ 0x4506D0
// [carried:vtable-slot] StaticShape::vfunc_65

/* [carried:vtable-slot] StaticShape::vfunc_65 */

void StaticShape__vfunc_65(int param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  if (*(char *)(param_1 + 0x334) != '\0') {
    uVar2 = *(undefined4 *)(param_1 + 0x348);
    uVar1 = FUN_0044854c();
    FUN_0044854c(uVar1,*(undefined4 *)(param_1 + 0x34c),uVar2,*(undefined4 *)(param_1 + 0x34c));
    FUN_0044854c();
    uVar2 = *(undefined4 *)(param_1 + 0x354);
    uVar1 = FUN_0044854c();
    FUN_0044854c(uVar1,*(undefined4 *)(param_1 + 0x358),uVar2,*(undefined4 *)(param_1 + 0x358));
    FUN_0044854c();
    uVar2 = *(undefined4 *)(param_1 + 4);
    FUN_004504cc(param_1,s_structure__onAdd_006ba295,uVar2,param_1 + 0x348);
    FUN_004504cc(param_1,s_structure__onAttacked_006ba2a6,uVar2,param_1 + 0x34c);
    FUN_004504cc(param_1,s_structure__onEnabled_006ba2bc,uVar2,param_1 + 0x350);
    FUN_004504cc(param_1,s_structure__onDisabled_006ba2d1,uVar2,param_1 + 0x354);
    FUN_004504cc(param_1,s_structure__onDestroyed_006ba2e7,uVar2,param_1 + 0x358);
    FUN_004504cc(param_1,s_structure__onScan_006ba2fe,uVar2,param_1 + 0x35c);
    *(undefined1 *)(param_1 + 0x334) = 0;
  }
  return;
}
```

## target 0x4570f0 (17 B), twin 0x68fa4c @SimStarField@setBottomVisible$qqr4bool (similarity 1.0)
Twin source (recon/simobjects/code/simStarField.cpp, symbol @SimStarField@setBottomVisible$qqr4bool):
```cpp
void SimStarField::setBottomVisible(bool _visible)
{
   bottomVisible = _visible;
   setMaskBits(Modified);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== StaticShape__vfunc_66 @ 0x4570F0
// [carried:vtable-slot] StaticShape::vfunc_66

/* [carried:vtable-slot] StaticShape::vfunc_66 */

void StaticShape__vfunc_66(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x360) = param_2;
  SimNetObject__setMaskBits(param_1,0x80000);
  return;
}
```

## target 0x4782a4 (513 B), twin 0x672054 SimTrigger::fnLookup (similarity 1.0)
Twin source (recon/common/code/simTrigger.cpp, symbol @SimTrigger@fnLookup$qqrpxct1ppc):
```cpp
void SimTrigger::fnLookup(const char *fn, const char *name, char **result)
{
   *result = NULL;
   char function[256];
   if (name)
   {
      strcpy(function,name);
      strcat(function,"::");
      strcat(function,fn);
      if (Console->isFunction(function))
         *result = strnew(function);
   }
   if (!*result && className)
   {
      strcpy(function,className);
      strcat(function,"::");
      strcat(function,fn);
      if (Console->isFunction(function))
         *result = strnew(function);
   }
   if (!*result)
   {
      if (Console->isFunction(fn))
         *result = strnew(fn);
   }
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004782a4 @ 0x4782A4
// [code target] call x1

/* [code target] call x1 */

void FUN_004782a4(int param_1,char *param_2,char *param_3,int *param_4)

{
  char cVar1;
  char *pcVar2;
  uint uVar3;
  uint uVar4;
  char *pcVar5;
  char *pcVar6;
  byte bVar7;
  undefined1 uStack00000000;
  char local_108 [256];
  char *local_8;
  
  bVar7 = 0;
  *param_4 = 0;
  local_8 = param_3;
  if (param_3 != (char *)0x0) {
    uVar3 = 0xffffffff;
    do {
      pcVar5 = param_3;
      if (uVar3 == 0) break;
      uVar3 = uVar3 - 1;
      pcVar5 = param_3 + 1;
      cVar1 = *param_3;
      param_3 = pcVar5;
    } while (cVar1 != '\0');
    uVar3 = ~uVar3;
    pcVar5 = pcVar5 + -uVar3;
    pcVar2 = local_108;
    for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
      *(undefined4 *)pcVar2 = *(undefined4 *)pcVar5;
      pcVar5 = pcVar5 + 4;
      pcVar2 = pcVar2 + 4;
    }
    for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
      *pcVar2 = *pcVar5;
      pcVar5 = pcVar5 + 1;
      pcVar2 = pcVar2 + 1;
    }
    FUN_006a67b8();
    FUN_006a67b8();
    cVar1 = CMDConsole__isFunction(DAT_006fb57c,local_108);
    if (cVar1 != '\0') {
      if (&uStack00000000 == (undefined1 *)0x108) {
        pcVar2 = (char *)0x0;
      }
      else {
        FUN_006a6894();
        pcVar2 = (char *)FUN_004484b8();
        uVar3 = 0xffffffff;
        pcVar5 = local_108;
        do {
          pcVar6 = pcVar5;
          if (uVar3 == 0) break;
          uVar3 = uVar3 - 1;
          pcVar6 = pcVar5 + (uint)bVar7 * -2 + 1;
          cVar1 = *pcVar5;
          pcVar5 = pcVar6;
        } while (cVar1 != '\0');
        uVar3 = ~uVar3;
        pcVar5 = pcVar6 + -uVar3;
        pcVar6 = pcVar2;
        for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
          *(undefined4 *)pcVar6 = *(undefined4 *)pcVar5;
          pcVar5 = pcVar5 + ((uint)bVar7 * -2 + 1) * 4;
          pcVar6 = pcVar6 + ((uint)bVar7 * -2 + 1) * 4;
        }
        for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
          *pcVar6 = *pcVar5;
          pcVar5 = pcVar5 + (uint)bVar7 * -2 + 1;
          pcVar6 = pcVar6 + (uint)bVar7 * -2 + 1;
        }
      }
      *param_4 = (int)pcVar2;
    }
  }
  if ((*param_4 == 0) && (*(int *)(param_1 + 0x338) != 0)) {
    uVar3 = 0xffffffff;
    pcVar5 = *(char **)(param_1 + 0x338);
    do {
      pcVar2 = pcVar5;
      if (uVar3 == 0) break;
      uVar3 = uVar3 - 1;
      pcVar2 = pcVar5 + (uint)bVar7 * -2 + 1;
      cVar1 = *pcVar5;
      pcVar5 = pcV
```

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

## target 0x45792c (513 B), twin 0x672054 SimTrigger::fnLookup (similarity 1.0)
Twin source (recon/common/code/simTrigger.cpp, symbol @SimTrigger@fnLookup$qqrpxct1ppc):
```cpp
void SimTrigger::fnLookup(const char *fn, const char *name, char **result)
{
   *result = NULL;
   char function[256];
   if (name)
   {
      strcpy(function,name);
      strcat(function,"::");
      strcat(function,fn);
      if (Console->isFunction(function))
         *result = strnew(function);
   }
   if (!*result && className)
   {
      strcpy(function,className);
      strcat(function,"::");
      strcat(function,fn);
      if (Console->isFunction(function))
         *result = strnew(function);
   }
   if (!*result)
   {
      if (Console->isFunction(fn))
         *result = strnew(fn);
   }
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0045792c @ 0x45792C
// [code target] call x1

/* [code target] call x1 */

void FUN_0045792c(int param_1,char *param_2,char *param_3,int *param_4)

{
  char cVar1;
  char *pcVar2;
  uint uVar3;
  uint uVar4;
  char *pcVar5;
  char *pcVar6;
  byte bVar7;
  undefined1 uStack00000000;
  char local_108 [256];
  char *local_8;
  
  bVar7 = 0;
  *param_4 = 0;
  local_8 = param_3;
  if (param_3 != (char *)0x0) {
    uVar3 = 0xffffffff;
    do {
      pcVar5 = param_3;
      if (uVar3 == 0) break;
      uVar3 = uVar3 - 1;
      pcVar5 = param_3 + 1;
      cVar1 = *param_3;
      param_3 = pcVar5;
    } while (cVar1 != '\0');
    uVar3 = ~uVar3;
    pcVar5 = pcVar5 + -uVar3;
    pcVar2 = local_108;
    for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
      *(undefined4 *)pcVar2 = *(undefined4 *)pcVar5;
      pcVar5 = pcVar5 + 4;
      pcVar2 = pcVar2 + 4;
    }
    for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
      *pcVar2 = *pcVar5;
      pcVar5 = pcVar5 + 1;
      pcVar2 = pcVar2 + 1;
    }
    FUN_006a67b8();
    FUN_006a67b8();
    cVar1 = CMDConsole__isFunction(DAT_006fb57c,local_108);
    if (cVar1 != '\0') {
      if (&uStack00000000 == (undefined1 *)0x108) {
        pcVar2 = (char *)0x0;
      }
      else {
        FUN_006a6894();
        pcVar2 = (char *)FUN_004484b8();
        uVar3 = 0xffffffff;
        pcVar5 = local_108;
        do {
          pcVar6 = pcVar5;
          if (uVar3 == 0) break;
          uVar3 = uVar3 - 1;
          pcVar6 = pcVar5 + (uint)bVar7 * -2 + 1;
          cVar1 = *pcVar5;
          pcVar5 = pcVar6;
        } while (cVar1 != '\0');
        uVar3 = ~uVar3;
        pcVar5 = pcVar6 + -uVar3;
        pcVar6 = pcVar2;
        for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
          *(undefined4 *)pcVar6 = *(undefined4 *)pcVar5;
          pcVar5 = pcVar5 + ((uint)bVar7 * -2 + 1) * 4;
          pcVar6 = pcVar6 + ((uint)bVar7 * -2 + 1) * 4;
        }
        for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
          *pcVar6 = *pcVar5;
          pcVar5 = pcVar5 + (uint)bVar7 * -2 + 1;
          pcVar6 = pcVar6 + (uint)bVar7 * -2 + 1;
        }
      }
      *param_4 = (int)pcVar2;
    }
  }
  if ((*param_4 == 0) && (*(int *)(param_1 + 0x488) != 0)) {
    uVar3 = 0xffffffff;
    pcVar5 = *(char **)(param_1 + 0x488);
    do {
      pcVar2 = pcVar5;
      if (uVar3 == 0) break;
      uVar3 = uVar3 - 1;
      pcVar2 = pcVar5 + (uint)bVar7 * -2 + 1;
      cVar1 = *pcVar5;
      pcVar5 = pcV
```

## target 0x457d18 (22 B), twin 0x674dc8 SimShape::processQuery (similarity 1.0)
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
// ==== StaticInterior__processQuery @ 0x457D18
// [carried:vtable-override] StaticInterior::processQuery

/* [carried:vtable-override] StaticInterior::processQuery */

void StaticInterior__processQuery(undefined4 param_1,int *param_2)

{
  if (*param_2 == 0x493) {
    FUN_00457d30();
    return;
  }
  SimInteriorShape__processQuery();
  return;
}
```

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

## target 0x50ac50 (65 B), twin 0x5c7a74 @SimGui@TSControl@write$qqrr8StreamIOii (similarity 1.0)
Twin source (recon/simgui/code/simGuiTSCtrl.cpp, symbol @SimGui@TSControl@write$qqrr8StreamIOii):
```cpp
Persistent::Base::Error TSControl::write( StreamIO &sio, int version, int user )
{
   sio.write(produce3DMouseEvents);
   
   return Parent::write(sio, version, user);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0050ac50 @ 0x50AC50
// [vtable] SimGui::HudForceExitButton slot 1

/* [vtable] SimGui::HudForceExitButton slot 1 */

void FUN_0050ac50(int param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 local_9;
  undefined4 local_8;
  
  local_9 = *(undefined1 *)(param_1 + 0x2e4);
  local_8 = param_3;
  (**(code **)(*param_2 + 0x18))(param_2,1,&local_9);
  FUN_0050aab4(param_1,param_2,local_8,param_4);
  return;
}
```

## target 0x50aab4 (65 B), twin 0x5c7a74 @SimGui@TSControl@write$qqrr8StreamIOii (similarity 1.0)
Twin source (recon/simgui/code/simGuiTSCtrl.cpp, symbol @SimGui@TSControl@write$qqrr8StreamIOii):
```cpp
Persistent::Base::Error TSControl::write( StreamIO &sio, int version, int user )
{
   sio.write(produce3DMouseEvents);
   
   return Parent::write(sio, version, user);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0050aab4 @ 0x50AAB4
// [vtable] SimGui::HudButton slot 1

/* [vtable] SimGui::HudButton slot 1 */

void FUN_0050aab4(int param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 local_9;
  undefined4 local_8;
  
  local_9 = *(undefined1 *)(param_1 + 0x2e0);
  local_8 = param_3;
  (**(code **)(*param_2 + 0x18))(param_2,1,&local_9);
  FUN_005c0f1c(param_1,param_2,local_8,param_4);
  return;
}
```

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

