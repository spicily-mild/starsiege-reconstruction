# Twin job job02 (job02:class:SimGui::GuiTextEdit+SimGui::GuiTextList): 22 functions, 1711 B

Goal: for each target below, write C++ in `work/twins/job02/code/job02.cpp` that compiles to the same code as retail.
Each target has a twin that is already reconstructed (BSim similarity given): copy the twin, then change class, names and
offsets to what the target decompilation shows. Declare only what you need (a minimal class with the members at the right
offsets is fine: pad with `char _pad[N];`). Use `__fastcall` free functions or class methods as the twin does.
Test ONE function: `.venv/bin/python -I scripts/try_func.py work/twins/job02/code/job02.cpp SYMBOL-SUBSTRING 0xADDR SIZE`
(SAME-SHAPE = done; DIFF = read the first hunk and fix; at most 4 tries per function, then move on).
Rules: never edit recon/, tools/ or docs/; no inline asm or __emit__; names you invent are guesses.
When done, append one line per target to work/twins/results.csv: `addr,job,verdict,tries,similarity,guessed_name`.

## target 0x5e6d4c (129 B), twin 0x6a36d4 BayWatch::onIDM_BW_COPY (similarity 1.0)
Twin source (recon/common/code/BayWatch.cpp, symbol @BayWatch@onIDM_BW_COPY$qqrp6HWND__ui):
```cpp
void BayWatch::onIDM_BW_COPY( HWND, UINT )
{
   
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_005e6d4c @ 0x5E6D4C
// [code target] call x1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* [code target] call x1 */

void FUN_005e6d4c(void)

{
  return;
}
```

## target 0x629fc8 (62 B), twin 0x633158 glAccum (similarity 1.0)
Twin source (recon/gfx/code/glLoader.cpp, symbol glAccum):
```cpp
void APIENTRY glAccum (GLenum op, GLfloat value)
{
   GLV.glAccum (op,value);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_00629fc8 @ 0x629FC8
// [code target] call x4

/* [code target] call x4 */

void FUN_00629fc8(void)

{
  (*DAT_00701bc8)();
  return;
}
```

## target 0x58a358 (57 B), twin 0x66fc64 RemoteCreateEvent::RemoteCreateEvent (similarity 1.0)
Twin source (recon/sim/code/netGhostManager.cpp, symbol @Net@RemoteCreateEvent@$bctr$qqrv):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0058a358 @ 0x58A358
// [code target] call x14

/* [code target] call x14 */

void FUN_0058a358(undefined4 *param_1)

{
  *param_1 = &PTR_Persistent__Base__vfunc_0_006b51bc;
  *param_1 = &PTR_Persistent__Base__vfunc_0_006b51e0;
  param_1[2] = 0;
  param_1[4] = 0;
  param_1[5] = 0xffffffff;
  param_1[6] = 0;
  *param_1 = &PTR_SimActionEvent__read_006ed2b4;
  param_1[1] = 0x40b;
  param_1[0xd] = 0;
  return;
}
```

## target 0x5649a4 (48 B), twin 0x66ad98 LOOPTransport::getStringFromAddress (similarity 1.0)
Twin source (recon/dnet/code/loopnet.cpp, symbol @DNet@LOOPTransport@getStringFromAddress$qqrxpvpc):
```cpp
void LOOPTransport::getStringFromAddress(const LPVOID addr, char *str)
{
	strcpy(str, (char *)addr);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_005649a4 @ 0x5649A4
// [code target] call x72

/* [code target] call x72 */

char * FUN_005649a4(char *param_1,char *param_2)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  char *pcVar4;
  char *pcVar5;
  
  uVar2 = 0xffffffff;
  do {
    pcVar4 = param_1;
    if (uVar2 == 0) break;
    uVar2 = uVar2 - 1;
    pcVar4 = param_1 + 1;
    cVar1 = *param_1;
    param_1 = pcVar4;
  } while (cVar1 != '\0');
  uVar2 = ~uVar2;
  pcVar4 = pcVar4 + -uVar2;
  pcVar5 = param_2;
  for (uVar3 = uVar2 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
    *(undefined4 *)pcVar5 = *(undefined4 *)pcVar4;
    pcVar4 = pcVar4 + 4;
    pcVar5 = pcVar5 + 4;
  }
  for (uVar2 = uVar2 & 3; uVar2 != 0; uVar2 = uVar2 - 1) {
    *pcVar5 = *pcVar4;
    pcVar4 = pcVar4 + 1;
    pcVar5 = pcVar5 + 1;
  }
  return param_2;
}
```

## target 0x62aa08 (45 B), twin 0x645070 GFXTextureCache::touch (similarity 1.0)
Twin source (recon/gfx/code/p_txcach.cpp, symbol @GFXTextureCache@touch$qqrp20GFXTextureCacheEntry):
```cpp
void GFXTextureCache::touch(GFXTextureCacheEntry *entry)
{
   entry->next->prev = entry->prev;
   entry->prev->next = entry->next;

   entry->next = freeListTail;
   entry->prev = freeListTail->prev;

   freeListTail->prev = entry;
   entry->prev->next  = entry;
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0062aa08 @ 0x62AA08
// [code target] call x2

/* [code target] call x2 */

void FUN_0062aa08(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_2 + 0x14);
  *(undefined4 *)(iVar1 + 0x18) = *(undefined4 *)(param_2 + 0x18);
  *(int *)(*(int *)(param_2 + 0x18) + 0x14) = iVar1;
  *(undefined4 *)(param_2 + 0x14) = *(undefined4 *)(param_1 + 0x14);
  *(undefined4 *)(param_2 + 0x18) = *(undefined4 *)(*(int *)(param_1 + 0x14) + 0x18);
  *(int *)(*(int *)(param_1 + 0x14) + 0x18) = param_2;
  *(int *)(*(int *)(param_2 + 0x18) + 0x14) = param_2;
  return;
}
```

## target 0x62bc50 (35 B), twin 0x5d8898 ? (similarity 1.0)
Twin source (recon/terrain/code/grdBlock.cpp, symbol ?):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0062bc50 @ 0x62BC50
// [code target] call x12

/* [code target] call x12 */

int FUN_0062bc50(uint param_1)

{
  int iVar1;
  byte bVar2;
  
  iVar1 = 0;
  bVar2 = 0xff;
  for (; param_1 != 0; param_1 = param_1 >> 1) {
    if ((param_1 & 1) != 0) {
      iVar1 = iVar1 + 1;
    }
    bVar2 = bVar2 + 1;
  }
  if (1 < iVar1) {
    bVar2 = bVar2 + 1;
  }
  return 1 << (bVar2 & 0x1f);
}
```

## target 0x553738 (35 B), twin 0x55d7fc DataChunker::~DataChunker (similarity 1.0)
Twin source (recon/core/code/stringTable.cpp, symbol @DataChunker@$bdtr$qqrv):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_00553738 @ 0x553738
// [code target] call x3

/* [code target] call x3 */

void FUN_00553738(int param_1,uint param_2)

{
  if (param_1 != 0) {
    FUN_005537f0(param_1);
    if ((param_2 & 1) != 0) {
      FUN_00448508();
    }
  }
  return;
}
```

## target 0x55c570 (29 B), twin 0x5a889c ? (similarity 1.0)
Twin source (recon/simobjects/code/simPath.cpp, symbol ?):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0055c570 @ 0x55C570
// [code target] call x1

/* [code target] call x1 */

void FUN_0055c570(undefined4 *param_1,int param_2)

{
  undefined4 uVar1;
  char cVar2;
  
  if ((int)param_1[1] < param_2) {
    uVar1 = *param_1;
    cVar2 = FUN_0055c590(param_1);
    if (cVar2 != '\0') {
      *param_1 = uVar1;
    }
  }
  return;
}
```

## target 0x4aedb4 (25 B), twin 0x6a36e0 BayWatch::onIDM_BW_DEBUG (similarity 1.0)
Twin source (recon/common/code/BayWatch.cpp, symbol @BayWatch@onIDM_BW_DEBUG$qqrp6HWND__ui):
```cpp
void BayWatch::onIDM_BW_DEBUG( HWND, UINT )
{
   DebugBreak();      
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004aedb4 @ 0x4AEDB4

void FUN_004aedb4(void)

{
  FUN_00671af8();
  return;
}
```

## target 0x5e404c (18 B), twin 0x5d88bc ? (similarity 1.0)
Twin source (recon/terrain/code/grdBlock.cpp, symbol ?):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_005e404c @ 0x5E404C
// [code target] call x2

/* [code target] call x2 */

int FUN_005e404c(uint param_1)

{
  int iVar1;
  
  iVar1 = 0;
  if (param_1 != 0) {
    for (; (param_1 & 1) == 0; param_1 = (int)param_1 >> 1) {
      iVar1 = iVar1 + 1;
    }
  }
  return iVar1;
}
```

## target 0x62976c (16 B), twin 0x5fcdb8 ? (similarity 1.0)
Twin source (recon/interior/code/itrrender.cpp, symbol ?):
```cpp
(not found: read the source file above)
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_0062976c @ 0x62976C
// [code target] call x1

/* [code target] call x1 */

int FUN_0062976c(int param_1)

{
  int iVar1;
  
  iVar1 = 0;
  for (; param_1 != 0; param_1 = param_1 >> 1) {
    iVar1 = iVar1 + 1;
  }
  return iVar1;
}
```

## target 0x5e4484 (16 B), twin 0x5d4150 CMDConsole::addDataManager (similarity 1.0)
Twin source (recon/console/code/console.cpp, symbol @CMDConsole@addDataManager$qqrp14CMDDataManager):
```cpp
void CMDConsole::addDataManager(CMDDataManager *dm)
{
   dataManager = dm;
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_005e4484 @ 0x5E4484
// [code target] call x1

/* [code target] call x1 */

void FUN_005e4484(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  *(undefined4 *)(param_1 + 0x22c) = param_4;
  return;
}
```

## target 0x6954c0 (326 B), twin 0x677a30 SimInteriorShape::getBaseFilename (similarity 1.0)
Twin source (recon/common/code/simInteriorShape.cpp, symbol @SimInteriorShape@getBaseFilename$qqrr6String):
```cpp
void SimInteriorShape::getBaseFilename( String & str )
{
   // check if not mission lit and return the filename
   if( !missionLitName() )
   {
      str = m_pFileName;
      return;
   }
   
   char * file = new char[ strlen( m_pFileName ) + 1 ];
   strcpy( file, m_pFileName );
   
   char * end = file + strlen( file );
   
   int count = 0;
   while( end != file )
   {
      if( *end == '.' )
         count++;
      if( count == 2 )
         break;
      end--;
   }
   AssertFatal( end != file, "Invalid shape filename." );
   
   // tack the extension back on and throw into the string
   sprintf( end, "%s", ITRShape::sm_pShapeFileExtension );
   str = file;
   delete [] file;
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== SimInterior__getBaseFilename @ 0x6954C0
// [carried:ordered-fit] SimInterior::getBaseFilename

/* [carried:ordered-fit] SimInterior::getBaseFilename */

char * SimInterior__getBaseFilename(int param_1,undefined4 *param_2)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  char *pcVar4;
  undefined4 uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  char *pcVar9;
  byte bVar10;
  
  bVar10 = 0;
  pcVar2 = (char *)SimInterior__missionLitName(param_1);
  if ((char)pcVar2 == '\0') {
    pcVar4 = *(char **)(param_1 + 0x94);
    if (pcVar4 != (char *)*param_2) {
      FUN_0044854c();
      if (pcVar4 == (char *)0x0) {
        pcVar2 = (char *)0x0;
        *param_2 = 0;
      }
      else {
        FUN_006a6894();
        pcVar2 = (char *)FUN_004484b8();
        *param_2 = pcVar2;
        uVar6 = 0xffffffff;
        do {
          pcVar9 = pcVar4;
          if (uVar6 == 0) break;
          uVar6 = uVar6 - 1;
          pcVar9 = pcVar4 + (uint)bVar10 * -2 + 1;
          cVar1 = *pcVar4;
          pcVar4 = pcVar9;
        } while (cVar1 != '\0');
        uVar6 = ~uVar6;
        pcVar4 = pcVar9 + -uVar6;
        pcVar9 = pcVar2;
        for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
          *(undefined4 *)pcVar9 = *(undefined4 *)pcVar4;
          pcVar4 = pcVar4 + ((uint)bVar10 * -2 + 1) * 4;
          pcVar9 = pcVar9 + ((uint)bVar10 * -2 + 1) * 4;
        }
        for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
          *pcVar9 = *pcVar4;
          pcVar4 = pcVar4 + (uint)bVar10 * -2 + 1;
          pcVar9 = pcVar9 + (uint)bVar10 * -2 + 1;
        }
      }
    }
  }
  else {
    FUN_006a6894();
    pcVar2 = (char *)FUN_004484b8();
    uVar6 = 0xffffffff;
    pcVar4 = *(char **)(param_1 + 0x94);
    do {
      pcVar9 = pcVar4;
      if (uVar6 == 0) break;
      uVar6 = uVar6 - 1;
      pcVar9 = pcVar4 + (uint)bVar10 * -2 + 1;
      cVar1 = *pcVar4;
      pcVar4 = pcVar9;
    } while (cVar1 != '\0');
    uVar6 = ~uVar6;
    pcVar4 = pcVar9 + -uVar6;
    pcVar9 = pcVar2;
    for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
      *(undefined4 *)pcVar9 = *(undefined4 *)pcVar4;
      pcVar4 = pcVar4 + (uint)bVar10 * -8 + 4;
      pcVar9 = pcVar9 + (uint)bVar10 * -8 + 4;
    }
    for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
      *pcVar9 = *pcVar4;
      pcVar4 = pcVar4 + (uint)bVar10 * -2 + 1;
      pcVar9 = pcVar9 + (uint)bVar10 * -2 + 1;
    }
    pcVar9 = pcVar2;
    iVar3 = FUN_006a6894(pcVar2);
    iVar8 = 0;
    for 
```

## target 0x695468 (87 B), twin 0x6779d8 SimInteriorShape::missionLitName (similarity 1.0)
Twin source (recon/common/code/simInteriorShape.cpp, symbol @SimInteriorShape@missionLitName$qqrv):
```cpp
bool SimInteriorShape::missionLitName()
{
   char * ptr = m_pFileName;
   char * end = ptr + strlen( m_pFileName );

   while( ( end != ptr ) && ( *end != '.' ) )
      end--;
   AssertFatal( end != ptr, "Invalid shape filename." );
   end--;   
   while( ( end != ptr ) && ( *end != '.' ) )
   {
      if( !isdigit( *end ) )
         return( false );
      end--;
   }
   
   // really a mission lit shape????
   return( ( *end == '.' ) ? true : false );
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== SimInterior__missionLitName @ 0x695468
// [carried:ordered-fit] SimInterior::missionLitName

/* [carried:ordered-fit] SimInterior::missionLitName */

int SimInterior__missionLitName(int param_1)

{
  char *pcVar1;
  int iVar2;
  char *pcVar3;
  char *pcVar4;
  
  pcVar1 = *(char **)(param_1 + 0x94);
  iVar2 = FUN_006a6894();
  for (pcVar3 = pcVar1 + iVar2; (pcVar4 = pcVar1, pcVar1 != pcVar3 && (*pcVar3 != '.'));
      pcVar3 = pcVar3 + -1) {
  }
  while ((pcVar3 = pcVar3 + -1, pcVar1 != pcVar3 && (*pcVar3 != '.'))) {
    pcVar4 = (char *)(int)*pcVar3;
    if ((*(byte *)(&DAT_0071c592 + (int)pcVar4) & 4) == 0) {
      return 0;
    }
  }
  iVar2 = CONCAT31((int3)((uint)pcVar4 >> 8),1);
  if (*pcVar3 != '.') {
    iVar2 = iVar2 + -1;
  }
  return iVar2;
}
```

## target 0x461e64 (265 B), twin 0x589340 SimTimerSet::processEvent (similarity 1.0)
Twin source (recon/sim/code/simTimerGrp.cpp, symbol @SimTimerSet@processEvent$qqrpx8SimEvent):
```cpp
bool SimTimerSet::processEvent(const SimEvent* event)
{
	switch (event->type)
	{
		case SimTimeEventType:
		{
			SimTimerEvent ev;
			ev.time = manager->getCurrentTime();
         ev.timerId = id;
			ev.timerInterval = timerInterval;
			// use index rather than iterator in case object added to timer set during update
			for (int i=0;i<objectList.size();i++)
				// We want immediate delivery...
				objectList[i]->processEvent(&ev);
			SimTimeEvent::post(this,(float)manager->getCurrentTime() + timerInterval);
			return true;
		}
	}
	return Parent::processEvent(event);
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== SSTimerSet__FixedSet__processEvent @ 0x461E64
// [carried:vtable-override] SSTimerSet::FixedSet::processEvent

/* [carried:vtable-override] SSTimerSet::FixedSet::processEvent */

undefined4 SSTimerSet__FixedSet__processEvent(int *param_1,int param_2)

{
  float fVar1;
  float fVar2;
  int *piVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  int iVar6;
  undefined **local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  int local_18;
  int local_14;
  
  if (*(int *)(param_2 + 4) == 0x400) {
    local_30 = 0;
    local_28 = 0;
    local_24 = 0xffffffff;
    local_20 = 0;
    local_38 = &PTR_Persistent__Base__vfunc_0_006c4d58;
    local_34 = 0x40a;
    local_2c = *(undefined4 *)(param_1[0x11] + 0x80);
    local_18 = param_1[0xf];
    local_14 = param_1[0x18];
    for (iVar6 = 0; iVar6 < param_1[0x13]; iVar6 = iVar6 + 1) {
      piVar3 = *(int **)(iVar6 * 4 + param_1[0x16]);
      (**(code **)(*piVar3 + 0x20))(piVar3,&local_38);
    }
    fVar1 = *(float *)(param_1[0x11] + 0x80);
    fVar2 = (float)param_1[0x18];
    puVar4 = (undefined4 *)FUN_00448474();
    if (puVar4 != (undefined4 *)0x0) {
      *puVar4 = &PTR_Persistent__Base__vfunc_0_006b51bc;
      *puVar4 = &PTR_Persistent__Base__vfunc_0_006b51e0;
      puVar4[2] = 0;
      puVar4[4] = 0;
      puVar4[5] = 0xffffffff;
      puVar4[6] = 0;
      *puVar4 = &PTR_Persistent__Base__vfunc_0_006c4d8c;
      puVar4[1] = 0x400;
    }
    puVar4[3] = fVar1 + fVar2;
    (**(code **)(*param_1 + 0x50))(param_1,puVar4,0);
    uVar5 = 1;
  }
  else {
    uVar5 = Parent__processEvent(param_1);
  }
  return uVar5;
}
```

## target 0x461ddc (133 B), twin 0x5892b8 SimTimerSet::onAdd (similarity 1.0)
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
// ==== SSTimerSet__FixedSet__onAdd @ 0x461DDC
// [carried:vtable-override] SSTimerSet::FixedSet::onAdd

/* [carried:vtable-override] SSTimerSet::FixedSet::onAdd */

void SSTimerSet__FixedSet__onAdd(int *param_1)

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

## target 0x4e2cac (214 B), twin 0x5cb294 @SimGui@TextList@createEntry$qqrlpxc (similarity 1.0)
Twin source (recon/simgui/code/simGuiTextList.cpp, symbol @SimGui@TextList@createEntry$qqrlpxc):
```cpp
TextList::Entry TextList::createEntry(Int32 stdTag, const char *text)
{
   Entry entry;
   
   entry.stdTag = stdTag;
   if (stdTag)
   {
      const char* temp = SimTagDictionary::getString(manager, stdTag);
      entry.text = new char[strlen(temp) + 1];
      strcpy(entry.text, temp);
      return entry;
   }
   
   if (text)   
   {
      entry.text = new char[strlen(text) + 1];      
      strcpy(entry.text, text);
   }
   else
      entry.text = NULL;

   entry.data = NULL;
   return entry;      
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004e2cac @ 0x4E2CAC
// [code target] call x4

/* [code target] call x4 */

int * FUN_004e2cac(int param_1,int param_2,char *param_3,int *param_4)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  uint uVar4;
  uint uVar5;
  char *pcVar6;
  byte bVar7;
  char *local_c;
  int local_8;
  
  bVar7 = 0;
  if (param_2 == 0) {
    if (param_3 == (char *)0x0) {
      local_c = (char *)0x0;
    }
    else {
      FUN_006a6894();
      local_c = (char *)FUN_004484b8();
      uVar4 = 0xffffffff;
      do {
        pcVar2 = param_3;
        if (uVar4 == 0) break;
        uVar4 = uVar4 - 1;
        pcVar2 = param_3 + (uint)bVar7 * -2 + 1;
        cVar1 = *param_3;
        param_3 = pcVar2;
      } while (cVar1 != '\0');
      uVar4 = ~uVar4;
      pcVar2 = pcVar2 + -uVar4;
      pcVar3 = local_c;
      for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
        *(undefined4 *)pcVar3 = *(undefined4 *)pcVar2;
        pcVar2 = pcVar2 + ((uint)bVar7 * -2 + 1) * 4;
        pcVar3 = pcVar3 + ((uint)bVar7 * -2 + 1) * 4;
      }
      for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
        *pcVar3 = *pcVar2;
        pcVar2 = pcVar2 + (uint)bVar7 * -2 + 1;
        pcVar3 = pcVar3 + (uint)bVar7 * -2 + 1;
      }
    }
    *param_4 = 0;
    param_4[1] = (int)local_c;
    param_4[2] = 0;
  }
  else {
    pcVar2 = (char *)SimTagDictionary__getString(*(undefined4 *)(param_1 + 0x44));
    FUN_006a6894();
    pcVar3 = (char *)FUN_004484b8();
    uVar4 = 0xffffffff;
    do {
      pcVar6 = pcVar2;
      if (uVar4 == 0) break;
      uVar4 = uVar4 - 1;
      pcVar6 = pcVar2 + (uint)bVar7 * -2 + 1;
      cVar1 = *pcVar2;
      pcVar2 = pcVar6;
    } while (cVar1 != '\0');
    uVar4 = ~uVar4;
    pcVar2 = pcVar6 + -uVar4;
    pcVar6 = pcVar3;
    for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
      *(undefined4 *)pcVar6 = *(undefined4 *)pcVar2;
      pcVar2 = pcVar2 + ((uint)bVar7 * -2 + 1) * 4;
      pcVar6 = pcVar6 + ((uint)bVar7 * -2 + 1) * 4;
    }
    for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
      *pcVar6 = *pcVar2;
      pcVar2 = pcVar2 + (uint)bVar7 * -2 + 1;
      pcVar6 = pcVar6 + (uint)bVar7 * -2 + 1;
    }
    *param_4 = param_2;
    param_4[1] = (int)pcVar3;
    param_4[2] = local_8;
  }
  return param_4;
}
```

## target 0x4e3280 (61 B), twin 0x5cb6bc @SimGui@TextList@findEntry$qqrpxc (similarity 1.0)
Twin source (recon/simgui/code/simGuiTextList.cpp, symbol @SimGui@TextList@findEntry$qqrpxc):
```cpp
Int32 TextList::findEntry(const char *text)
{
   for (int i = 0; i < getNumEntries(); i++)
   {
      if (stricmp(textList[i].text, text) == 0)
         return i;
   }
   return -1;
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004e3280 @ 0x4E3280
// [code target] call x24

/* [code target] call x24 */

int FUN_004e3280(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  while( true ) {
    iVar1 = FUN_004e3504(param_1);
    if (iVar1 <= iVar2) {
      return -1;
    }
    iVar1 = FUN_00671af8();
    if (iVar1 == 0) break;
    iVar2 = iVar2 + 1;
  }
  return iVar2;
}
```

## target 0x4e3984 (34 B), twin 0x5cc040 @SimGui@TextList@becomeFirstResponder$qqrv (similarity 1.0)
Twin source (recon/simgui/code/simGuiTextList.cpp, symbol @SimGui@TextList@becomeFirstResponder$qqrv):
```cpp
bool TextList::becomeFirstResponder()
{
   return (active && getNumEntries());
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004e3984 @ 0x4E3984
// [vtable] SimGui::GuiIRCListBox slot 61

/* [vtable] SimGui::GuiIRCListBox slot 61 */

undefined4 FUN_004e3984(int param_1)

{
  int iVar1;
  
  if ((*(char *)(param_1 + 0x1b4) == '\0') || (iVar1 = FUN_004e3504(param_1), iVar1 == 0)) {
    return 0;
  }
  return 1;
}
```

## target 0x4e2f90 (30 B), twin 0x5bdd64 @SimGui@ArrayCtrl@onKeyRepeat$qqrrx12SimGui@Event (similarity 1.0)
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
// ==== SimGui__GuiTextList__vfunc_69 @ 0x4E2F90
// [carried:vtable-slot] SimGui::GuiTextList::vfunc_69

/* [carried:vtable-slot] SimGui::GuiTextList::vfunc_69 */

void SimGui__GuiTextList__vfunc_69(int *param_1)

{
  if (*(int **)(param_1[0x20] + 0x268) == param_1 + 0x1b) {
    (**(code **)(*param_1 + 0xec))();
  }
  return;
}
```

## target 0x4e2c90 (27 B), twin 0x6a36e0 BayWatch::onIDM_BW_DEBUG (similarity 1.0)
Twin source (recon/common/code/BayWatch.cpp, symbol @BayWatch@onIDM_BW_DEBUG$qqrp6HWND__ui):
```cpp
void BayWatch::onIDM_BW_DEBUG( HWND, UINT )
{
   DebugBreak();      
}
```
Target decompilation (Ghidra, retail 1.000):
```c
// ==== FUN_004e2c90 @ 0x4E2C90

void FUN_004e2c90(void)

{
  FUN_00671af8();
  return;
}
```

## target 0x4e3488 (19 B), twin 0x5b4854 Canvas::paint (similarity 1.0)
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
// ==== FUN_004e3488 @ 0x4E3488
// [vtable] SimGui::GuiIRCListBox slot 14

/* [vtable] SimGui::GuiIRCListBox slot 14 */

void FUN_004e3488(undefined4 param_1)

{
  FUN_004e3260(param_1);
  Control__onRemove(param_1);
  return;
}
```

