// Reconstruction (retail 1.000), Starsiege-only: private header of recon/program/code/database.cpp (the Database / DatabasePlugin file; file name
// a GUESS, 0.3). Layout (retail evidence, inputconfigp run 2026-11-27): type descriptor 0x40f5ec: Database 0x44c B, one base SimObject (0x4c);
// the constructor 0x40f158 sets id 0x280 and clears 256 dwords from +0x4c; the lookup 0x40f1e8 walks table[id & 0xff] of 16-byte entries.
// sources.py Database: recon/include/esMain_p.h had a minimal stand-in (now this header); Tribes' Database classes are SimContainerDatabase
// nested classes (simdebris.h, simExplosion.h), not this one; no fork or debug-build class. Names: Database, ~Database, onDeleteNotify are retail
// RTTI/vtable names; find, store, release, retrieve, Entry and its fields, DatabaseObjectId are GUESSES (0.4-0.6).
#ifndef _DATABASE_P_H_
#define _DATABASE_P_H_

#include "simBase.h"

enum { DatabaseObjectId = 0x280 };     // GUESS name: the object id the constructor sets and the plugin looks up (640)

class Database : public SimObject
{
   struct Entry                        // 0x10 B (GUESS names)
   {
      SimObjectId id;                  // +0  the object the value belongs to (0: none)
      char *key;                       // +4
      char *value;                     // +8
      Entry *next;                     // +0xc
   };
   Entry *table[256];                  // +0x4c  hashed by id & 0xff
public:
   Database();
   ~Database();
   Entry *find(SimObjectId id, const char *key);
   void store(SimObjectId id, const char *key, const char *value);
   void release(SimObjectId id, const char *key);
   void onDeleteNotify(SimObject *object);
   const char *retrieve(SimObjectId id, const char *key);
};

// size check (negative-array trick; bcc32 5.0x has no static_assert): RTTI Database 0x44c B
typedef char Database_sizeCheck[sizeof(Database) == 0x44c ? 1 : -1];

#endif
