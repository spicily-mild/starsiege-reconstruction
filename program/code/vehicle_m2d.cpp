// Reconstruction (part d of the Vehicle file A between 0x4701c4 and 0x4728fc, Starsiege-only; retail 1.000 0x471390-0x471520: the line of sight along the eye direction (sub_471390); matcher veh7). A copy of the functions of vehicle_m2.cpp (draft, which holds the
// evidence and the other functions of the range). All names are GUESSES, see vehicle_p.h, vehicle_m.h and vehicle_m2.h.
#include "vehicle_m2.h"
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

// 0x471390 (GUESS 0.3): looks along the eye direction (2000 units, first with the mask 0x12002 and mode 3, then mode 2) and makes the first object of the class bit 0x10000 that the line hits
// the target of the vehicle (none when there is no such object)
void Vehicle::sub_471390()
{
   SimContainer *root = (SimContainer *)manager->findObject(7);
   SimContainerQuery query;
   query.id = getId();
   query.type = -1;
   query.mask = 0x12002;
   TMat3F eye;
   getEyeTransform(&eye);
   query.box.fMin = eye.p;
   m_mul(Point3F(0, 2000.0f, 0), eye, &query.box.fMax);
   SimCollisionInfo info;
   if (root->findLOS(query, &info, 3))
   {
      BitSet32 t = info.object->getType();
      if (t & 0x10000)
      {
         setTarget(info.object);
         return;
      }
   }
   query.box.fMin = eye.p;
   m_mul(Point3F(0, 2000.0f, 0), eye, &query.box.fMax);
   if (root->findLOS(query, &info, 2))
   {
      BitSet32 t = info.object->getType();
      if (t & 0x10000)
      {
         setTarget(info.object);
         return;
      }
   }
   setTarget(0);
}
