// Reconstruction (part a of the head of the Vehicle file B, Starsiege-only; retail 1.000 0x47b0a8-0x47b56c: setPilotId and loadAIData with its float constants; the helper set
// 0x47ae00-0x47b0a8 before it is not written; all names are GUESSES, see vehicle_p.h and vehicle_p2h.cpp for the bounds and the evidence).
#include "grdBlock.h"
#include "grdFile.h"
#include "vehicle_p.h"
#include "SaveGame.h"
#include "simVolume.h"
#include <m_mul.h>
#include <m_dot.h>
#include <string.h>
#include <stdlib.h>

// 0x47b0a8 (GUESS name Vehicle::setPilotId): stores the pilot id and loads the AI data when the vehicle is already in a manager
void Vehicle::setPilotId(int id)
{
   unk9bc = id;
   if (manager)
      loadAIData();
}

// 0x47b0bc (retail name Vehicle::loadAIData): finds the pilot record by id (ids 1..15 in the table, others in the global list; the volume named in
// the record is opened once), sets the reaction timers with random jitter and loads the four AI nets
Obj9c4 *Vehicle::loadAIData()
{
   if (unk9bc == -1 || unk9b8)
      obj9c4 = 0;
   else if (unk9bc != 0 && unk9bc < 16)
   {
      obj9c4 = (Obj9c4 *) gSaveGame.findPilot(unk9bc);   // was pilotTable.find (stand-in); Obj9c4 is the vehicle's view of SaveGame's Pilot
      if (obj9c4->volName)
      {
         obj9c4->vol = new SimVolume;
         manager->addObject(obj9c4->vol);
         obj9c4->vol->open(obj9c4->volName);
      }
   }
   else
   {
      Vector<PilotRef> *list = &pilotList;
      for (int i = 0; i < list->size(); i++)
      {
         Obj9c4 *p = (*list)[i].pilot;
         if (p->id == unk9bc)
         {
            obj9c4 = p;
            break;
         }
      }
   }
   Obj9c4 *pilot = obj9c4;
   if (pilot)
   {
      aiTimer[0].set(globalRandom.getFloat(0.9f, 1.1f) * pilot->f104, true, globalRandom.getFloat(0.0f, 1.0f));
      aiTimer[1].set(globalRandom.getFloat(0.9f, 1.1f) * obj9c4->f108, true, globalRandom.getFloat(0.0f, 1.0f));
      aiTimer[2].set(globalRandom.getFloat(0.9f, 1.1f) * obj9c4->f10c, true, globalRandom.getFloat(0.0f, 1.0f));
      aiTimer[3].set(globalRandom.getFloat(0.9f, 1.1f) * obj9c4->f110, true, globalRandom.getFloat(0.0f, 1.0f));
      aiTimer[4].set(globalRandom.getFloat(0.9f, 1.1f) * obj9c4->f114, true, globalRandom.getFloat(0.0f, 1.0f));
      aiTimer[5].set(0.3f, true, globalRandom.getFloat(0.0f, 1.0f));
      aiTimer[6].set(globalRandom.getFloat(0.9f, 1.1f) * 15.0f, true, globalRandom.getFloat(0.0f, 1.0f));
      loadFireAI(def->fireNet);
      loadTargetPartAI(def->targetPartNet);
      loadManeuverAI(def->maneuverNet);
      loadRetreatAI(def->retreatNet);
      if (weapons)
         weapons->updateEffects(obj9c4->f0f4);
   }
   return obj9c4;
}

