// Reconstruction (private header of datRegistry.cpp and its parts; nothing else includes it). Retail 1.000 0x551a44-0x551f98.
// WORKAROUND (record in tables/workarounds.csv): SaveGame.h (shared; not edited in this run) declares DatRegistry with lists[6] and
// only deleteList/forgetList. Retail shows NINE lists (0x551b5c loops 0..8; 0x551a44 builds an array of 9 Vector<DatEntry>, element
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
struct DynDataObject
{
   bool owned;                           // +0
   int type;                             // +4 (-1 until created)
   void *pluginClass;                    // +8
};
class Pilot { public: Pilot(); char body[0x13c]; };                 // 0x553718 (type 4)
class Campaign { public: Campaign(); char body[0xfe90]; };          // 0x554bc4 (type 5)
struct Type0Obj { Type0Obj(); char body[0x2c]; };                   // 0x52c4c8 (type 0), another file
struct Type7Obj { Type7Obj(); char body[0x34]; };                   // 0x54a3bc (type 7), another file
// Type 1 = the encyclopedia entries (datRegistry lists[1]; the encyclopedia loader/writer, 0x55204c/0x55234c, work on it). The 1999
// file of the entries is datRegistry_p2.cpp (0x551f98-0x5528b8); class and member names are guesses (0.4): EncyclopediaEntry is the
// registered block name (FearDynamicDataPlugin registerClassBegin) and the strings "Encyclopedia date: %d", "Timeline Txt:",
// "Event Rich Txt:" of the echo function name +0x24, +0xc and +0x20.
struct EncyclopediaEntry
{
   char loaded;                          // +0x00 set (1) by the loader; the destructor frees the buffers only then
   int type;                             // +0x04 -1
   int int8;                             // +0x08
   char *timelineText;                   // +0x0c
   int int10;                            // +0x10 (written back by the writer: wrapped height, guess)
   int lineCount;                        // +0x14
   int *lineLengths;                     // +0x18 (the writer 0x55234c stores wrapText's lineLen vector here and writes it first)
   int *lineStarts;                      // +0x1c (wrapText's startLineOffset vector)
   char *eventRichText;                  // +0x20
   int date;                             // +0x24 (sort key, 0x551f98)
   EncyclopediaEntry();                  // 0x551fc8
   ~EncyclopediaEntry();                 // 0x552000
};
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
extern Vector<EncyclopediaEntry *> encyclopedia;   // retail 0x74c0fc (datRegistry_p2.cpp)
extern DatRegistry datRegistry;           // retail 0x74c064

DynDataObject *datRegistry_find(DatRegistry *reg, const char *name);                  // 0x551e00
void datRegistry_createBlock(DatRegistry *reg, const char *name, int type, void *cls); // 0x551d5c
DynDataObject *datRegistry_newObject(DatRegistry *reg, int type);                      // 0x551b74

#endif
