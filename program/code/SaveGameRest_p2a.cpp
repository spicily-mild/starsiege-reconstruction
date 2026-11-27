// Reconstruction (partial file SaveGameRest_p2a). Retail 1.000 0x556c94-0x556cdc: SaveGame::findPilotId only (findPilot 0x556cdc is called by vehicle_p2ha under the stand-in name PilotTable::find: see SaveGameRest_p2.cpp, which holds the whole run once that caller is renamed).
#include "SaveGame.h"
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
