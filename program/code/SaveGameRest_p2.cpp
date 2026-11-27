// Reconstruction (partial file SaveGameRest_p2). Retail 1.000 0x556c94-0x557178: SaveGame::findPilotId .. addInventoryName (see SaveGameRest.cpp).
#include "saveGameRest_p.h"
#include "console.h"
#include "simBase.h"
#include "resManager.h"
#include "volstrm.h"
#include <string.h>
#include <stdio.h>
#include <direct.h>
#include <windows.h>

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
   ((Vehicle *)vehicle)->saveToMemory(&gSaveGame.blobs[i].data, &gSaveGame.blobs[i].size);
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
