// Reconstruction (partial file p2, Starsiege-only). Retail 1.000 0x554bc4-0x555574: SaveGame::Campaign (7 functions).
// File bounds: the 1999 SaveGame file (see SaveGame_p1.cpp); this part has no string literal of its own.
// The part ends at 0x555574, the SaveGame constructor, for two reasons. (1) That constructor calls the Vector<T> constructors
// (0x5573ec, 0x5574d0): Borland emits those template instances at the end of the 1999 file's code, so an object that contains
// them makes the delinker take the whole range up to them (0x554bc4-0x5574e9) as swapped. (2) The functions after it use literals,
// and those cannot be cut cleanly: the literal run 0x6e8691-0x6e8867 of 0x555634-0x555c40 starts one byte past a dword
// (0x6e8690 ends the strings ".dtb" ... "%08d." that the code before 0x553718 uses), and the initialised table at 0x6e864c (used by
// Campaign::clear) is separated from the others by those strings. The table stays in the delinked data (an extern here).
// All names are guesses (see SaveGame.h). 0x555574-0x555cb8 are in SaveGame_p2b.cpp (compiled and compared, not swapped).
#include "SaveGame.h"
#include <string.h>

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
