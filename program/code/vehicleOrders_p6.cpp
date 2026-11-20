// Reconstruction (partial file p6 of vehicleOrders.cpp, Starsiege-only). Retail 1.000 from 0x4ad648: 0x4ad648, 0x4ad684, 0x4ad7a0
// Read vehicleOrders.cpp for the file bounds, the evidence and the guessed names; the functions here are its exact run.
#include "vehicleOrders.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

// 0x4ad648
void Vehicle::updateTopOrder(int unused)
{
   if (orders.size())
   {
      orderLock = true;
      orders.last()->update(unused);
      orderLock = false;
   }
}

// 0x4ad684 (GUESS 0.3: the first group member that can lead and is not the leader gets the leader order)
void Vehicle::promoteLeader()
{
   if (orderFlags.test(ORD_MakeLeader) && group->size() != 0)
   {
      for (SimSetIterator it(group); *it; ++it)
      {
         Vehicle *v = (Vehicle *) *it;
         if ((v->getType() & 0x200) && !v->orderFlags.test(ORD_MakeLeader))
         {
            IssueOrderEvent ev;
            ev.order = ORD_MakeLeader;
            ev.param = (void *) 1;
            v->applyOrderMakeLeader(&ev);
            return;
         }
      }
   }
}

// 0x4ad7a0 (GUESS 0.3)
bool Vehicle::isFleeing()
{
   return unk7f0 > 0.6 || (orders.size() && orders.last()->type == ORD_Retreat);
}

Vector<ManeuverZone> zoneTable;
