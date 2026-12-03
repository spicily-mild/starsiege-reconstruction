// p16b: copy of vehicleOrders_p16.cpp with the real callee names (setWaypoint -> sub_4693b8, via private header vehicleOrders_b.h).
// Reconstruction (partial file p16 of vehicleOrders.cpp, Starsiege-only; vehord3 2026-12-03). Retail 1.000: 0x4aca9c
// Read vehicleOrders.cpp for the file bounds, the evidence and the guessed names; the function here is an exact run.
// Branch order: the else-branches (sound block, groupId change) come second in retail. &Point3F(0, 0, 0) is a temporary (retail builds it
// after loading wp->getId()); `bool single` is a separate local.
#include "code/vehicleOrders_b.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

// 0x4aca9c
void Vehicle::OrderGuard::update(int arg)
{
   vehicle->setTarget(0);
   if (target == 0)
   {
      if (!(vehicle->nav->mode == 5 || (arg != 0 && arg == index)))
      {
         index = GetTickCount();
         vehicle->nav->goTo(&pos, vehicle->orderSpeed, index);
         vehicle->nav->unk194 = true;
         if (!flags.test(1))
            vehicle->playOrderSound(0xe, 2, 1.0f, 2.0f, 0);
         vehicle->sub_4693b8(false, false, Point2F(pos.x, pos.y));
         flags.set(1);
      }
      else
      {
         if (vehicle->nav->mode == 5 && arg == index)
            vehicle->playOrderSound(0x10, 2, 1.0f, 2.0f, 0);
      }
   }
   else
   {
      SimObject *obj = vehicle->getManager()->findObject(target);
      if (obj == 0 || vehicle->getType().test(0x4000))
      {
         groupId = 0;
         index = 0;
         vehicle->removeOrder(this);
      }
      else
      {
         SimObject *wp;
         SimSet *set = dynamic_cast<SimSet *>(obj);
         if (set != 0)
         {
            if (set->size() == 0)
            {
               groupId = 0;
               index = 0;
               vehicle->removeOrder(this);
               return;
            }
            if (set->getId() != groupId)
            {
               if (!flags.test(1))
                  vehicle->playOrderSound(8, 2, 0.67f, 2.0f, 0);
               flags.set(1);
               groupId = set->getId();
               index = vehicle->nearestGroupMember(set);
               if (index == -1)
               {
                  groupId = 0;
                  index = 0;
                  vehicle->removeOrder(this);
                  return;
               }
               wp = (*set)[index];
            }
            else
            {
               if (vehicle->nav->mode == 5)
               {
                  index++;
                  index = index % set->size();
                  wp = (*set)[index];
                  vehicle->playOrderSound(0x10, 1, 1.0f, 2.0f, 0);
               }
               else
                  wp = (*set)[index];
            }
         }
         else
         {
            if (arg != 0 && arg == obj->getId())
            {
               vehicle->playOrderSound(0x10, 1, 1.0f, 2.0f, 0);
               return;
            }
            wp = obj;
         }
         vehicle->nav->moveToObject(wp, &Point3F(0, 0, 0), wp->getId());
         vehicle->nav->setSpeed(vehicle->orderSpeed);
         bool single = set == 0;
         vehicle->nav->unk194 = single;
         vehicle->orderChanged();
      }
   }
}
