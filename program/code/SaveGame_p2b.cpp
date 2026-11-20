// Reconstruction (second-tier part p2b, Starsiege-only). Retail 1.000 0x555574-0x555cb8: the SaveGame constructor, loadCampaign,
// clear, dump and the Windows error text function. Compiled and compared, NOT swapped (see SaveGame_p2.cpp for the reasons:
// the Vector<T> instances of the constructor and the literal run that starts one byte past a dword, 0x6e8691).
// The literals of this part are 0x6e8691-0x6e8867; the strings come from the 1999 game itself (campaign scripts, the console).
// Names are guesses (SaveGame.h). The global at 0x74c064 and its lists are another file's (DatPlugin-like registry of the objects
// the .cs scripts define: list 4 holds the pilots defined by a campaign.cs, list 5 the Campaign): types here are guesses (0.2).
#include "SaveGame.h"
#include "console.h"
#include <string.h>
#include <stdio.h>
#include <windows.h>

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
      slots[i][0] = 0;
      slots[i][1] = 0;
   }
   current[0] = &pilot;
   ownsCampaign = false;
   variableNames.clear();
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
      if (p->flag31)
         pilotsB.push_back(p);
      else
         pilotsA.push_back(p);
   }
   datRegistry.forgetList(4);
   campaign = (Campaign *)campaigns[0].object;
   campaign->flagfe80 = training;
   pilot.race = campaign->strfe8c;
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
   variableNames.clear();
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
      delete [] (char *)slots[i][0];
      slots[i][1] = 0;
      slots[i][0] = 0;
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
   unknownVec.setSize(0);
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
   Console->printf("  Name:         %s", campaign->str10);
   Console->printf("  Dir:          %s", campaign->str0c);
   Console->printf("  UsePlanetInv: %s", campaign->flag14 ? "true" : "false");
   Console->printf("  ScanX:        %s", campaign->str18);
   Console->printf("  Encyclopeida: %s", campaign->str1c);
   Console->printf("  Next Mission: %s", campaign->str20);
   Console->printf("  Squad Name:   %s", str16ec ? str16ec : "");
   Console->printf("  Squad Logo:   %s", str16e8 ? str16e8 : "");
   Console->printf("  Player Name:  %s", pilot.name);
   Console->printf("  Player Bio:   %s", pilot.str2c ? pilot.str2c : "");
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
