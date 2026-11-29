// Reconstruction (whole file, Starsiege-only): the guessed SaveGame.cpp. Retail 1.000 0x553650-0x557584.
// File bounds (evidence): the file's code starts at 0x553650 (the first function that uses a literal of the file's string pool: "%07d",
// which follows the three strings ".dtb", ".dtf", ".sae" that no code refers to) and ends at 0x557584, after the Vector<T> instances
// and the start-up and exit functions of its two global SaveGame objects. The functions at 0x557584-0x557634 post Chat events (they call
// the Chat file's code) and belong to the Chat file. The file name is a GUESS (0.5): retail names SaveGame::saveToFile, loadFromFile,
// write and read and the string "SaveGame::File not yet initialized". All class, member and function names are guesses (SaveGame.h).
// Data (0x6e8648-0x6e89ac): the format version, the table of the ten inventory tag ids, then the literals in the order of use.
// Two global SaveGame objects (retail 0x74c16c and 0x74d860, 0x16f4 B each) are constructed by the start-up code and destroyed by the
// exit code (0x5572ec, 0x557304). gSaveGame.pilot.race (retail 0x74c198) is what Pilot::printRank and the file-name function read.
#include "SaveGame.h"
#include "console.h"
#include "simBase.h"
#include "resManager.h"
#include "volstrm.h"
#include <string.h>
#include <stdio.h>
#include <direct.h>
#include <windows.h>

int saveVersion = 22;                                   // retail 0x6e8648 (guessed name)
int campaignInventoryTags[10] = { 0x1fe39, 0x1fe3a, 0x1fe3b, 0x1fe3c, 0x1fe3d, 0x1fe3e, 0x1fe3f, 0x1fe40, 0x1fe41, 0x1fe42 };   // retail 0x6e864c
// retail 0x6e8674-0x6e8682: three file extensions that no code of the retail exe refers to (unreferenced; the strings sit between the
// table and the literals of 0x553650). Written as data here because a literal needs a use, which would change the code of its function.
// Names and purpose are guesses (0.2): pilot, pilot-file and save-game extensions, from the neighbouring DatPilot / savedGames names.
char extensionDtb[] = ".dtb";
char extensionDtf[] = ".dtf";
char extensionSae[] = ".sae";
SaveGame gSaveGame;                                     // retail 0x74c16c (guessed name)
SaveGame gSaveGame2;                                    // retail 0x74d860

// 0x553650: the 8.3 file name for a pilot id: 3+4 digits for Cybrids (race text IDSTR_RACE_CYBRID), 4+4 digits for the others
void makeFileName(int id, char *out)
{
   char tmp[16];
   *out = 0;
   if (gSaveGame.flag16f0)
   {
      if (stricmp(gSaveGame.pilot.race, SimTagDictionary::getString(0x1fe2f)) == 0)
      {
         sprintf(tmp, "%07d", id);
         strncpy(out, tmp, 3);
         out[3] = 0;
         strcat(out, ".");
         strcat(out, tmp + 3);
      }
      else
      {
         sprintf(tmp, "%08d", id);
         strncpy(out, tmp, 4);
         out[4] = 0;
         strcat(out, ".");
         strcat(out, tmp + 4);
      }
   }
}

const int NumPilotSounds = 45;

// 0x553718: constructor (the 0xc-byte header is shared with Inventory and Campaign, see SaveGame.h).
Pilot::Pilot()
{
   reset();
}

// 0x553738: the scalar deleting destructor of Pilot (flag 1 = delete this): calls clear(). The twin integration had this 35 B
// function as Chunker_g::~Chunker_g (recon/twins/int/code/Chunker_g_553738.cpp, a guess from a similar shape): it is Pilot's,
// since it calls the function at 0x5537f0 that SaveGame::Pilot::read also calls first.
Pilot::~Pilot()
{
   clear();
}

// 0x55375c. Clears everything but +0x00..0x0b and +0x138 (the score at the last skill update).
void Pilot::reset()
{
   id = 0;
   name = 0;
   headMedia = 0;
   race = 0;
   flag10 = true;
   combatDrops = 0;
   kills = 0;
   personality = 0;
   bioRichText = 0;
   generic = false;
   isGenericReservoir = false;
   soundVolName = 0;
   int38 = 0;
   age = 0;
   birthDate = 0;
   planetOfBirth = 0;
   assessment = 0;
   occupation = 0;
   affiliation = 0;
   primaryRedactorConcern = 0;
   callsign = 0;
   for (int i = 0; i < NumPilotSounds; i++)
      sounds[i] = 0;
}

// 0x5537f0: no constructor frame in retail (no `this` test or return value), so a plain member that only calls reset (guess: clear;
// called by ~Pilot and by Pilot::read)
void Pilot::clear()
{
   reset();
}

// 0x5537f8: a rank score, two points per mission (combat drop) plus one per kill.
int Pilot::getScore() const
{
   return combatDrops * 2 + kills;
}

// 0x553808: raises the skills by the new score points: skill and accuracy up (to 1.0), the frequencies down to their floors.
void Pilot::raiseSkills(int points)
{
   float skillRate = 0.02f, skillMax = 1.0f;
   float accuracyRate = 0.02f, accuracyMax = 1.0f;
   float trackRate = -0.05f, trackMin = 0.2f;
   float fireRate = -0.05f, fireMin = 0.4f;
   float losRate = -0.05f, losMin = 0.2f;
   float orderRate = -0.2f, orderMin = 2.0f;
   skill = min(skillMax, points * skillRate + skill);
   accuracy = min(accuracyMax, points * accuracyRate + accuracy);
   trackFreq = max(trackMin, points * trackRate + trackFreq);
   fireFreq = max(fireMin, points * fireRate + fireFreq);
   LOSFreq = max(losMin, points * fireRate + LOSFreq);
   orderFreq = max(orderMin, points * orderRate + orderFreq);
}

// 0x5539ac
void Pilot::updateSkills()
{
   int score = getScore();
   int gained = score - lastScore;
   if (gained > 0)
      raiseSkills(gained);
   lastScore = score;
}

// 0x5539d8: prints (through the tag dictionary) the rank name for the score; Cybrids use the names 0x20058-0x2005e,
// everyone else the IDSTR_REP_* names 0x1febe-0x1fec4 (Novice ... Legendary) (not in the 1999 .cs string files, so the tag ids are written as numbers).
StringTableEntry Pilot::printRank()
{
   int score = getScore();
   bool isCybrid = stricmp(gSaveGame.pilot.race, SimTagDictionary::getString(0x1fe2f)) == 0;
   if (isCybrid)
   {
      if (score < 5) return SimTagDictionary::getString(0x20058);
      else if (score < 12) return SimTagDictionary::getString(0x20059);
      else if (score < 20) return SimTagDictionary::getString(0x2005a);
      else if (score < 45) return SimTagDictionary::getString(0x2005b);
      else if (score < 70) return SimTagDictionary::getString(0x2005c);
      else if (score < 150) return SimTagDictionary::getString(0x2005d);
      else return SimTagDictionary::getString(0x2005e);
   }
   else
   {
      if (score < 5) return SimTagDictionary::getString(0x1febe);
      else if (score < 12) return SimTagDictionary::getString(0x1febf);
      else if (score < 20) return SimTagDictionary::getString(0x1fec0);
      else if (score < 45) return SimTagDictionary::getString(0x1fec1);
      else if (score < 70) return SimTagDictionary::getString(0x1fec2);
      else if (score < 150) return SimTagDictionary::getString(0x1fec3);
      else return SimTagDictionary::getString(0x1fec4);
   }
}

// 0x553af0: the tag text for the accuracy value (0.2 steps; the poor..ace names IDSTR_SKILL_POOR.. are tag ids 0x1fec8-0x1fecd, 0x1fec8 =
// 130760)
StringTableEntry Pilot::printAccuracyLevel()
{
   if (accuracy < 0.2)
      return SimTagDictionary::getString(0x1fec8);
   if (accuracy < 0.4)
      return SimTagDictionary::getString(0x1fec9);
   if (accuracy < 0.6)
      return SimTagDictionary::getString(0x1feca);
   if (accuracy < 0.8)
      return SimTagDictionary::getString(0x1fecb);
   if (accuracy < 1.0f)
      return SimTagDictionary::getString(0x1fecc);
   return SimTagDictionary::getString(0x1fecd);
}

// 0x553bb0: the tag text for the skill value (0.2 steps; the poor..ace names IDSTR_SKILL_POOR.. are tag ids 0x1fec8-0x1fecd, 0x1fec8 =
// 130760)
StringTableEntry Pilot::printSkillLevel()
{
   if (skill < 0.2)
      return SimTagDictionary::getString(0x1fec8);
   if (skill < 0.4)
      return SimTagDictionary::getString(0x1fec9);
   if (skill < 0.6)
      return SimTagDictionary::getString(0x1feca);
   if (skill < 0.8)
      return SimTagDictionary::getString(0x1fecb);
   if (skill < 1.0f)
      return SimTagDictionary::getString(0x1fecc);
   return SimTagDictionary::getString(0x1fecd);
}

// 0x553c70: writes the pilot. Every string goes out as an int length (strlen + 1, 0 for none) and the bytes.
bool Pilot::write(StreamIO *os)
{
   int len;
   os->write(id);
   {
      len = (name && *name) ? strlen(name) + 1 : 0;
      os->write(len);
      os->write(len, name);
   }
   {
      len = (headMedia && *headMedia) ? strlen(headMedia) + 1 : 0;
      os->write(len);
      os->write(len, headMedia);
   }
   {
      len = (race && *race) ? strlen(race) + 1 : 0;
      os->write(len);
      os->write(len, race);
   }
   {
      len = (personality && *personality) ? strlen(personality) + 1 : 0;
      os->write(len);
      os->write(len, personality);
   }
   {
      len = (bioRichText && *bioRichText) ? strlen(bioRichText) + 1 : 0;
      os->write(len);
      os->write(len, bioRichText);
   }
   os->write(combatDrops);
   os->write(kills);
   os->write(flag10);
   os->write(skill);
   os->write(accuracy);
   os->write(aggressiveness);
   os->write(activateDist);
   os->write(deactivateBuff);
   os->write(targetFreq);
   os->write(trackFreq);
   os->write(fireFreq);
   os->write(LOSFreq);
   os->write(orderFreq);
   os->write(generic);
   os->write(isGenericReservoir);
   {
      len = (birthDate && *birthDate) ? strlen(birthDate) + 1 : 0;
      os->write(len);
      os->write(len, birthDate);
   }
   {
      len = (age && *age) ? strlen(age) + 1 : 0;
      os->write(len);
      os->write(len, age);
   }
   {
      len = (planetOfBirth && *planetOfBirth) ? strlen(planetOfBirth) + 1 : 0;
      os->write(len);
      os->write(len, planetOfBirth);
   }
   {
      len = (assessment && *assessment) ? strlen(assessment) + 1 : 0;
      os->write(len);
      os->write(len, assessment);
   }
   {
      len = (occupation && *occupation) ? strlen(occupation) + 1 : 0;
      os->write(len);
      os->write(len, occupation);
   }
   {
      len = (affiliation && *affiliation) ? strlen(affiliation) + 1 : 0;
      os->write(len);
      os->write(len, affiliation);
   }
   {
      len = (primaryRedactorConcern && *primaryRedactorConcern) ? strlen(primaryRedactorConcern) + 1 : 0;
      os->write(len);
      os->write(len, primaryRedactorConcern);
   }
   {
      len = (callsign && *callsign) ? strlen(callsign) + 1 : 0;
      os->write(len);
      os->write(len, callsign);
   }
   if (soundVolName)
   {
      os->write(true);
      len = strlen(soundVolName) + 1;
      os->write(len);
      os->write(len, soundVolName);
      for (int i = 0; i < NumPilotSounds; i++)
      {
         len = strlen(sounds[i]) + 1;
         os->write(len);
         os->write(len, sounds[i]);
      }
   }
   else
   {
      os->write(false);
   }
   return os->getStatus() == STRM_OK;
}

// 0x554240: reads the pilot written by write (strings go through the global string table; the name is case sensitive).
bool Pilot::read(StreamIO *is)
{
   char buf[2048];
   int len;
   clear();
   is->read(&id);
   is->read(&len);
   if (len)
   {
      is->read(len, buf);
      name = stringTable.insert(buf, true);
   }
   is->read(&len);
   if (len)
   {
      is->read(len, buf);
      headMedia = stringTable.insert(buf);
   }
   is->read(&len);
   if (len)
   {
      is->read(len, buf);
      race = stringTable.insert(buf);
   }
   is->read(&len);
   if (len)
   {
      is->read(len, buf);
      personality = stringTable.insert(buf);
   }
   is->read(&len);
   if (len)
   {
      is->read(len, buf);
      bioRichText = stringTable.insert(buf);
   }
   is->read(&combatDrops);
   is->read(&kills);
   is->read(&flag10);
   is->read(&skill);
   is->read(&accuracy);
   is->read(&aggressiveness);
   is->read(&activateDist);
   is->read(&deactivateBuff);
   is->read(&targetFreq);
   is->read(&trackFreq);
   is->read(&fireFreq);
   is->read(&LOSFreq);
   is->read(&orderFreq);
   is->read(&generic);
   is->read(&isGenericReservoir);
   is->read(&len);
   if (len)
   {
      is->read(len, buf);
      birthDate = stringTable.insert(buf);
   }
   is->read(&len);
   if (len)
   {
      is->read(len, buf);
      age = stringTable.insert(buf);
   }
   is->read(&len);
   if (len)
   {
      is->read(len, buf);
      planetOfBirth = stringTable.insert(buf);
   }
   is->read(&len);
   if (len)
   {
      is->read(len, buf);
      assessment = stringTable.insert(buf);
   }
   is->read(&len);
   if (len)
   {
      is->read(len, buf);
      occupation = stringTable.insert(buf);
   }
   is->read(&len);
   if (len)
   {
      is->read(len, buf);
      affiliation = stringTable.insert(buf);
   }
   is->read(&len);
   if (len)
   {
      is->read(len, buf);
      primaryRedactorConcern = stringTable.insert(buf);
   }
   is->read(&len);
   if (len)
   {
      is->read(len, buf);
      callsign = stringTable.insert(buf, true);
   }
   bool hasSounds = false;
   is->read(&hasSounds);
   if (hasSounds)
   {
      is->read(&len);
      if (len)
      {
         is->read(len, buf);
         soundVolName = stringTable.insert(buf);
      }
      for (int i = 0; i < NumPilotSounds; i++)
      {
         is->read(&len);
         if (len)
         {
            is->read(len, buf);
            sounds[i] = stringTable.insert(buf);
         }
      }
   }
   return is->getStatus() == STRM_OK;
}

// 0x554774: assignment. The sound block is copied only when the source has a sound volume; +0x00..0x0b, ... are not copied.
void Pilot::copyFrom(const Pilot &p)
{
   id = p.id;
   flag10 = p.flag10;
   combatDrops = p.combatDrops;
   kills = p.kills;
   personality = p.personality;
   name = p.name;
   headMedia = p.headMedia;
   race = p.race;
   bioRichText = p.bioRichText;
   generic = p.generic;
   isGenericReservoir = p.isGenericReservoir;
   skill = p.skill;
   accuracy = p.accuracy;
   aggressiveness = p.aggressiveness;
   activateDist = p.activateDist;
   deactivateBuff = p.deactivateBuff;
   targetFreq = p.targetFreq;
   trackFreq = p.trackFreq;
   fireFreq = p.fireFreq;
   LOSFreq = p.LOSFreq;
   orderFreq = p.orderFreq;
   if (p.soundVolName)
   {
      soundVolName = p.soundVolName;
      int38 = p.int38;
      for (int i = 0; i < NumPilotSounds; i++)
         sounds[i] = p.sounds[i];
   }
   birthDate = p.birthDate;
   age = p.age;
   planetOfBirth = p.planetOfBirth;
   assessment = p.assessment;
   occupation = p.occupation;
   affiliation = p.affiliation;
   primaryRedactorConcern = p.primaryRedactorConcern;
   callsign = p.callsign;
   lastScore = p.lastScore;
}

// 0x5548cc
SaveGame::Inventory::Inventory()
{
   name = 0;
   clear();
}

// 0x5548f0: the scalar deleting destructor of the 1999 class (flag 1 = delete); the body clears the name.
SaveGame::Inventory::~Inventory()
{
   name = 0;
}

// 0x554908
SaveGame::Inventory &SaveGame::Inventory::operator=(const Inventory &o)
{
   name = o.name;
   memcpy(a, o.a, sizeof(a));
   memcpy(b, o.b, sizeof(b));
   memcpy(c, o.c, sizeof(c));
   memcpy(d, o.d, sizeof(d));
   return *this;
}

// 0x55497c
void SaveGame::Inventory::clear()
{
   name = 0;
   memset(a, 0, sizeof(a));
   memset(b, 0, sizeof(b));
   memset(c, 0, sizeof(c));
   memset(d, 0, sizeof(d));
}

// 0x5549d8
bool SaveGame::Inventory::write(StreamIO *os)
{
   os->write(sizeof(a), a);
   os->write(sizeof(b), b);
   os->write(sizeof(c), c);
   os->write(sizeof(d), d);
   return os->getStatus() == STRM_OK;
}

// 0x554a38
bool SaveGame::Inventory::read(StreamIO *is)
{
   is->read(sizeof(a), a);
   is->read(sizeof(b), b);
   is->read(sizeof(c), c);
   is->read(sizeof(d), d);
   return is->getStatus() == STRM_OK;
}

// 0x554a98: the inventory with this (string table) name, or 0.
SaveGame::Inventory *Campaign::getInventory(const char *invName)
{
   StringTableEntry entry = stringTable.insert(invName);
   for (int i = 0; i < 10; i++)
      if (inventory[i].name == entry)
         return &inventory[i];
   return 0;
}

// 0x554ad4-0x554ba4: setters and adders of the four arrays (guessed names; -1 as the index means every entry).

void SaveGame::Inventory::setA(int i, int v)
{
   if (i == -1)
   {
      for (int k = 0; k < 256; k++)
         a[k] = v;
   }
   else
      a[i] = v;
}

void SaveGame::Inventory::addA(int i, int v)
{
   if (a[i] != -1)
   {
      a[i] += v;
      if (a[i] < 0)
         a[i] = 0;
   }
}

void SaveGame::Inventory::setB(int i, int v)
{
   if (i == -1)
   {
      for (int k = 0; k < 1024; k++)
         b[k] = v;
   }
   else
      b[i] = v;
}

void SaveGame::Inventory::addB(int i, int v)
{
   if (b[i] != -1)
   {
      b[i] += v;
      if (b[i] < 0)
         b[i] = 0;
   }
}

void SaveGame::Inventory::setC(int i, int v)
{
   if (i == -1)
   {
      for (int k = 0; k < 64; k++)
         c[k] = v;
   }
   else
      c[i] = v;
}

void SaveGame::Inventory::addC(int i, int v)
{
   if (c[i] != -1)
   {
      c[i] += v;
      if (c[i] < 0)
         c[i] = 0;
   }
}

void SaveGame::Inventory::setD(int i, char v)
{
   if (i == -1)
   {
      for (int k = 0; k < 32; k++)
         d[k] = v;
   }
   else
      d[i] = v;
}

// 0x554bc4: the base (header), the array of ten inventories and the two extra ones are constructed by the compiler.
Campaign::Campaign()
{
   clear();
}

// 0x554c18
void Campaign::clear()
{
   str0c = 0;
   name = 0;
   usePlanetInv = false;
   scanX = 0;
   encyclopedia = 0;
   curMission = 0;
   flag30 = false;
   curDate = 0;
   intfe74 = 0;
   techLevel = 1;
   playerTeam = 0;
   playerRace = 0;
   cinematicRec = 0;
   cinematicSmk = 0;
   campaignEndSmk = 0;
   flagfe80 = false;
   for (int i = 0; i < 10; i++)
   {
      inventory[i].clear();
      inventory[i].name = SimTagDictionary::getString(campaignInventoryTags[i]);
   }
   intfe84 = 0;
   extraInventory1.clear();
   extraInventory2.clear();
}

// 0x554cd8
Campaign &Campaign::operator=(const Campaign &o)
{
   str0c = o.str0c;
   name = o.name;
   usePlanetInv = o.usePlanetInv;
   scanX = o.scanX;
   encyclopedia = o.encyclopedia;
   curMission = o.curMission;
   cinematicRec = o.cinematicRec;
   cinematicSmk = o.cinematicSmk;
   campaignEndSmk = o.campaignEndSmk;
   flag30 = o.flag30;
   int8 = o.int8;
   for (int i = 0; i < 10; i++)
      inventory[i] = o.inventory[i];
   intfe74 = o.intfe74;
   curDate = o.curDate;
   techLevel = o.techLevel;
   flagfe80 = o.flagfe80;
   intfe84 = o.intfe84;
   playerTeam = o.playerTeam;
   playerRace = o.playerRace;
   return *this;
}

// 0x554d9c
void Campaign::setInventoryA(const char *invName, int i, int v)
{
   StringTableEntry entry = stringTable.insert(invName);
   for (int k = 0; k < 10; k++)
      if (inventory[k].name == entry)
      {
         inventory[k].setA(i, v);
         return;
      }
}

// 0x554df0
void Campaign::setInventoryB(const char *invName, int i, int v)
{
   StringTableEntry entry = stringTable.insert(invName);
   for (int k = 0; k < 10; k++)
      if (inventory[k].name == entry)
      {
         inventory[k].setB(i, v);
         return;
      }
}

// 0x554e44: strings as an int length (strlen + 1, 0 for none) and the bytes
bool Campaign::write(StreamIO *os)
{
   int len;
   len = (str0c && *str0c) ? strlen(str0c) + 1 : 0;
   os->write(len);
   os->write(len, str0c);
   len = (name && *name) ? strlen(name) + 1 : 0;
   os->write(len);
   os->write(len, name);
   len = (scanX && *scanX) ? strlen(scanX) + 1 : 0;
   os->write(len);
   os->write(len, scanX);
   len = (encyclopedia && *encyclopedia) ? strlen(encyclopedia) + 1 : 0;
   os->write(len);
   os->write(len, encyclopedia);
   len = (curMission && *curMission) ? strlen(curMission) + 1 : 0;
   os->write(len);
   os->write(len, curMission);
   os->write(flag30);
   len = (cinematicRec && *cinematicRec) ? strlen(cinematicRec) + 1 : 0;
   os->write(len);
   os->write(len, cinematicRec);
   len = (cinematicSmk && *cinematicSmk) ? strlen(cinematicSmk) + 1 : 0;
   os->write(len);
   os->write(len, cinematicSmk);
   len = (campaignEndSmk && *campaignEndSmk) ? strlen(campaignEndSmk) + 1 : 0;
   os->write(len);
   os->write(len, campaignEndSmk);
   os->write(usePlanetInv);
   os->write(10);
   for (int i = 0; i < 10; i++)
      if (!inventory[i].write(os))
         return false;
   os->write(curDate);
   os->write(intfe74);
   os->write(techLevel);
   len = (playerTeam && *playerTeam) ? strlen(playerTeam) + 1 : 0;
   os->write(len);
   os->write(len, playerTeam);
   len = (playerRace && *playerRace) ? strlen(playerRace) + 1 : 0;
   os->write(len);
   os->write(len, playerRace);
   return os->getStatus() == STRM_OK;
}

// 0x55519c: every string length is checked against the 1024-byte buffer
bool Campaign::read(StreamIO *is)
{
   char buf[1024];
   int len;
   clear();
   is->read(&len);
   if (len > 1024)
      return false;
   if (len)
   {
      is->read(len, buf);
      str0c = stringTable.insert(buf);
   }
   is->read(&len);
   if (len > 1024)
      return false;
   if (len)
   {
      is->read(len, buf);
      name = stringTable.insert(buf);
   }
   is->read(&len);
   if (len > 1024)
      return false;
   if (len)
   {
      is->read(len, buf);
      scanX = stringTable.insert(buf);
   }
   is->read(&len);
   if (len > 1024)
      return false;
   if (len)
   {
      is->read(len, buf);
      encyclopedia = stringTable.insert(buf);
   }
   is->read(&len);
   if (len > 1024)
      return false;
   if (len)
   {
      is->read(len, buf);
      curMission = stringTable.insert(buf);
   }
   is->read(&flag30);
   is->read(&len);
   if (len > 1024)
      return false;
   if (len)
   {
      is->read(len, buf);
      cinematicRec = stringTable.insert(buf);
   }
   is->read(&len);
   if (len > 1024)
      return false;
   if (len)
   {
      is->read(len, buf);
      cinematicSmk = stringTable.insert(buf);
   }
   is->read(&len);
   if (len > 1024)
      return false;
   if (len)
   {
      is->read(len, buf);
      campaignEndSmk = stringTable.insert(buf);
   }
   is->read(&usePlanetInv);
   is->read(&len);
   if (len != 10)
      return false;
   for (int i = 0; i < 10; i++)
      if (!inventory[i].read(is))
         return false;
   is->read(&curDate);
   is->read(&intfe74);
   is->read(&techLevel);
   is->read(&len);
   if (len > 1024)
      return false;
   if (len)
   {
      is->read(len, buf);
      playerTeam = stringTable.insert(buf);
   }
   is->read(&len);
   if (len > 1024)
      return false;
   if (len)
   {
      is->read(len, buf);
      playerRace = stringTable.insert(buf);
   }
   return is->getStatus() == STRM_OK;
}

// 0x555574
SaveGame::SaveGame()
{
   initialized = false;
   flag16f0 = false;
   campaign = 0;
   str16e8 = 0;
   str16ec = 0;
   for (int i = 0; i < 4; i++)
   {
      current[i] = 0;
      blobs[i].data = 0;
      blobs[i].size = 0;
   }
   current[0] = &pilot;
   ownsCampaign = false;
   inventoryNames.clear();
   flag16f1 = false;
}

// 0x555634: reads campaign\<name>\campaign.cs (or training\campaign.cs), runs it through the console and takes the pilots and the
// Campaign that the script defined from the registry.
bool SaveGame::loadCampaign(const char *campaignName, const char *playerName, const char *face, const char *squadName,
                            const char *squadLogo, bool training)
{
   clear();
   char path[256];
   if (training)
      sprintf(path, "training\\campaign.cs");
   else
      sprintf(path, "campaign\\%s\\campaign.cs", campaignName);
   FileRStream file;
   if (!file.open(path))
      return false;
   file.close();
   Console->setVariable("$temp", path);
   Console->evaluate("exec($temp);", true, 0, 0);
   Vector<DatEntry> &campaigns = datRegistry.lists[5];
   if (campaigns.size() != 1)
   {
      if (campaigns.size() != 0)
         Console->printf("Error: file \"%s\" multiple Campaign definition", path);
      else
         Console->printf("Error: file \"%s\" missing Campaign definition", path);
      return false;
   }
   pilot.name = stringTable.insert(playerName, true);
   pilot.headMedia = stringTable.insert(face);
   if (squadLogo)
      str16e8 = stringTable.insert(squadLogo);
   if (squadName)
      str16ec = stringTable.insert(squadName, true);
   Vector<DatEntry> &pilots = datRegistry.lists[4];
   for (int i = 0; i < pilots.size(); i++)
   {
      Pilot *p = (Pilot *)pilots[i].object;
      p->lastScore = p->getScore();
      if (p->isGenericReservoir)
         pilotsB.push_back(p);
      else
         pilotsA.push_back(p);
   }
   datRegistry.forgetList(4);
   campaign = (Campaign *)campaigns[0].object;
   campaign->flagfe80 = training;
   pilot.race = campaign->playerRace;
   if (training)
      campaign->str0c = stringTable.insert("training");
   else
   {
      sprintf(path, "campaign\\%s", campaignName);
      campaign->str0c = stringTable.insert(path);
   }
   flag16f0 = true;
   ownsCampaign = true;
   initialized = true;
   flag16f1 = true;
   Console->evaluate("campaignInitInventories();", true, 0, 0);
   return true;
}

// 0x555908: forgets everything (deletes the pilots and the Campaign it owns)
void SaveGame::clear()
{
   int i;
   inventoryNames.clear();
   flag16f0 = false;
   for (i = 0; i < pilotsA.size(); i++)
      delete pilotsA[i];
   pilotsA.setSize(0);
   for (i = 0; i < pilotsB.size(); i++)
      delete pilotsB[i];
   pilotsB.setSize(0);
   pilot.clear();
   pilot.reset();
   for (i = 0; i < 4; i++)
   {
      delete [] blobs[i].data;
      blobs[i].size = 0;
      blobs[i].data = 0;
      current[i] = 0;
   }
   current[0] = &pilot;
   if (!ownsCampaign)
      delete campaign;
   else
      datRegistry.deleteList(5);
   datRegistry.deleteList(4);
   campaign = 0;
   ownsCampaign = false;
   inventory.clear();
   str16e8 = 0;
   str16ec = 0;
   variables.setSize(0);
   initialized = false;
   flag16f1 = false;
}

// 0x555ab0 (the retail text spells "Encyclopeida")
void SaveGame::dump()
{
   if (!flag16f0)
   {
      Console->printf("SaveGame::File not yet initialized");
      return;
   }
   Console->printf("Save Game Image:");
   Console->printf("  Name:         %s", campaign->name);
   Console->printf("  Dir:          %s", campaign->str0c);
   Console->printf("  UsePlanetInv: %s", campaign->usePlanetInv ? "true" : "false");
   Console->printf("  ScanX:        %s", campaign->scanX);
   Console->printf("  Encyclopeida: %s", campaign->encyclopedia);
   Console->printf("  Next Mission: %s", campaign->curMission);
   Console->printf("  Squad Name:   %s", str16ec ? str16ec : "");
   Console->printf("  Squad Logo:   %s", str16e8 ? str16e8 : "");
   Console->printf("  Player Name:  %s", pilot.name);
   Console->printf("  Player Bio:   %s", pilot.bioRichText ? pilot.bioRichText : "");
}

// 0x555c40: sets the console variable Dlg::Error to the tag text for tagId (formatted with `what`) and the Windows error text
void SaveGame::setError(int tagId, const char *what)
{
   char buf[512];
   char *msg;
   FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM, 0, GetLastError(), 0x400, (char *)&msg, 0, 0);
   sprintf(buf, SimTagDictionary::getString(tagId), what);
   strcat(buf, msg);
   Console->setVariable("Dlg::Error", buf);
   LocalFree(msg);
}

// 0x555cb8: writes the whole game to savedGames\<fileName> through an LZH compressing stream
bool SaveGame::saveToFile(const char *fileName)
{
   if (!flag16f0)
      return false;
   WIN32_FIND_DATA fd;
   HANDLE h = FindFirstFile("savedGames", &fd);
   if (h == INVALID_HANDLE_VALUE || !(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
   {
      // retail 1.000: the call at 0x555cf2 goes to 0x6ac3d0 = CW32MT.LIB module MKDIR.C, public __mkdir, the C name _mkdir (BC5 DIR.H line 133).
      // mkdir (public _mkdir, DIR.H line 140) is a separate 8-byte stub module that retail does not hold: linking it put the library tail
      // from 0x6ac838 (__unlink) 8 B late (the SaveGameRest_p1 relink failure of 2026-11-27; found by comparing the two x.map files).
      if (_mkdir("savedGames") == -1)
      {
         setError(0x1ff4d, "savedGames");
         return false;
      }
   }
   else
      FindClose(h);
   FileWStream file(true);
   char path[1024];
   sprintf(path, "%s\\%s", "savedGames", fileName);
   if (!file.open(path))
   {
      setError(0x1ff4e, fileName);
      return false;
   }
   LZHWStream lzh;
   lzh.attach(file);
   bool result = write(&lzh);
   lzh.detach();
   file.close();
   if (file.getStatus() != STRM_CLOSED)
   {
      setError(0x1ff4e, fileName);
      result = false;
   }
   initialized = false;
   return result;
}

// 0x555e24
bool SaveGame::loadFromFile(const char *fileName)
{
   clear();
   FileRStream file;
   char path[1024];
   sprintf(path, "%s\\%s", "savedGames", fileName);
   if (!file.open(path))
      return false;
   LZHRStream lzh;
   lzh.attach(file);
   bool result = read(&lzh);
   if (result)
      flag16f0 = true;
   lzh.detach();
   file.close();
   initialized = false;
   return result;
}

// the manager's resource manager (guess: an inline helper of the 1999 source; retail shows a copy of the manager pointer)
inline ResourceManager *getResourceManager(SimManager *m)
{
   ResHolder *holder = (ResHolder *)m->findObject(2);
   return holder ? holder->rm : 0;
}

// 0x555ef8: for every vehicle file (*.fvh, resource search path first and the vehicles directory after it) either loads its bytes
// into the slot (when the campaign has usePlanetInv false) or loads, checks and unloads the vehicle through the vehicle lab.
// Strings and the functions of the vehicle lab are another file's (guessed names).
void SaveGame::loadVehicleFiles(SimManager *manager, int slot)
{
   const char *pattern = "*.fvh";
   const char *dirPattern = "vehicles\\*.fvh";
   char path[256];
   bool plain = !campaign->usePlanetInv;
   if (!plain)
      vehicleLab_prepare();
   FindMatch fm((char *)pattern, 256);
   getResourceManager(manager)->findMatches(&fm);
   int i;
   for (i = 0; i < fm.numMatches(); i++)
   {
      strcpy(path, fm.matchList[i]);
      if (plain)
      {
         loadSlotFile(manager, slot, path);
         return;
      }
      vehicleLab_getVehicleFileNames(path);
      if (!vehicleLab_isLoaded(0, path, manager, 0))
      {
         SimObject *vehicle = findFvhObject(path, manager);
         *((char *)vehicle + 0x430) = 1;
         *((char *)vehicle + 0x9b8) = 1;
         manager->addObject(vehicle);
         if (!vehicleLab_check(vehicle, manager))
         {
            loadSlotFile(manager, slot, path);
            manager->deleteObject(vehicle);
            return;
         }
         vehicleLab_unload(vehicle);
         manager->deleteObject(vehicle);
      }
   }
   WIN32_FIND_DATA fd;
   HANDLE h = FindFirstFile(dirPattern, &fd);
   if (h != INVALID_HANDLE_VALUE)
   {
      do
      {
         strcpy(path, fd.cFileName);
         if (plain)
         {
            loadSlotFile(manager, slot, path);
            return;
         }
         vehicleLab_getVehicleFileNames(path);
         if (!vehicleLab_isLoaded(0, path, manager, 0))
         {
            SimObject *vehicle = findFvhObject(path, manager);
            *((char *)vehicle + 0x430) = 1;
            *((char *)vehicle + 0x9b8) = 1;
            manager->addObject(vehicle);
            if (!vehicleLab_check(vehicle, manager))
            {
               loadSlotFile(manager, slot, path);
               manager->deleteObject(vehicle);
               return;
            }
            vehicleLab_unload(vehicle);
            manager->deleteObject(vehicle);
         }
      } while (FindNextFile(h, &fd));
   }
}

// 0x5561a8
bool SaveGame::write(StreamIO *os)
{
   int len;
   int i;
   os->write(saveVersion);
   if (!pilot.write(os))
      return false;
   os->write(pilotsA.size());
   for (i = 0; i < pilotsA.size(); i++)
      if (!pilotsA[i]->write(os))
         return false;
   os->write(pilotsB.size());
   for (i = 0; i < pilotsB.size(); i++)
      if (!pilotsB[i]->write(os))
         return false;
   if (!campaign->write(os))
      return false;
   if (!inventory.write(os))
      return false;
   len = (str16e8 && *str16e8) ? strlen(str16e8) + 1 : 0;
   os->write(len);
   os->write(len, str16e8);
   len = (str16ec && *str16ec) ? strlen(str16ec) + 1 : 0;
   os->write(len);
   os->write(len, str16ec);
   for (i = 0; i < 4; i++)
   {
      os->write(blobs[i].size);
      if (blobs[i].size)
         os->write(blobs[i].size, blobs[i].data);
   }
   for (i = 1; i <= 3; i++)
   {
      int index = -1;
      if (current[i])
         for (Pilot **p = pilotsA.begin(); p < pilotsA.end(); p++)
            if (*p == current[i])
            {
               index = p - pilotsA.begin();
               break;
            }
      os->write(index);
   }
   os->write(variables.size());
   for (i = 0; i < variables.size(); i++)
   {
      const char *name = variables[i].name;
      const char *value = variables[i].value;
      len = (name && *name) ? strlen(name) + 1 : 0;
      os->write(len);
      os->write(len, name);
      len = (value && *value) ? strlen(value) + 1 : 0;
      os->write(len);
      os->write(len, value);
   }
   len = inventoryNames.size();
   os->write(len);
   for (i = 0; i < inventoryNames.size(); i++)
   {
      len = (inventoryNames[i] && *inventoryNames[i]) ? strlen(inventoryNames[i]) + 1 : 0;
      os->write(len);
      if (len)
         os->write(len, inventoryNames[i]);
   }
   return os->getStatus() == STRM_OK;
}

// 0x556570
bool SaveGame::read(StreamIO *is)
{
   char buf[1024];
   int version;
   int len;
   int i;
   Pilot *pa;
   Pilot *pb;
   is->read(&version);
   if (saveVersion != version)
   {
      Console->printf("Cannot read saved game, wrong version");
      return false;
   }
   if (!pilot.read(is))
      return false;
   is->read(&len);
   for (i = 0; i < len; i++)
   {
      pa = new Pilot;
      if (!pa->read(is))
         return false;
      pilotsA.push_back(pa);
   }
   is->read(&len);
   for (i = 0; i < len; i++)
   {
      pb = new Pilot;
      if (!pb->read(is))
         return false;
      pilotsB.push_back(pb);
   }
   campaign = new Campaign;
   if (!campaign->read(is))
      return false;
   ownsCampaign = false;
   if (!inventory.read(is))
      return false;
   is->read(&len);
   if (len)
   {
      is->read(len, buf);
      str16e8 = stringTable.insert(buf);
   }
   is->read(&len);
   if (len)
   {
      is->read(len, buf);
      str16ec = stringTable.insert(buf, true);
   }
   for (i = 0; i < 4; i++)
   {
      is->read(&blobs[i].size);
      if (blobs[i].size)
      {
         blobs[i].data = new char[blobs[i].size];
         is->read(blobs[i].size, blobs[i].data);
      }
   }
   for (i = 1; i <= 3; i++)
   {
      int index;
      is->read(&index);
      if (index >= 0 && index < pilotsA.size())
         current[i] = pilotsA[index];
   }
   int numVars;
   is->read(&numVars);
   for (i = 0; i < numVars; i++)
   {
      VarPair pair;
      is->read(&len);
      if (len > 1024)
         return false;
      if (len)
      {
         is->read(len, buf);
         pair.name = stringTable.insert(buf);
      }
      else
         pair.name = stringTable.insert("");
      is->read(&len);
      if (len > 1024)
         return false;
      if (len)
      {
         is->read(len, buf);
         pair.value = stringTable.insert(buf);
      }
      else
         pair.value = stringTable.insert("");
      variables.push_back(pair);
   }
   is->read(&len);
   inventoryNames.setSize(len);
   for (i = 0; i < inventoryNames.size(); i++)
   {
      is->read(&len);
      if (len > 1024)
         return false;
      if (len)
      {
         is->read(len, buf);
         inventoryNames[i] = stringTable.insert(buf);
      }
   }
   return is->getStatus() == STRM_OK;
}

// 0x556a18: makes the registry's single Campaign this game's own
bool SaveGame::installCampaign()
{
   Vector<DatEntry> &campaigns = datRegistry.lists[5];
   if (campaigns.size() > 1)
   {
      Console->printf("Error: multiple Campaign defintions");
      return false;
   }
   if (campaigns.size() == 1)
      if (((Campaign *)campaigns[0].object) == campaign)
      {
         ownsCampaign = true;
         return true;
      }
   datRegistry.deleteList(5);
   Console->evaluate("Campaign campaignInfo { usePlanetInv = true; };", false, 0, 0);
   if (campaigns.size() != 1)
   {
      Console->printf("Error: could not install Campaign defintions");
      return false;
   }
   campaign->int8 = ((Campaign *)campaigns[0].object)->int8;
   delete campaigns[0].object;
   campaigns[0].object = campaign;
   ownsCampaign = true;
   return true;
}

// 0x556ad8: puts the pilot with this id into slot 1..3
void SaveGame::selectPilot(int slot, int id)
{
   if (slot >= 1 && slot <= 3)
   {
      current[slot] = 0;
      for (int i = 0; i < pilotsA.size(); i++)
         if (id == pilotsA[i]->id)
         {
            current[slot] = pilotsA[i];
            initialized = true;
            return;
         }
   }
}

// 0x556b24
void SaveGame::selectPilotByName(int slot, const char *pilotName)
{
   if (pilotName)
   {
      int id = findPilotId(pilotName);
      if (id != -1)
         selectPilot(slot, id);
   }
}

// 0x556b4c: loads the file of a pilot's picture/voice (<name>.<ext>) into slot's blob
// FUNCTIONAL, not exact (2026-11-20, stop rule: two rounds by the matcher, two by the lead): funcdiff -S identical; retail keeps
// this in ebx and slot in esi, ours the other way round (quirk C25). Tried: Blob&, early return, nested ifs, hoisted locals,
// locals at the top, this->, != NULL, an inline blob accessor, an inline range test. This blocks the whole-file swap.
void SaveGame::loadSlotFile(SimManager *manager, int slot, const char *name)
{
   if (slot >= 0 && slot <= 3 && name)
   {
      blobs[slot].size = 0;
      delete [] blobs[slot].data;
      SimObject *obj = findFvhObject(name, manager);
      if (obj)
      {
         delete obj;
         FileRStream file;
         char path[256];
         sprintf(path, "vehicles\\%s", name);
         if (!file.open(path))
         {
            sprintf(path, "training\\%s", name);
            if (!file.open(path))
               return;
         }
         blobs[slot].size = file.getSize();
         blobs[slot].data = new char[file.getSize()];
         initialized = true;
         file.read(file.getSize(), blobs[slot].data);
         file.close();
      }
   }
}

// 0x556c94: the id of the pilot with this name, or -1
int SaveGame::findPilotId(const char *pilotName)
{
   for (Pilot **p = pilotsA.begin(); p < pilotsA.end(); p++)
      if (stricmp((*p)->name, pilotName) == 0)
         return (*p)->id;
   return -1;
}

// 0x556cdc
Pilot *SaveGame::findPilot(int id)
{
   for (Pilot **p = pilotsA.begin(); p < pilotsA.end(); p++)
      if (id == (*p)->id)
         return *p;
   return 0;
}

// 0x556d10: the index of a pilot of side A in the vector, or -1 (found by the "MORE STARTS" hint of blockmap)
int SaveGame::findPilotIndex(Pilot *p)
{
   for (int i = 0; i < pilotsA.size(); i++)
      if (p == pilotsA[i])
         return i;
   return -1;
}

// 0x556d34
SaveGame &SaveGame::operator=(const SaveGame &o)
{
   int i, k;
   Pilot *p;
   pilot.copyFrom(o.pilot);
   pilotsA.setSize(o.pilotsA.size());
   for (i = 0; i < o.pilotsA.size(); i++)
   {
      p = new Pilot;
      p->copyFrom(*o.pilotsA[i]);
      pilotsA[i] = p;
   }
   pilotsB.setSize(o.pilotsB.size());
   for (i = 0; i < o.pilotsB.size(); i++)
   {
      p = new Pilot;
      p->copyFrom(*o.pilotsB[i]);
      pilotsB[i] = p;
   }
   current[0] = &pilot;
   for (i = 1; i < 4; i++)
   {
      current[i] = 0;
      if (o.current[i])
         for (k = 0; k < o.pilotsA.size(); k++)
            if (o.current[i] == o.pilotsA[k])
            {
               current[i] = pilotsA[k];
               break;
            }
   }
   for (i = 0; i < 4; i++)
   {
      blobs[i].size = o.blobs[i].size;
      if (blobs[i].size)
      {
         blobs[i].data = new char[blobs[i].size];
         memcpy(blobs[i].data, o.blobs[i].data, blobs[i].size);
      }
      else
         blobs[i].data = 0;
   }
   campaign = new Campaign;
   *campaign = *o.campaign;
   ownsCampaign = false;
   inventory = o.inventory;
   str16e8 = o.str16e8;
   str16ec = o.str16ec;
   variables = o.variables;
   inventoryNames = o.inventoryNames;
   initialized = o.initialized;
   flag16f0 = true;
   return *this;
}

// 0x556fd4: frees the saved file bytes of slot i of the global game
void SaveGame::clearBlob(int i)
{
   gSaveGame.blobs[i].size = 0;
   delete [] gSaveGame.blobs[i].data;
   gSaveGame.blobs[i].data = 0;
   initialized = true;
}

// 0x557000: stores a vehicle's saved form in slot i of the global game
void SaveGame::saveVehicle(int i, void *vehicle)
{
   initialized = true;
   clearBlob(i);
   Vehicle_saveToMemory(vehicle, &gSaveGame.blobs[i].data, &gSaveGame.blobs[i].size);
}

// 0x557030: remembers every $mission:: variable
void SaveGame::exportVariables()
{
   variables.clear();
   Vector<const char *> names(5);
   Vector<const char *> values(5);
   Console->exportVariables("$mission::*", names, values);
   for (int i = 0; i < names.size(); i++)
   {
      VarPair pair;
      pair.name = stringTable.insert(names[i]);
      pair.value = stringTable.insert(values[i]);
      variables.push_back(pair);
   }
}

// 0x557100
void SaveGame::importVariables()
{
   Console->evaluate("deleteVariables(\"$mission::*\");", true, 0, 0);
   for (int i = 0; i < variables.size(); i++)
      Console->setVariable(variables[i].name, variables[i].value);
}

// 0x557148
void SaveGame::addInventoryName(Inventory *inv)
{
   inventoryNames.push_back(inv->name);
}

// 0x557178: moves the used entries of slots 1..3 to the front. Exact with two arrays of four indexed by slot number (p[n], p[i],
// entry 0 unused): retail's frame 0x38 = this, n, Pilot*[4], Blob[4]; the field-wise copies (size first) are retail's order.
void SaveGame::compactSlots()
{
   int n = 1;
   int i;
   Pilot *p[4];
   Blob b[4];
   for (i = 1; i < 4; i++)
      if (current[i])
      {
         p[n] = current[i];
         b[n].size = blobs[i].size;
         b[n].data = blobs[i].data;
         n++;
      }
   for (i = 1; i < 4; i++)
      if (i < n)
      {
         current[i] = p[i];
         blobs[i].size = b[i].size;
         blobs[i].data = b[i].data;
      }
      else
      {
         current[i] = 0;
         blobs[i].size = 0;
         blobs[i].data = 0;
      }
}

// 0x557230: a pilot that is flagged (flag30) and not active (flag10) takes the place of an active one of the other side
void SaveGame::promotePilots()
{
   for (int i = 0; i < pilotsA.size(); i++)
   {
      if (pilotsA[i]->generic && !pilotsA[i]->flag10)
      {
         for (int k = 0; k < pilotsB.size(); k++)
            if (pilotsB[k]->flag10)
            {
               int id = pilotsA[i]->id;
               pilotsA[i]->copyFrom(*pilotsB[k]);
               pilotsB[k]->flag10 = false;
               pilotsA[i]->flag10 = true;
               pilotsA[i]->generic = true;
               pilotsA[i]->isGenericReservoir = false;
               pilotsA[i]->id = id;
               break;
            }
      }
   }
}
