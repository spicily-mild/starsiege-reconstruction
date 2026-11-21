# Small-function job small01: retail 0x4d6444-0x4d6f60, 14 functions, 2588 B (no twin: work from the decompilation)

Goal: for each target below, write C++ in `work/twins/small01/code/small01.cpp` that compiles to the same code as retail 1.000.
Start from the Ghidra decompilation; declare a minimal class (members at the offsets the code reads, padding as `char _pad[N];`).
Functions of one class are methods of that class (Borland `__fastcall`: this in eax). Strings the code prints are given below.
Test ONE function: `.venv/bin/python -I scripts/try_func.py work/twins/small01/code/small01.cpp SYMBOL-SUBSTRING 0xADDR SIZE`
(SAME-SHAPE = done; DIFF = read the first hunk and fix; at most 4 tries per function, then move on).
Known compiler forms (docs/BORLAND_QUIRKS.md): operand order of a compare is kept; nested `if` and `&&` differ; a named copy differs
from a temporary; `bool r = f();` differs from `bool r = true; if (!f()) r = false;`.
Rules: never edit recon/, tools/, tables/ or docs/; no inline asm or __emit__; names you invent are guesses.
When done, append one line per target to work/twins/results.csv: `addr,job,verdict,tries,similarity,guessed_name`

Class SimGui::GuiProfilePack: 512 B, bases SimGui::ArrayCtrl@0, vtables 0x6d5e10(69).
Base ArrayCtrl: Tribes header tribes/darkstar/SimGui/inc/simGuiArrayCtrl.h (read it for the base members and virtuals).

## target 0x4d6444 (100 B) 
Strings and callees: `| calls: Control, unlock`
```c
// ==== FUN_004d6444 @ 0x4D6444
// [vtable] SimGui::GuiProfilePack slot 7

/* [vtable] SimGui::GuiProfilePack slot 7 */

void FUN_004d6444(undefined4 *param_1,uint param_2)

{
  int iVar1;
  
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &PTR_SimGui__GuiProfilePack__read_006d5e10;
    param_1[0x1b] = &PTR_FUN_006d5f2c;
    FUN_004d6e7c(param_1 + 0x7a,2);
    iVar1 = param_1[0x79];
    if (iVar1 != 0) {
      ResourceManager__unlock(*(undefined4 *)(iVar1 + 0x40),iVar1,0);
      param_1[0x79] = 0;
    }
    Control__Control(param_1,0);
    if ((param_2 & 1) != 0) {
      FUN_00448508();
    }
  }
  return;
}
```

## target 0x4d64a8 (168 B) 
Strings and callees: `| calls: loadByTag, onAdd, unlock`
```c
// ==== FUN_004d64a8 @ 0x4D64A8
// [vtable] SimGui::GuiProfilePack slot 13

/* [vtable] SimGui::GuiProfilePack slot 13 */

undefined4 FUN_004d64a8(int param_1)

{
  int *piVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  
  cVar2 = Control__onAdd(param_1);
  if (cVar2 == '\0') {
    uVar3 = 0;
  }
  else {
    iVar4 = SimResource__loadByTag(*(undefined4 *)(param_1 + 0x44),0x29827,1);
    iVar5 = *(int *)(param_1 + 0x1e4);
    if (iVar5 != 0) {
      ResourceManager__unlock(*(undefined4 *)(iVar5 + 0x40),iVar5,0);
    }
    *(int *)(param_1 + 0x1e4) = iVar4;
    iVar5 = 0;
    do {
      piVar1 = *(int **)(*(int *)(param_1 + 0x1e4) + 0x14);
      if (piVar1[2] == 0) {
        iVar4 = *(int *)(*piVar1 + iVar5 * 4);
      }
      else {
        iVar4 = FUN_00648254(piVar1,iVar5);
        if (iVar4 == -1) {
          iVar4 = 0;
        }
        else {
          iVar4 = *(int *)(*piVar1 + iVar4 * 4);
        }
      }
      *(uint *)(iVar4 + 0x30) = *(uint *)(iVar4 + 0x30) | 1;
      iVar5 = iVar5 + 1;
    } while (iVar5 < 3);
    FUN_004d65b8(param_1,*(undefined4 *)(param_1 + 0x1fc));
    uVar3 = 1;
  }
  return uVar3;
}
```

## target 0x4d6564 (84 B) 
Strings and callees: `| calls: unlock`
```c
// ==== FUN_004d6564 @ 0x4D6564
// [code target] call x2

/* [code target] call x2 */

void FUN_004d6564(int param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  for (iVar3 = 0; iVar3 < *(int *)(param_1 + 0x1e8); iVar3 = iVar3 + 1) {
    iVar2 = *(int *)(*(int *)(param_1 + 500) + iVar3 * 4);
    if (iVar2 != 0) {
      piVar1 = (int *)(iVar2 + 4);
      if (*piVar1 != 0) {
        ResourceManager__unlock(*(undefined4 *)(*piVar1 + 0x40),*piVar1,0);
        *piVar1 = 0;
      }
      FUN_00448508();
    }
  }
  *(undefined4 *)(param_1 + 0x1e8) = 0;
  return;
}
```

## target 0x4d65b8 (532 B) 
Strings and callees: `faces\\*.bmp ; faces\\ ; logos\\*.bmp ; logos\\ ; %s%s | calls: insert, loadByName, unlock`
```c
// ==== FUN_004d65b8 @ 0x4D65B8
// [code target] call x2

/* [code target] call x2 */

void FUN_004d65b8(int param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  bool bVar2;
  HANDLE hFindFile;
  undefined4 *puVar3;
  int iVar4;
  undefined4 uVar5;
  BOOL BVar6;
  int iVar7;
  char *lpFileName;
  char *pcVar8;
  undefined1 local_250 [256];
  _WIN32_FIND_DATAA local_150;
  
  lpFileName = (LPCSTR)0x0;
  pcVar8 = (char *)0x0;
  *(undefined4 *)(param_1 + 0x1fc) = param_2;
  *(undefined1 *)(param_1 + 0x1f8) = 1;
  iVar7 = *(int *)(param_1 + 0x1fc) + -1;
  if (*(int *)(param_1 + 0x1fc) == 0) {
    lpFileName = s_faces___bmp_006d5dd9;
    *(undefined4 *)(param_1 + 0x1cc) = 0x6c;
    *(undefined4 *)(param_1 + 0x1d0) = 0x6c;
    *(undefined4 *)(param_1 + 0x1c4) = 2;
    pcVar8 = s_faces__006d5de5;
  }
  else if (iVar7 == 0) {
    lpFileName = s_logos___bmp_006d5dec;
    *(undefined4 *)(param_1 + 0x1cc) = 0x36;
    *(undefined4 *)(param_1 + 0x1d0) = 0x36;
    *(undefined4 *)(param_1 + 0x1c4) = 4;
    pcVar8 = s_logos__006d5df8;
  }
  FUN_004d6564(param_1,iVar7,param_3,pcVar8);
  hFindFile = FindFirstFileA(lpFileName,&local_150);
  if (hFindFile != (HANDLE)0xffffffff) {
    do {
      FUN_006aad50();
      puVar3 = (undefined4 *)FUN_00448474();
      if (puVar3 != (undefined4 *)0x0) {
        puVar3[1] = 0;
      }
      iVar4 = SimResource__loadByName(*(undefined4 *)(param_1 + 0x44),local_250,1);
      iVar7 = puVar3[1];
      if (iVar7 != 0) {
        ResourceManager__unlock(*(undefined4 *)(iVar7 + 0x40),iVar7,0);
      }
      puVar3[1] = iVar4;
      if ((puVar3[1] == 0) || (*(int *)(puVar3[1] + 0x14) == 0)) {
        bVar2 = false;
      }
      else {
        bVar2 = true;
      }
      if ((bVar2) && (*(int *)(*(int *)(puVar3[1] + 0x14) + 0x1c) == 8)) {
        uVar5 = StringTable__insert(&DAT_0074f4c4,local_250,0);
        *puVar3 = uVar5;
        piVar1 = (int *)(param_1 + 0x1e8);
        *piVar1 = *piVar1 + 1;
        if (*(int *)(param_1 + 0x1ec) < *piVar1) {
          FUN_004d6ec8(piVar1,*piVar1);
        }
        *(undefined4 **)(*(int *)(param_1 + 500) + -4 + *piVar1 * 4) = puVar3;
      }
      BVar6 = FindNextFileA(hFindFile,&local_150);
    } while (BVar6 != 0);
    FindClose(hFindFile);
  }
  FUN_006b150c();
  *(int *)(param_1 + 0x1c8) = *(int *)(param_1 + 0x1e8) / *(int *)(param_1 + 0x1c4);
  iVar7 = *(int *)(param_1 + 0x1e8) % *(int *)(param_1 + 0x1c4);
  if (iVar7 != 0) {
    *(int *)(param_1 + 0x1c8) = *(int *)(param_1 + 0x1c8) +
```

## target 0x4d67cc (148 B) 
Strings and callees: `| calls:`
```c
// ==== FUN_004d67cc @ 0x4D67CC
// [code target] call x1

/* [code target] call x1 */

void FUN_004d67cc(int param_1,char param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  
  if (param_2 != *(char *)(param_1 + 0x1f8)) {
    *(char *)(param_1 + 0x1f8) = param_2;
    iVar4 = (int)*(uint *)(param_1 + 0x1e8) >> 1;
    if (iVar4 < 0) {
      iVar4 = iVar4 + (uint)((*(uint *)(param_1 + 0x1e8) & 1) != 0);
    }
    iVar3 = 0;
    if (0 < iVar4) {
      do {
        iVar1 = *(int *)(param_1 + 500);
        uVar2 = *(undefined4 *)(iVar1 + iVar3 * 4);
        *(undefined4 *)(iVar1 + iVar3 * 4) =
             *(undefined4 *)(*(int *)(param_1 + 500) + -4 + (*(int *)(param_1 + 0x1e8) - iVar3) * 4)
        ;
        *(undefined4 *)(iVar1 + -4 + (*(int *)(param_1 + 0x1e8) - iVar3) * 4) = uVar2;
        iVar3 = iVar3 + 1;
      } while (iVar3 < iVar4);
    }
    if (*(int *)(param_1 + 0x1e8) == 0) {
      FUN_005bd190();
    }
    else {
      FUN_005bd190();
    }
  }
  return;
}
```

## target 0x4d6860 (40 B) SimGui::GuiProfilePack::onMouseMove
Strings and callees: `| calls:`
```c
// ==== SimGui__GuiProfilePack__onMouseMove @ 0x4D6860
// [carried:vtable-override] SimGui::GuiProfilePack::onMouseMove

/* [carried:vtable-override] SimGui::GuiProfilePack::onMouseMove */

void SimGui__GuiProfilePack__onMouseMove(int param_1)

{
  undefined4 uVar1;
  
  FUN_005bda6c(param_1);
  if (*(char *)(param_1 + 0x1ad) == '\0') {
    uVar1 = 0;
  }
  else {
    uVar1 = *(undefined4 *)(param_1 + 0x1b0);
  }
  *(undefined4 *)(param_1 + 0x184) = uVar1;
  return;
}
```

## target 0x4d6888 (96 B) 
Strings and callees: `| calls: insert`
```c
// ==== FUN_004d6888 @ 0x4D6888
// [code target] call x1

/* [code target] call x1 */

void FUN_004d6888(int *param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = StringTable__insert(&DAT_0074f4c4,param_2,0);
  iVar2 = 0;
  while( true ) {
    if (param_1[0x7a] <= iVar2) {
      return;
    }
    if (iVar1 == **(int **)(param_1[0x7d] + iVar2 * 4)) break;
    iVar2 = iVar2 + 1;
  }
  iVar1 = param_1[0x71];
  (**(code **)(*param_1 + 0xf8))(param_1,iVar2 % iVar1,*param_1,iVar2 % iVar1,iVar2 / iVar1);
  return;
}
```

## target 0x4d68e8 (64 B) 
Strings and callees: `| calls:`
```c
// ==== FUN_004d68e8 @ 0x4D68E8
// [code target] call x1

/* [code target] call x1 */

undefined4 FUN_004d68e8(int param_1)

{
  int iVar1;
  
  if ((*(int *)(param_1 + 0x1d4) < 0) || (*(int *)(param_1 + 0x1d8) < 0)) {
    return 0;
  }
  iVar1 = *(int *)(param_1 + 0x1d8) * *(int *)(param_1 + 0x1c4) + *(int *)(param_1 + 0x1d4);
  if (iVar1 < *(int *)(param_1 + 0x1e8)) {
    return **(undefined4 **)(*(int *)(param_1 + 500) + iVar1 * 4);
  }
  return 0;
}
```

## target 0x4d6928 (80 B) SimGui::GuiProfilePack::cellSelected
Strings and callees: `| calls: setUpdate`
```c
// ==== SimGui__GuiProfilePack__cellSelected @ 0x4D6928
// [carried:vtable-override] SimGui::GuiProfilePack::cellSelected

/* [carried:vtable-override] SimGui::GuiProfilePack::cellSelected */

bool SimGui__GuiProfilePack__cellSelected
               (int *param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5)

{
  int iVar1;
  int iVar2;
  
  iVar2 = param_5 * param_1[0x71] + param_4;
  iVar1 = param_1[0x7a];
  if (iVar2 < iVar1) {
    FUN_005bd100(param_1,iVar2,param_3,param_4,param_5);
    (**(code **)(*param_1 + 0xd0))();
    Control__setUpdate(param_1);
  }
  return iVar2 < iVar1;
}
```

## target 0x4d6980 (732 B) SimGui::GuiProfilePack::onRenderCell
Strings and callees: `| calls: unlock`
```c
// ==== SimGui__GuiProfilePack__onRenderCell @ 0x4D6980
// [carried:vtable-override] SimGui::GuiProfilePack::onRenderCell

/* [carried:vtable-override] SimGui::GuiProfilePack::onRenderCell */

void SimGui__GuiProfilePack__onRenderCell
               (int param_1,int param_2,char param_3,undefined4 param_4,int param_5,int param_6,
               int param_7,int param_8)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int local_a4;
  int local_a0;
  int local_9c;
  int local_98;
  int local_94;
  int local_90;
  int local_8c;
  int local_88;
  int local_84;
  int local_80;
  int local_7c;
  int local_78;
  int local_74;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  undefined4 local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  undefined4 local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  char local_9;
  int local_8;
  
  param_5 = param_6 * *(int *)(param_1 + 0x1c4) + param_5;
  if (param_5 < *(int *)(param_1 + 0x1e8)) {
    local_10 = *(int *)(*(int *)(*(int *)(param_1 + 500) + param_5 * 4) + 4);
    if (local_10 != 0) {
      *(int *)(local_10 + 0x44) = *(int *)(local_10 + 0x44) + 1;
    }
    local_18 = param_7 + 2;
    local_14 = param_8 + 1;
    local_20 = *(int *)(param_1 + 0x1cc) + -3;
    local_1c = *(int *)(param_1 + 0x1d0) + -3;
    if (local_10 == 0) {
      uVar2 = 0;
    }
    else {
      uVar2 = *(undefined4 *)(local_10 + 0x14);
    }
    local_9 = param_3;
    local_8 = param_2;
    (**(code **)(*(int *)(param_2 + 4) + 0x1c))(param_2,uVar2,&local_18,0,&local_20);
    iVar3 = 2;
    piVar1 = *(int **)(*(int *)(param_1 + 0x1e4) + 0x14);
    if (local_9 == '\0') {
      iVar3 = 1;
    }
    if (piVar1[2] == 0) {
      iVar3 = *(int *)(*piVar1 + iVar3 * 4);
    }
    else {
      local_24 = FUN_00648254(piVar1,iVar3);
      if (local_24 == -1) {
        iVar3 = 0;
      }
      else {
        iVar3 = *(int *)(*piVar1 + local_24 * 4);
      }
    }
    local_28 = 0xec;
    if (local_9 == '\0') {
      local_28 = 0xee;
    }
    local_a4 = param_7 + 1;
    local_9c = param_7 + *(int *)(param_1 + 0x1cc) + -3;
    local_98 = param_8 + *(int *)(param_1 + 0x1d0) + -2;
    local_a0 = param_8;
    local_2c = local_98;
    (**(code **)(*(int *)(local_8 + 4) + 0xc))(local_8,&local_a4,local_28);
    local_34 = p
```

## target 0x4d6c5c (64 B) SimGui::GuiProfilePack::inspectWrite
Strings and callees: `| calls: inspectWrite`
```c
// ==== SimGui__GuiProfilePack__inspectWrite @ 0x4D6C5C
// [carried:vtable-override] SimGui::GuiProfilePack::inspectWrite

/* [carried:vtable-override] SimGui::GuiProfilePack::inspectWrite */

void SimGui__GuiProfilePack__inspectWrite(int param_1,undefined4 param_2)

{
  undefined4 local_10;
  undefined4 local_c;
  
  ActiveCtrl__inspectWrite(param_1,param_2);
  local_c = *(undefined4 *)(param_1 + 0x1fc);
  local_10 = 0;
  FUN_00591e98(param_2,3,0x10c8fd,&local_10,8);
  return;
}
```

## target 0x4d6c9c (76 B) SimGui::GuiProfilePack::inspectRead
Strings and callees: `| calls:`
```c
// ==== SimGui__GuiProfilePack__inspectRead @ 0x4D6C9C
// [carried:vtable-override] SimGui::GuiProfilePack::inspectRead

/* [carried:vtable-override] SimGui::GuiProfilePack::inspectRead */

void SimGui__GuiProfilePack__inspectRead(int param_1,undefined4 param_2)

{
  undefined1 local_14 [4];
  undefined4 local_10;
  
  FUN_005bcf1c(param_1,param_2);
  FUN_00592090(param_2,3,0x10c8fd,local_14,8);
  *(undefined4 *)(param_1 + 0x1fc) = local_10;
  FUN_004d65b8(param_1,*(undefined4 *)(param_1 + 0x1fc));
  return;
}
```

## target 0x4d6ce8 (188 B) SimGui::GuiProfilePack::read
Strings and callees: `| calls:`
```c
// ==== SimGui__GuiProfilePack__read @ 0x4D6CE8
// [carried:vtable-override] SimGui::GuiProfilePack::read

/* [carried:vtable-override] SimGui::GuiProfilePack::read */

void SimGui__GuiProfilePack__read(int param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 local_10;
  undefined1 local_c [4];
  undefined4 local_8;
  
  local_8 = param_3;
  (**(code **)(*param_2 + 0x1c))(param_2,4,local_c);
  (**(code **)(*param_2 + 0x1c))(param_2,4,local_c);
  (**(code **)(*param_2 + 0x1c))(param_2,4,local_c);
  (**(code **)(*param_2 + 0x1c))(param_2,4,local_c);
  (**(code **)(*param_2 + 0x1c))(param_2,4,local_c);
  (**(code **)(*param_2 + 0x1c))(param_2,4,local_c);
  (**(code **)(*param_2 + 0x1c))(param_2,4,local_c);
  (**(code **)(*param_2 + 0x1c))(param_2,4,local_c);
  (**(code **)(*param_2 + 0x1c))(param_2,4,&local_10);
  *(undefined4 *)(param_1 + 0x1fc) = local_10;
  FUN_005bd024(param_1,param_2,local_8,param_4);
  return;
}
```

## target 0x4d6da4 (216 B) SimGui::GuiProfilePack::write
Strings and callees: `| calls:`
```c
// ==== SimGui__GuiProfilePack__write @ 0x4D6DA4
// [carried:vtable-override] SimGui::GuiProfilePack::write

/* [carried:vtable-override] SimGui::GuiProfilePack::write */

void SimGui__GuiProfilePack__write(int param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  int local_8;
  
  local_10 = 0;
  local_c = param_3;
  local_8 = param_1;
  (**(code **)(*param_2 + 0x18))(param_2,4,&local_10);
  local_14 = 0;
  (**(code **)(*param_2 + 0x18))(param_2,4,&local_14);
  local_18 = 0;
  (**(code **)(*param_2 + 0x18))(param_2,4,&local_18);
  local_1c = 0;
  (**(code **)(*param_2 + 0x18))(param_2,4,&local_1c);
  local_20 = 0;
  (**(code **)(*param_2 + 0x18))(param_2,4,&local_20);
  local_24 = 0;
  (**(code **)(*param_2 + 0x18))(param_2,4,&local_24);
  local_28 = 0;
  (**(code **)(*param_2 + 0x18))(param_2,4,&local_28);
  local_2c = 0;
  (**(code **)(*param_2 + 0x18))(param_2,4,&local_2c);
  local_30 = *(undefined4 *)(local_8 + 0x1fc);
  (**(code **)(*param_2 + 0x18))(param_2,4,&local_30);
  FUN_005bcfc8(local_8,param_2,local_c,param_4);
  return;
}
```

