// Reconstruction (partial file SaveGameRest, Starsiege-only). Retail 1.000 0x555574-0x557584: the rest of the guessed SaveGame file
// after SaveGame_p1.cpp (0x553718) and SaveGame_p2.cpp (0x554bc4-0x555574).
// File bounds (evidence): see SaveGame.cpp (whole-file draft). Start: 0x555574 is the SaveGame constructor, the first user of the
// class's own Vector<T> instances. End: 0x557584, after the start-up/exit functions of the two global SaveGame objects
// (0x5572ec, 0x557304) and the Vector<T> instance triples (0x5573ec.., 0x5574a0..: 28/152 B ctor/resize); the three functions at
// 0x557584-0x557634 call the Chat file's code (0x558490, virtual +0x68, event 0x286) and belong to the Chat file, whose
// Persistent thunks follow. File name and all member/function names are guesses (SaveGame.h).
// Code copied from SaveGame.cpp (the whole-file draft, 59 of 60 functions exact), cut at 0x555574.
#include "SaveGame.h"
#include "console.h"
#include "simBase.h"
#include "resManager.h"
#include "volstrm.h"
#include <string.h>
#include <stdio.h>
#include <direct.h>
#include <windows.h>

SaveGame gSaveGame;                                     // retail 0x74c16c (guessed name)
SaveGame gSaveGame2;                                    // retail 0x74d860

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
