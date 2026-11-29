// Reconstruction (partial file SaveGameRest_p1). Retail 1.000 0x555634-0x556b4c: SaveGame::loadCampaign .. selectPilotByName (see SaveGameRest.cpp).
#include "SaveGame.h"
#include "console.h"
#include "simBase.h"
#include "resManager.h"
#include "volstrm.h"
#include <string.h>
#include <stdio.h>
#include <direct.h>
#include <windows.h>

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

