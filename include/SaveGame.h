// Reconstruction (private header of SaveGame_p1.cpp, SaveGame_p2.cpp and SaveGame_p2b.cpp; nothing else includes it). Not a 1999 header: where the 1999 source
// declared SaveGame, its Pilot, Inventory and Campaign is unknown. Names are guesses (class and member names confidence 0.3-0.5;
// the Pilot data members follow the field list in the 1999 script DatPilot_hu.cs, "Pilot pilotData<n> { ... }", confidence 0.4).
#ifndef _SAVEGAME_H_
#define _SAVEGAME_H_
#include "streamio.h"
#include "stringTable.h"
#include "simTagDictionary.h"
#include "tVector.h"
#include "simBase.h"
#include "resManager.h"
#include "dataBlockManager.h"

// The 0xc-byte header that Pilot, Inventory and Campaign start with (their constructors 0x553718, 0x5548cc, 0x554bc4 all begin by
// storing 0, -1, 0 at +0, +4, +8, before any member is constructed) is DataBlockManager::DataBlockBase (retail RTTI 0x5300b0, 12 B;
// the base of SaveGame::Inventory in RTTI 0x52e308): dataBlockManager.h. Pilot and Campaign have no typeinfo in retail; that they
// derive from it too rests on the same 0, -1, 0 header (guess, 0.6). Was: struct SaveObject (stand-in name, until 2026-11-27, W-047).

// SaveGame::Pilot, 0x13c B (guess: the next member of SaveGame starts at 0x13c; reset 0x55375c clears up to +0x138 as a field,
// Pilot::operator= 0x554774 copies +0x138 last). Layout from the offsets read/written by reset 0x55375c, write 0x553c70, read 0x554240:
//   +0x00..0x0b  never touched by any function of this run (unknown)
//   +0x0c id (int, first in the file stream)          +0x10 bool, reset to 1 (guess: active)
//   +0x14 and +0x18 two ints (DatPilot fields combatDrops, kills; 0x5537f8 returns 2*[+0x14] + [+0x18], a rank score)
//   +0x1c,+0x20,+0x24,+0x28,+0x2c strings (+0x20 is inserted case-sensitively: the name; DatPilot order name, headMedia, race ...)
//   +0x30,+0x31 two bool bytes     +0x34 string (the "has sounds" test) with +0x38 int and 45 strings at +0x3c (the sound effects
//   CR1..: the 1999 DatPilot list has about 45 entries)     +0xf0..+0x114 ten floats = DatPilot skill, accuracy, aggressiveness,
//   activateDist, deactivateBuff, targetFreq, trackFreq, fireFreq, LOSFreq, orderFreq (confirmed by 0x553808: skill/accuracy rise by
//   0.02 per score point up to 1.0, trackFreq/fireFreq/LOSFreq fall by 0.05 to 0.2/0.4/0.2, orderFreq by 0.2 to 2.0)
//   +0x118..+0x134 eight strings    +0x138 int, the score at the last skill update (0x5539ac)
class Pilot : public DataBlockManager::DataBlockBase
{
public:
   int id;                               // +0x0c
   bool flag10;                          // +0x10, reset to true
   int combatDrops;                      // +0x14
   int kills;                            // +0x18
   StringTableEntry personality;        // +0x1c (was str1c; script name from retail registerData, script_fields.py)
   StringTableEntry name;                // +0x20
   StringTableEntry headMedia;           // +0x24
   StringTableEntry race;                // +0x28
   StringTableEntry bioRichText;        // +0x2c (was str2c; script name from retail registerData, script_fields.py)
   bool generic;                        // +0x30 (was flag30; script name from retail registerData, script_fields.py)
   bool isGenericReservoir;             // +0x31 (was flag31; script name from retail registerData, script_fields.py)
   StringTableEntry soundVolName;        // +0x34
   int int38;                            // +0x38
   StringTableEntry sounds[45];          // +0x3c
   float skill;                          // +0xf0
   float accuracy;                       // +0xf4
   float aggressiveness;                 // +0xf8
   float activateDist;                   // +0xfc
   float deactivateBuff;                 // +0x100
   float targetFreq;                     // +0x104
   float trackFreq;                      // +0x108
   float fireFreq;                       // +0x10c
   float LOSFreq;                        // +0x110
   float orderFreq;                      // +0x114
   StringTableEntry birthDate;          // +0x118 (was str118; script name from retail registerData, script_fields.py)
   StringTableEntry age;                // +0x11c (was str11c; script name from retail registerData, script_fields.py)
   StringTableEntry planetOfBirth;      // +0x120 (was str120; script name from retail registerData, script_fields.py)
   StringTableEntry assessment;         // +0x124 (was str124; script name from retail registerData, script_fields.py)
   StringTableEntry occupation;         // +0x128 (was str128; script name from retail registerData, script_fields.py)
   StringTableEntry affiliation;        // +0x12c (was str12c; script name from retail registerData, script_fields.py)
   StringTableEntry primaryRedactorConcern;// +0x130 (was str130; script name from retail registerData, script_fields.py)
   StringTableEntry callsign;           // +0x134 (was str134; script name from retail registerData, script_fields.py)
   int lastScore;                        // +0x138

   ~Pilot();
   void clear();
   Pilot();
   void reset();
   int  getScore() const;
   void raiseSkills(int points);
   void updateSkills();
   StringTableEntry printRank();
   StringTableEntry printAccuracyLevel();
   StringTableEntry printSkillLevel();
   bool write(StreamIO *os);
   bool read(StreamIO *is);
   void copyFrom(const Pilot &p);
};

class Campaign;

// SaveGame (the retail strings name "SaveGame::File"), 0x16f4 B. Layout from the constructor 0x555574 and the clear function
// 0x555908. Everything but the first part is a guess: +4 holds a Pilot, +0x140 and +0x150 two Vector<Pilot *> (the two
// sides, by flag31 of the pilot), +0x160 four pointers and +0x170 four pairs of ints (the first pointer points at +4),
// +0x190 the Campaign, +0x194 a bool (campaign owned by the file), +0x198 a vector of an unknown element type,
// +0x1a8 a Vector<const char *> (filled by exportVariables), +0x1b8 an Inventory, +0x16e8/+0x16ec two strings.
struct VarPair
{
   StringTableEntry name;
   StringTableEntry value;
};

class SaveGame
{
public:
   // SaveGame::Inventory, 0x1530 B (Campaign::getInventory 0x554a98 steps 0x1530 B from Campaign+0x34 and compares the
   // name at Inventory+0xc). Arrays from write 0x5549d8: 0x400, 0x1000, 0x100 and 0x20 bytes at +0x10, +0x410, +0x1410, +0x1510.
   // No virtuals. +0x00..0x0b: the base DataBlockManager::DataBlockBase (constructor 0x5548cc sets a byte, -1, 0).
   // Nested in SaveGame and derived from DataBlockBase as retail RTTI 0x52e308 shows (typeinfo name "SaveGame::Inventory" at
   // 0x52e338, 5424 B, base DataBlockManager::DataBlockBase@0); was a file-scope class Inventory : SaveObject until 2026-11-27 (W-047).
   class Inventory : public DataBlockManager::DataBlockBase
   {
   public:
      StringTableEntry name;                // +0x0c
      int  a[256];                          // +0x010
      int  b[1024];                         // +0x410
      int  c[64];                           // +0x1410
      char d[32];                           // +0x1510

      Inventory();
      ~Inventory();
      void clear();
      Inventory &operator=(const Inventory &o);
      bool write(StreamIO *os);
      bool read(StreamIO *is);
      void setA(int i, int v);              // i == -1: all entries
      void addA(int i, int v);              // unless the entry is -1; never below 0
      void setB(int i, int v);
      void addB(int i, int v);
      void setC(int i, int v);
      void addC(int i, int v);
      void setD(int i, char v);
   };

   bool initialized;                     // +0x000, the message "SaveGame::File not yet initialized" tests +0x16f0, see below
   Pilot pilot;                          // +0x004
   Vector<Pilot *> pilotsA;              // +0x140
   Vector<Pilot *> pilotsB;              // +0x150
   Pilot *current[4];                    // +0x160
   struct Blob { char *data; int size; } blobs[4];   // +0x170 (a size and a heap copy of a file's bytes); +4 stays an int size (2026-11-28: copied with new char[size], filled by Vehicle::saveToMemory(&data, &size) 0x479468, read by loadVehicleFromMemory(size, data) 0x467da0 through GuiVehIcon::loadVehicle; the squad screen cast was the wrong signature)
   Campaign *campaign;                   // +0x190
   bool ownsCampaign;                    // +0x194
   char pad195[3];
   Vector<VarPair> variables;            // +0x198 (script variable name/value pairs, see exportVariables 0x557030)
   Vector<const char *> inventoryNames;  // +0x1a8
   Inventory inventory;                  // +0x1b8
   StringTableEntry str16e8;             // +0x16e8
   StringTableEntry str16ec;             // +0x16ec
   bool flag16f0;                        // +0x16f0 (initialized: a game is loaded)
   bool flag16f1;                        // +0x16f1

   SaveGame();
   SaveGame &operator=(const SaveGame &o);               // 0x556d34
   bool saveToFile(const char *fileName);                // 0x555cb8
   bool loadFromFile(const char *fileName);              // 0x555e24
   void loadVehicleFiles(SimManager *manager, int slot); // 0x555ef8
   bool write(StreamIO *os);                             // 0x5561a8
   bool read(StreamIO *is);                              // 0x556570
   bool installCampaign();                               // 0x556a18
   void selectPilot(int slot, int id);                   // 0x556ad8
   void selectPilotByName(int slot, const char *name);   // 0x556b24
   void loadSlotFile(SimManager *manager, int slot, const char *name);   // 0x556b4c
   int  findPilotId(const char *pilotName);              // 0x556c94
   Pilot *findPilot(int id);                             // 0x556cdc
   int  findPilotIndex(Pilot *p);                        // 0x556d10
   void clearBlob(int i);                                // 0x556fd4
   void saveVehicle(int i, void *vehicle);               // 0x557000
   void exportVariables();                               // 0x557030
   void importVariables();                               // 0x557100
   void addInventoryName(Inventory *inv);                // 0x557148
   void compactSlots();                                  // 0x557178
   void promotePilots();                                 // 0x557230
   bool loadCampaign(const char *campaignName, const char *playerName, const char *face, const char *squadName,
                     const char *squadLogo, bool training);
   void clear();
   void dump();
   void setError(int tagId, const char *what);
};

typedef char SaveGameInventory_size_check[sizeof(SaveGame::Inventory) == 0x1530 ? 1 : -1];   // RTTI 0x52e308: 5424 B

// SaveGame::Campaign, 0xfe90 B (SaveGame::Campaign::Campaign 0x554bc4, clear 0x554c18, write 0x554e44, read 0x55519c).
// Layout from the offsets those functions use; names are guesses (0.3). Strings are written in the order
// +0xc +0x10 +0x18 +0x1c +0x20, byte +0x30, +0x24 +0x28 +0x2c, byte +0x14, the count 10, the ten inventories, ints
// +0xfe78 +0xfe74 +0xfe7c, strings +0xfe88 +0xfe8c. The ten inventories are named by the tag ids in the data table at retail 0x6e864c
// (IDSTR numbers 0x1fe39-0x1fe42, resolved through SimTagDictionary::getString); two more Inventory objects follow them.
extern int campaignInventoryTags[10];      // retail 0x6e864c (initialised data of the 1999 file, guessed name)

class Campaign : public DataBlockManager::DataBlockBase
{
public:
   StringTableEntry str0c;               // +0x0c
   StringTableEntry name;               // +0x10 (was str10; script name from retail registerData, script_fields.py)
   bool usePlanetInv;                   // +0x14 (was flag14; script name from retail registerData, script_fields.py)
   StringTableEntry scanX;              // +0x18 (was str18; script name from retail registerData, script_fields.py)
   StringTableEntry encyclopedia;       // +0x1c (was str1c; script name from retail registerData, script_fields.py)
   StringTableEntry curMission;         // +0x20 (was str20; script name from retail registerData, script_fields.py)
   StringTableEntry cinematicRec;       // +0x24 (was str24; script name from retail registerData, script_fields.py)
   StringTableEntry cinematicSmk;       // +0x28 (was str28; script name from retail registerData, script_fields.py)
   StringTableEntry campaignEndSmk;     // +0x2c (was str2c; script name from retail registerData, script_fields.py)
   bool flag30;                          // +0x30
   SaveGame::Inventory inventory[10];              // +0x34, named by campaignInventoryTags
   SaveGame::Inventory extraInventory1;            // +0xd414
   SaveGame::Inventory extraInventory2;            // +0xe944
   int  intfe74;                         // +0xfe74
   int  curDate;                        // +0xfe78 (was intfe78; script name from retail registerData, script_fields.py)
   int  techLevel;                      // +0xfe7c, 1 after clear (was intfe7c; script name from retail registerData, script_fields.py)
   bool flagfe80;                        // +0xfe80
   int  intfe84;                         // +0xfe84
   StringTableEntry playerTeam;         // +0xfe88 (was strfe88; script name from retail registerData, script_fields.py)
   StringTableEntry playerRace;         // +0xfe8c (was strfe8c; script name from retail registerData, script_fields.py)

   Campaign();
   void clear();
   Campaign &operator=(const Campaign &o);
   SaveGame::Inventory *getInventory(const char *name);
   void setInventoryA(const char *name, int i, int v);   // guessed names: 0x554d9c
   void setInventoryB(const char *name, int i, int v);   // 0x554df0
   bool write(StreamIO *os);
   bool read(StreamIO *is);
};
typedef char Campaign_size_check[sizeof(Campaign) == 0xfe90 ? 1 : -1];   // 0xfe90 B (ctor 0x554bc4, playerRace (was strfe8c) the last field)

// Global at retail 0x74c198 (read by 0x5539d8): a string compared case-blind with the tag text of IDSTR_RACE_CYBRID, so it
// holds the player's race name. Guessed name and type (confidence 0.4).
// Functions of other files used by SaveGame::loadVehicleFiles (retail 0x4ef150, 0x4f0a6c, 0x4ef76c, 0x4eec60, 0x4eebc4); guessed names.
#ifndef RESHOLDER_DECLARED                 // one stand-in, declared in several private headers (SaveGame.h, vehicle_p.h guard it)
#define RESHOLDER_DECLARED
struct ResHolder { char pad[0x60]; ResourceManager *rm; };   // the object the manager returns for id 2 (guess): resource manager at +0x60
#endif
void vehicleLab_prepare();
void vehicleLab_getVehicleFileNames(char *name);
bool vehicleLab_isLoaded(int a, const char *name, SimManager *manager, char b);
bool vehicleLab_check(SimObject *vehicle, SimManager *manager);
void vehicleLab_unload(SimObject *vehicle);
extern int saveVersion;                   // retail 0x6e8648, initialised to 22 (the file format version; guessed name)
void Vehicle_saveToMemory(void *vehicle, char **data, int *size);   // retail 0x4eeb? (another file), guessed name
SimObject *findFvhObject(const char *name, SimManager *manager);    // retail 0x467dc8 (another file), guessed name
extern const char *currentRaceName;      // retail 0x74c198 = gSaveGame.pilot.race (the whole-file SaveGame.cpp reads it that way; SaveGame_p1.cpp still uses this name)
extern SaveGame gSaveGame;                // retail 0x74c16c (guessed name); gSaveGame.pilot.race is what 0x5539d8 reads (0x74c198)
extern SaveGame gSaveGame2;               // retail 0x74d860

// A registry of the objects that the .cs scripts define (guessed: retail 0x74c064, "DatPlugin"-like, owned by another file). Lists 4
// (pilots) and 5 (Campaign) are used by SaveGame::loadCampaign; each list is a Vector of {id, object} pairs (8 B entries, object
// at +4). 0x551aac empties a list and deletes the objects, 0x551b0c empties it and only forgets them. Layout from 0x555634.
struct DatEntry
{
   int id;
   void *object;
};
struct DatRegistry
{
   int a, b;                             // +0 cached object, +4 its name (datRegistry_p.h: cached, cachedId)
   // reconstruction (retail 1.000): NINE lists (H-007; was [6]). sources.py DatRegistry: no Tribes/fork/debug-build class; retail
   // ctor 0x551a44 builds 9 Vector<DatEntry> at +8 and 0x551b5c loops 0..8 (datRegistry_p.h); global 0x74c064, next 0x74c0fc = 0x98 B.
   Vector<DatEntry> lists[9];
   void deleteList(int i);               // 0x551aac
   void forgetList(int i);               // 0x551b0c
   void deleteAll();                     // 0x551b5c (datRegistry_p.h, datRegistry.cpp:52; called by TrainingDelegate::fillList 0x54a7bc)
};
extern DatRegistry datRegistry;           // retail 0x74c064
typedef char DatRegistry_size_check[sizeof(DatRegistry) == 0x98 ? 1 : -1];   // 0x74c064..0x74c0fc

#endif
