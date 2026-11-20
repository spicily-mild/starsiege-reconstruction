// Reconstruction (private header of SaveGame_p1.cpp; nothing else includes it). Not a 1999 header: where the 1999 source
// declared SaveGame, its Pilot, Inventory and Campaign is unknown. Names are guesses (class and member names confidence 0.3-0.5;
// the Pilot data members follow the field list in the 1999 script DatPilot_hu.cs, "Pilot pilotData<n> { ... }", confidence 0.4).
#ifndef _SAVEGAME_P1_H_
#define _SAVEGAME_P1_H_
#include "streamio.h"
#include "stringTable.h"
#include "simTagDictionary.h"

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
class Pilot
{
public:
   char unknown00[0xc];                  // +0x00
   int id;                               // +0x0c
   bool flag10;                          // +0x10, reset to true
   int combatDrops;                      // +0x14
   int kills;                            // +0x18
   StringTableEntry str1c;               // +0x1c
   StringTableEntry name;                // +0x20
   StringTableEntry headMedia;           // +0x24
   StringTableEntry race;                // +0x28
   StringTableEntry str2c;               // +0x2c
   bool flag30;                          // +0x30
   bool flag31;                          // +0x31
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
   StringTableEntry str118;              // +0x118
   StringTableEntry str11c;              // +0x11c
   StringTableEntry str120;              // +0x120
   StringTableEntry str124;              // +0x124
   StringTableEntry str128;              // +0x128
   StringTableEntry str12c;              // +0x12c
   StringTableEntry str130;              // +0x130
   StringTableEntry str134;              // +0x134
   int lastScore;                        // +0x138

   ~Pilot();
   void clear();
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

// SaveGame::Inventory, 0x1530 B (Campaign::getInventory 0x554a98 steps 0x1530 B from Campaign+0x34 and compares the
// name at Inventory+0xc). Arrays from write 0x5549d8: 0x400, 0x1000, 0x100 and 0x20 bytes at +0x10, +0x410, +0x1410, +0x1510.
// No virtuals. +0x00..0x0b: constructor 0x5548cc sets a byte, -1, 0 (purpose unknown).
class Inventory
{
public:
   char byte0;                           // +0x00
   int  int4;                            // +0x04, constructor sets -1
   int  int8;                            // +0x08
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

// SaveGame::Campaign: only the part this run needs. Ten Inventory objects start at +0x34 (0x554a98).
class Campaign
{
public:
   char unknown00[0x34];                 // +0x00
   Inventory inventory[10];              // +0x34
   Inventory *getInventory(const char *name);
};

// Global at retail 0x74c198 (read by 0x5539d8): a string compared case-blind with the tag text of IDSTR_RACE_CYBRID, so it
// holds the player's race name. Guessed name and type (confidence 0.4).
extern const char *currentRaceName;

#endif
