// Reconstruction (part m3c of the Vehicle file A between 0x46d6c4 and 0x4701c4, Starsiege-only; retail 1.000 0x46fb34-0x46fca4: target nearest contact, two list searches (sub_46fb34, sub_46fc4c, sub_46fc80); matcher veh8). A copy of the functions of vehicle_m3.cpp (draft, which holds the
// evidence and the other functions of the range). All names are GUESSES, see vehicle_p.h, vehicle_m.h, vehicle_m2.h and vehicle_m3.h.
#include "vehicle_m3.h"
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
#include "simAction.h"
#include "netGhostManager.h"
#include "simTerrain.h"
#include "simDamageEv.h"
#include <m_dot.h>
#include <m_mul.h>
#include <m_mat3.h>

// 0x46fb34 (GUESS 0.3): updates the sensor (Sensor 0x54d938) and targets the first contact of the type bits 0x800200 (vehicle or static shape) that is hostile to this side (`friendly` set: not hostile); no contact: no target
void Vehicle::sub_46fb34(char friendly)
{
   sensor.sub_54d938(this, 1, getTransform().p, 0.0f);
   SensorList &l = sensor.contacts;
   for (SensorEntry *e = l.begin(); e != l.end(); e++)
   {
      if (e->type.test(0x800200))
      {
         if (friendly)
         {
            if (isHostile(unk428, e->team))
               goto pick;
         }
         if (!friendly)
         {
            if (isAllied(unk428, e->team))
            {
pick:
               setTarget(manager->findObject(e->id));
               return;
            }
         }
      }
   }
   setTarget(0);
}

// 0x46fc4c (GUESS 0.2): the second word of an element of the vector at +0x31c is the id
bool Vehicle::sub_46fc4c(int id)
{
   for (TargetEntry *it = list31c.begin(); it != list31c.end(); it++)
      if (id == it->value)
         return true;
   return false;
}

// 0x46fc80 (GUESS 0.2): the index of the element of the vector at +0x31c whose first word is the id, -1 when there is none
int Vehicle::sub_46fc80(int id)
{
   int i = 0;
   TargetEntry *it = list31c.begin();
   for (; i < list31c.size(); i++, it++)
      if (id == it->id)
         return i;
   return -1;
}
