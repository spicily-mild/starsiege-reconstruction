// Reconstruction (vehw8 part 1 of the Vehicle file A tail, Starsiege-only; retail 1.000 0x4799f8-0x479c2c: Vehicle::playOrderSound alone; a rewrite of the draft
// recon/program/tools_wg_veh/vehicle_pos.draft.txt against the real chat helper 0x467010; file bounds and evidence: vehicle_p1.cpp head comment; all names are GUESSES).
#include "vehicle_w8_p.h"
#include <string.h>
#include <stdlib.h>
#include "console.h"
#include <m_base.h>
#include "simTagDictionary.h"
#include <stdarg.h>
#include <memstrm.h>
#include <stdio.h>
#include <m_trig.h>
#include <m_quat.h>
#include <m_euler.h>
#include "PlayerManager.h"
#include "SaveGame.h"

static inline int activeVoices()
{
   int n = 0;
   if (gVoice0 && gVoice0->active) n++;
   if (gVoice1 && gVoice1->active) n++;
   if (gVoice2 && gVoice2->active) n++;
   return n;
}

// inline in retail (GUESS name): a random fraction of the interval scale
static inline float randScaled(float s) { return globalRandom.getInt() * 2.3283064e-10f * s; }

// 0x4799f8 (GUESS name Vehicle::playOrderSound, vehicleOrders.h declares it void; retail returns 1/0): pilot voice line (sound = line index, prio = chance weight, a = scale of the
// interval (0 = never, divided by the number of voices already playing), b = random delay scale), see the head of vehicle_p1.cpp
bool Vehicle::playOrderSound(int sound, int prio, float a, float b, int unk)
{
   // HEADER REQUEST (vehw8): a named member for the char at Vehicle +0xb18 (padB18 in vehicle_p.h; the draft called it pilotActiveB18, GUESS 0.2)
   if (!(gSaveGame.flag16f0 && a != 0.0f && squawkAll && *((char *)this + 0xb18)))
      return false;
   Obj9c4 *p = obj9c4;
   if (p && p->id && p->id < 16)
   {
      if (activeVoices() && a != 1.0f)
         a = a / activeVoices();
      float roll = randScaled((float)prio / a);
      float delay;
      if (roll < (float)prio)
      {
         int base = (int)roll;
         PlayerManager *pm = dynamic_cast<PlayerManager *>(manager->findObject(0x273));
         for (int i = 0; i < pm->clients.size(); i++)
         {
            int client = pm->clients[i]->id;
            delay = randScaled(b);
            chat467010SendDelayed(manager, client, unk ? unk : id, (const char *)((Obj9c4Voice *)obj9c4)->tab[sound + base], 0, delay);
            timer994.reset();
            timer94c.reset();
            return true;
         }
      }
   }
   return false;
}
