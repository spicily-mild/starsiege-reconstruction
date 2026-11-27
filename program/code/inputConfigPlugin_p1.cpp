// Reconstruction (Starsiege-only; run "inputconfigp" 2026-11-27). The file name is the run's assigned name: the code here is the
// Database / DatabasePlugin file of the 1999 source (its name is unknown, GUESS "database.cpp", confidence 0.3).
// Retail 1.000 _TEXT 0x40f14c-0x40f644, _DATA 0x6b5840-0x6b5944, no BSS.
// File bounds (evidence from the retail exe):
//  - start 0x40f14c: the static constructor/destructor pair 0x40f12c/0x40f13c (BSS 0x71e034) just before it ends the previous file
//    (the vehicle-system file(s) 0x40d548-0x40f14c, whose _DATA 0x6b580c-0x6b5840 is one event vtable, tpid 0x40e4dc); 0x40f14c is the
//    first function that only this file calls (DatabasePlugin::consoleCallback); its _DATA opens at 0x6b5840 with the header
//    default-argument literals ".dtb" ".dtf" ".sae" (BORLAND_QUIRKS O3), then "" (retrieve) and the plugin strings.
//  - end 0x40f644: the type descriptor of Database 0x40f5ec-0x40f644 (size 0x44c, base SimObject tpid 0x40246c, dtor 0x40f188) closes the
//    code; 0x40f644 starts another file (small inline getters, then 0x40f6fc a constructor and 0x40f734.. C3ac, vehicle_p.h). _DATA ends
//    with the Database vtable 0x6b58e4-0x6b5944 (23 slots); 0x6b5944 opens the next file's ".dtb" ".dtf" ".sae" and the HercPlugin strings.
// Layout of Database (retail evidence): type descriptor 0x40f5ec: 0x44c B, one base SimObject; the constructor 0x40f158 sets id +0x3c =
// 0x280 and clears 256 dwords from +0x4c (0x4c + 0x400 = 0x44c); the lookup 0x40f1e8 walks table[id & 0xff] of 16-byte entries
// {id +0, key +4, value +8, next +0xc} (operator new(0x10) in 0x40f238). sources.py Database: recon/include/esMain_p.h has a minimal
// `class Database : public SimObject { pad to 0x44c; Database(); }` (the constructor esMain.cpp calls); no Tribes, fork or debug-build
// class of that name. DatabasePlugin as recon/include/netStats_p.h and esMain.cpp declare it. The classes are declared here (the
// private header inputConfigPlugin_p.h could not be written during the run: recon/include was locked by check_state).
// Names: Database, DatabasePlugin, init, consoleCallback, onDeleteNotify, ~Database are retail RTTI/vtable names; find, store, release,
// retrieve, getDatabase, Entry and its fields, DatabaseObjectId are GUESSES (0.4-0.6, from the commands dataStore/dataRetrieve/dataRelease).
// Retail form found: ~Database frees only the chain of table[0] (the other 255 buckets leak), see the comment there.
#include <string.h>
#include <stdlib.h>
#include "grdBlock.h"        // GUESS: these three only reproduce retail's _DATA head (".dtb" ".dtf" ".sae", BORLAND_QUIRKS O3) at
#include "grdFile.h"         // 0x6b5840; which 1999 headers brought them is unknown (as in inputConfig.cpp)
#include "simAction.h"
#include <base.h>
#include "simBase.h"
#include "console.h"
#include "simConsolePlugin.h"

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

class DatabasePlugin : public SimConsolePlugin
{
public:
   void init();
   const char *consoleCallback(CMDConsole*,int id,int argc,const char *argv[]);
};

enum { DataStore, DataRetrieve, DataRelease };     // GUESS names of the command ids 0, 1, 2

static Database *getDatabase(SimManager *manager)  // 0x40f14c (GUESS name)
{
   return (Database *)manager->findObject(DatabaseObjectId);
}

Database::Database()                               // 0x40f158
{
   id = DatabaseObjectId;
   for (int i = 0; i < 256; i++)
      table[i] = 0;
}

Database::~Database()                              // 0x40f188
{
   // retail 1.000: only the chain of the first bucket is freed (no loop over the 256 buckets)
   Entry *e = table[0];
   table[0] = 0;
   while (e)
   {
      delete [] e->key;
      delete [] e->value;
      Entry *n = e;
      e = e->next;
      delete n;
   }
}

Database::Entry *Database::find(SimObjectId id, const char *key)     // 0x40f1e8
{
   Entry *e;
   for (e = table[id & 0xff]; e; e = e->next)
      if (id == e->id && !strcmp(e->key, key))
         break;
   return e;
}

void Database::store(SimObjectId id, const char *key, const char *value)     // 0x40f238
{
   Entry *e = find(id, key);
   if (e)
   {
      if (!strcmp(value, e->value))
         return;
      delete [] e->value;
      e->value = strnew(value);
   }
   else
   {
      if (id)
      {
         SimObject *obj = manager->findObject(id);
         if (!obj)
            return;
         deleteNotify(obj);
      }
      int index = id & 0xff;
      e = new Entry;
      e->id = id;
      e->key = strnew(key);
      e->value = strnew(value);
      e->next = table[index];
      table[index] = e;
   }
}

void Database::release(SimObjectId id, const char *key)     // 0x40f3a4
{
   int index = id & 0xff;
   Entry *e = table[index];
   Entry *prev = 0;
   for (; e; prev = e, e = e->next)
      if (e->id == id && !strcmp(e->key, key))
      {
         if (e->id)
            clearNotify(manager->findObject(id));
         delete [] e->key;
         delete [] e->value;
         if (prev)
            prev->next = e->next;
         else
            table[index] = e->next;
         delete e;
         return;
      }
}

void Database::onDeleteNotify(SimObject *object)     // 0x40f450
{
   SimObjectId id = object->getId();
   Entry *prev = 0;
   int index = id & 0xff;
   Entry *e = table[index];
   while (e)
   {
      if (id == e->id)
      {
         delete [] e->key;
         delete [] e->value;
         if (prev)
            prev->next = e->next;
         else
            table[index] = e->next;
         Entry *n = e;
         e = e->next;
         delete n;
      }
      else
      {
         prev = e;
         e = e->next;
      }
   }
}

const char *Database::retrieve(SimObjectId id, const char *key)     // 0x40f4b4
{
   Entry *e = find(id, key);
   return e ? e->value : "";
}

void DatabasePlugin::init()     // 0x40f4c8
{
   console->printf("DatabasePlugin");
   console->addCommand(DataStore,    "dataStore",    this);
   console->addCommand(DataRetrieve, "dataRetrieve", this);
   console->addCommand(DataRelease,  "dataRelease",  this);
}

const char *DatabasePlugin::consoleCallback(CMDConsole *con, int id, int argc, const char *argv[])     // 0x40f51c
{
   switch (id)
   {
      case DataStore:
         if (argc != 4)
            con->printf("dataStore: objectId key value");
         else
            getDatabase(manager)->store(atoi(argv[1]), argv[2], argv[3]);
         break;
      case DataRetrieve:
         if (argc != 3)
            con->printf("dataStore: objectId key");
         else
            return getDatabase(manager)->retrieve(atoi(argv[1]), argv[2]);
         break;
      case DataRelease:
         if (argc != 3)
            con->printf("dataStore: objectId key");
         else
            getDatabase(manager)->release(atoi(argv[1]), argv[2]);
         break;
   }
   return "True";
}
