// Reconstruction (retail 1.000 0x551a44-0x551f98). FILE NAME IS A GUESS (0.3): "datRegistry" after the registry of the objects that the
// dat*.cs scripts define (DatRegistry is the name SaveGame.h gives the global at 0x74c064; FearDynamicDataPlugin_p.h calls three of
// its members). There is no Tribes counterpart (sources.py DatRegistry: nothing in tribes, forks, debug build).
// Bounds, from retail evidence:
//  - starts at 0x551a44: the DatRegistry constructor; the code before it (0x55173c-0x551a44) is FearDynamicDataPlugin.cpp's template
//    communals (Vector<Persistent::AbstractTaggedClass::Field> and CMDDataManager descriptors), whose end block is a file end.
//  - ends at 0x551f98: the file's static constructor/destructor pair (0x551e8c, 0x551e98, running the ctor/dtor of the global at
//    0x74c064) is followed by the Vector<DatEntry> instance (element ctor thunk 0x551ea8, dtor thunk 0x551eb4, Vector ctor 0x551ee4,
//    resize 0x551f00); the next function 0x551f98 compares two Encyclopedia pointers (field +0x24) and 0x551fc8/0x552000 are
//    that class's constructor/destructor: another 1999 file (the Encyclopedia loader 0x55204c ... and, further, MissionBrief
//    and other registries) that this class run reaches but does not belong to.
//  - data: "cannot override block of different types with same name" (0x6e835b) and the empty string "" at 0x6e8393, ending on the dword
//    0x6e8394 where the next file's default-argument texts (.dtb .dtf .sae) start.
// Layout of DatRegistry: datRegistry_p.h. Member names are guesses (0.4).
#include "scanXEntry_p.h"              // ScanXEntry 0x52c4c8 (type 0; scanXEntry.cpp includes both)
#include "datRegistry_p.h"
#include <string.h>

DatRegistry datRegistry;     // retail 0x74c064

DatRegistry::DatRegistry()
{
   cached = 0;
   cachedId = 0;
}

DatRegistry::~DatRegistry()
{
   deleteAll();
}

void DatRegistry::deleteList(int i)
{
   for(int j = 0; j < lists[i].size(); j++)
   {
      delete (DynDataObject *) lists[i][j].object;
      lists[i][j].object = 0;
   }
   lists[i].setSize(0);
   cached = 0;
   cachedId = 0;
}

void DatRegistry::forgetList(int i)
{
   for(int j = 0; j < lists[i].size(); j++)
      lists[i][j].object = 0;
   lists[i].setSize(0);
   cached = 0;
   cachedId = 0;
}

void DatRegistry::deleteAll()
{
   for(int i = 0; i < 9; i++)
      deleteList(i);
}

// The objects of types 2, 3, 6 and 8 are constructed inline (no constructor call in retail); members are anonymous (0.2).
struct Type2Obj
{
   char flag0; int type4; int int8; int intc; int int10; int int14; int int18; char flag1c;
   Type2Obj() { flag0 = 0; type4 = -1; int8 = 0; intc = 0; int10 = 0; int14 = 0; int18 = 0; flag1c = 1; }
};
struct Type3Obj
{
   char flag0; int type4; int int8; int intc; int int10; int int14; int int18; int int1c; int int20; int int24; int int28; int int2c; int int30;
   int int34; int int38; char flag3c; int int40; int int44; int int48; char flag4c; char flag4d; int int50;
   Type3Obj()
   {
      flag0 = 0; type4 = -1; int8 = 0; intc = 0; int10 = 0; int14 = 0; int18 = 0; int1c = 0; int20 = 0; int24 = 0; int28 = 0;
      int30 = 0; int2c = 0; int34 = 0; int38 = 0; flag3c = 0; int40 = 0; int44 = 0; int48 = 0; flag4c = 1; flag4d = 0; int50 = 0;
   }
};
struct Type6Obj
{
   char flag0; int type4; int int8; int intc; int int10;
   Type6Obj() { flag0 = 0; type4 = -1; int8 = 0; intc = 0; int10 = 0; }
};
struct Type8Obj
{
   char flag0; int type4; int int8; int pad[2];
   Type8Obj() { flag0 = 0; type4 = -1; int8 = 0; }
};

DynDataObject *datRegistry_newObject(DatRegistry *reg, int type)
{
   switch(type)
   {
      case 0: return (DynDataObject *) new ScanXEntry;   // 0x52c4c8 (was the stand-in Type0Obj, 2026-12-04)
      case 1: return (DynDataObject *) new Type1Obj;
      case 2: return (DynDataObject *) new Type2Obj;
      case 3: return (DynDataObject *) new Type3Obj;
      case 4: return (DynDataObject *) new Pilot;
      case 5: return (DynDataObject *) new Campaign;
      case 6: return (DynDataObject *) new Type6Obj;
      case 7: return (DynDataObject *) new Type7Obj;
      case 8: return (DynDataObject *) new Type8Obj;
   }
   return 0;
}

void datRegistry_createBlock(DatRegistry *reg, const char *name, int type, void *cls)
{
   DynDataObject *obj = datRegistry_find(reg, name);
   if(obj)
   {
      if(type != obj->type || obj->pluginClass != cls)
         Console->printf("cannot override block of different types with same name");
   }
   else
   {
      StringTableEntry id = stringTable.insert(name);
      DynDataObject *dat = datRegistry_newObject(reg, type);
      dat->type = type;
      dat->pluginClass = cls;
      Vector<DatEntry> *list = &reg->lists[type];
      list->increment();
      (*list)[list->size() - 1].id = (int) id;
      (*list)[list->size() - 1].object = dat;
   }
}

DynDataObject *datRegistry_find(DatRegistry *reg, const char *name)
{
   if(!strcmp(name, ""))
      return 0;
   int id = (int) stringTable.insert(name);
   DynDataObject *obj = reg->cached;
   if(obj && id == reg->cachedId)
      return obj;
   int i = 0;
   Vector<DatEntry> *list = reg->lists;
   for(; i < 9; i++, list++)
   {
      Vector<DatEntry> &l = *list;
      int j = 0;
      for(; j < l.size(); j++)
         if(id == l[j].id)
         {
            reg->cached = (DynDataObject *) l[j].object;
            reg->cachedId = id;
            return reg->cached;
         }
   }
   return 0;
}
