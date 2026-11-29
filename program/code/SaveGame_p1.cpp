// Reconstruction (partial file p1, Starsiege-only). Retail 1.000 0x553718-0x554bc4.
// File bounds (lead's decision): the 1999 SaveGame file runs 0x553738-0x557634 (lead set 0x55375c; the destructor 0x553738 moved the start, see below) (the Chat file follows); this is its first part:
// SaveGame::Pilot (0x55375c-0x55497c), SaveGame::Inventory (0x5548cc-0x554ba4) and Campaign::getInventory (0x554a98).
// File name "SaveGame.cpp" is a GUESS (confidence 0.5): retail names SaveGame::saveToFile/loadFromFile/write/read (0x555cb8-0x556570).
// All class, member and function names below are guesses (see SaveGame.h); the data members of Pilot follow DatPilot_hu.cs.
// No string literal in this part (the tag text comes from tagDictionary.idToString at run time). 0x553af0 and 0x553bb0 keep
// their double constants in the code segment after the function, as in retail.
#include "SaveGame.h"
#include <string.h>
#include <stdlib.h>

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
