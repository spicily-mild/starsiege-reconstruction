// Reconstruction (partial file SaveGameRest_p3). Retail 1.000 0x557230-: SaveGame::promotePilots only (0x557230-0x5572ec). The start-up/exit functions of the two global SaveGames (0x5572ec, 0x557304) need the definitions of gSaveGame/gSaveGame2 here; see SaveGameRest_p3g.txt in recon/program/tools_savegame.
#include "SaveGame.h"
#include "console.h"
#include "simBase.h"
#include "resManager.h"
#include "volstrm.h"
#include <string.h>
#include <stdio.h>
#include <direct.h>
#include <windows.h>

// 0x557230: a pilot that is flagged (flag30) and not active (flag10) takes the place of an active one of the other side
void SaveGame::promotePilots()
{
   for (int i = 0; i < pilotsA.size(); i++)
   {
      if (pilotsA[i]->flag30 && !pilotsA[i]->flag10)
      {
         for (int k = 0; k < pilotsB.size(); k++)
            if (pilotsB[k]->flag10)
            {
               int id = pilotsA[i]->id;
               pilotsA[i]->copyFrom(*pilotsB[k]);
               pilotsB[k]->flag10 = false;
               pilotsA[i]->flag10 = true;
               pilotsA[i]->flag30 = true;
               pilotsA[i]->flag31 = false;
               pilotsA[i]->id = id;
               break;
            }
      }
   }
}
