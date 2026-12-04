// Reconstruction (private header of datRegistry.cpp and its parts; nothing else includes it). Retail 1.000 0x551a44-0x551f98.
// WORKAROUND: SaveGame.h declares DatRegistry too (since H-007, 2026-12-01: lists[9] and deleteAll, the same size 0x98; members
// +0/+4 still named a, b there). Retail shows NINE lists (0x551b5c loops 0..8; 0x551a44 builds an array of 9 Vector<DatEntry>, element
// size 0x10, at +8) and the members below. This header therefore holds the complete struct and does not include SaveGame.h.
// Resolution: SaveGame.h's DatRegistry takes this definition; then this header includes SaveGame.h and drops the struct.
// Pilot and Campaign are used here only through their constructors (0x553718, 0x554bc4, in the swapped SaveGame parts); the
// minimal declarations below carry the real mangled names (SaveGame.h declares them at top level) and the sizes retail allocates.
// All member names are guesses (0.4): datRegistry_find/_createBlock/_newObject are the names FearDynamicDataPlugin_p.h uses.
#ifndef _DATREGISTRY_P_H_
#define _DATREGISTRY_P_H_

#include <console.h>
#include <stringTable.h>
#include <tVector.h>
#include <grdFile.h>
#include <simAction.h>

struct DatEntry
{
   int id;                               // StringTableEntry of the object name
   void *object;
};

// The objects the registry creates (list index = dbm type 0-8). Every one starts with the 0xc-byte header
// {byte 0, int -1, int 0} (SaveGame.h SaveObject). Names guesses (0.3); sizes from the allocation in 0x551b74.
#include "dynDataObject_p.h"            // struct DynDataObject (moved there 2026-11-27 so missionBriefInfo_p.h can use it alone)
class Pilot { public: Pilot(); char body[0x13c]; };                 // 0x553718 (type 4)
class Campaign { public: Campaign(); char body[0xfe90]; };          // 0x554bc4 (type 5)
// type 0 (0x52c4c8, 0x2c B) is ScanXEntry (scanXEntry_p.h, scanXEntry.cpp swapped): was struct Type0Obj (stand-in), 2026-12-04
struct Type7Obj { Type7Obj(); char body[0x34]; };                   // 0x54a3bc (type 7), another file
// Type 1 = the encyclopedia entries: encyclopediaEntry_p.h (split out 2026-11-28, W-043).
#include "encyclopediaEntry_p.h"
typedef EncyclopediaEntry Type1Obj;

struct DatRegistry
{
   DynDataObject *cached;                // +0 the last object found by name (0x551e00)
   int cachedId;                         // +4 its name (StringTableEntry)
   Vector<DatEntry> lists[9];            // +8
   DatRegistry();                        // 0x551a44
   ~DatRegistry();                       // 0x551a70
   void deleteList(int i);               // 0x551aac
   void forgetList(int i);               // 0x551b0c
   void deleteAll();                     // 0x551b5c
};
extern DatRegistry datRegistry;           // retail 0x74c064

DynDataObject *datRegistry_find(DatRegistry *reg, const char *name);                  // 0x551e00
void datRegistry_createBlock(DatRegistry *reg, const char *name, int type, void *cls); // 0x551d5c
DynDataObject *datRegistry_newObject(DatRegistry *reg, int type);                      // 0x551b74

#endif
