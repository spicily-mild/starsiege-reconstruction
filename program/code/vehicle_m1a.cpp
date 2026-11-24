// Reconstruction (part a of the Vehicle file A between 0x4728fc and 0x475220, Starsiege-only; retail 1.000 0x473b44-0x473f88: sub_473b44, a part of the vehicle is destroyed; matcher veh6).
// A copy of the function of vehicle_m1.cpp (draft, which holds the evidence and the other functions of the range). All names are GUESSES, see vehicle_p.h and vehicle_m.h.
#include "vehicle_m.h"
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


// 0x473b44 (GUESS name 0.3): part number `part` of the vehicle was destroyed (ev: the damage event that did it, or 0)
void Vehicle::sub_473b44(int part, SimDamageEvent *ev)
{
   if (mode == 0 && def->f180 != 0)
   {
      if (unk660 <= part && unk660 + unk664 > part)
      {
         if (unk67c[part - unk660])
         {
            sub_472724(1);
            collisionMask = 0x3002;
            lVelocity.set(0, 0, 0);
            unk500 = 0;
            unk680 = part;
            if (ev && ev->collisionInfo)
            {
               hitMomentum() = ev->mv;
               CollisionSurfaceList &sl = ev->collisionInfo->surfaces;
               m_mul(sl[0].position, sl.tWorld, &hitPos());
               hitPos() -= xform.p;
            }
            else
            {
               hitMomentum().set(0, 0, 0);
               hitPos().set(0, 0, 0);
            }
            if (unk680 == unk660)
            {
               SimDamageEvent dev;
               dev.origin = id;
               dev.damageType = 2;
               if (obj9c8.ref)
               {
                  dev.damageValue = ((Obj9c8Target *)obj9c8.ref)->f0c0;
                  ssRadiusDamage(&getTransform().p, Point3F(0, 0, 0), ssDamageTable, obj594->getShape().fRadius * 2.0f, coefficient.mass * 0.125f, &dev, id, manager);
               }
            }
         }
         else
         {
            sub_47233c(part);
            Point3F pos;
            sub_471f70(part, &pos, 0);
            Point3F out;
            if (ev && ev->collisionInfo)
            {
               CollisionSurfaceList &sl = ev->collisionInfo->surfaces;
               m_mul(sl[0].position, sl.tWorld, &out);
               out -= pos;
            }
            else
               out.set(0, 0, 0);
            SimSet *clients = (SimSet *)manager->findObject(0x24);
            for (int i = 0; i < clients->size(); i++)
            {
               Net::GhostManager *gm = (Net::GhostManager *)(*clients)[i];
               int index = gm->getGhostIndex(this);
               if (index != -1)
               {
                  ESDestroyEvent *e = new ESDestroyEvent;
                  e->flags |= 0x11;
                  e->part = part;
                  e->v24 = out;
                  if (ev)
                     e->v30 = ev->mv;
                  else
                     e->v30.set(0, 0, 0);
                  e->address.set(index, gm->getOwner()->getId());
                  manager->postCurrentEvent(e);
               }
            }
         }
      }
   }
}
