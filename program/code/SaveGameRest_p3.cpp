// Reconstruction (partial file SaveGameRest_p3). Retail 1.000 0x557230-: SaveGame::promotePilots, start-up/exit of the global SaveGames, Vector instances.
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
