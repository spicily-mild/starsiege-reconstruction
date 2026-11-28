// Reconstruction (partial file p1 of vehicleOrders.cpp, Starsiege-only). Retail 1.000 from 0x4abbe0: 0x4abbe0, 0x4abc20, 0x4abc30, 0x4abc90, 0x4abca8
// Read vehicleOrders.cpp for the file bounds, the evidence and the guessed names; the functions here are its exact run.
#include "vehicleOrders.h"
#include "simGame.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

// 0x4abbe0 (GUESS 0.3)
void Vehicle::onHostArrived()
{
   if (SimGame::get()->getManager(SimGame::SERVER) == manager && isFlagged())
      updateTopOrder(0);
}

// 0x4abc20 (GUESS 0.2)
bool Vehicle::onNavigationStopped(const SimEvent *ev)
{
   nav->sub_42a4f4((NavCommand *)ev);
   return true;
}

// 0x4abc30
bool Vehicle::onLocalNavigationArrived(const VehicleNavEvent *ev)
{
   char buf[12];
   itoa(id, idString, 10);
   itoa(ev->waypoint, buf, 10);
   executeVehicleScript(this, 3, (char **)scriptName, idString, buf);
   updateTopOrder(ev->waypoint);
   orderChanged();
   return true;
}

// 0x4abc90
bool Vehicle::onLocalNavigationTimedOut(const VehicleNavEvent *ev)
{
   updateTopOrder(0);
   orderChanged();
   return true;
}

// 0x4abca8
bool Vehicle::onIssueOrderEvent(const IssueOrderEvent *ev)
{
   if (getType() & 0x4000)
      return false;
   if (ev->playSound && ev->order != ORD_Acknowledge && (ev->order != ORD_Attack || ev->timeBits() != 0))
      playOrderSound(2, 4, 0.2f, 0, 0);
   switch (ev->order)
   {
      case ORD_Clear:           return applyOrderClear(ev);
      case ORD_Attack:          return applyOrderAttack(ev);
      case ORD_Guard:           return applyOrderGuard(ev);
      case ORD_Formation:       return applyOrderFormation(ev);
      case ORD_Speed:           return applyOrderSpeed(ev);
      case ORD_Rotation:        return applyOrderRotation(ev);
      case ORD_Retreat:         return applyOrderRetreat(ev);
      case ORD_MakeLeader:      return applyOrderMakeLeader(ev);
      case ORD_HoldFire:        return applyOrderHoldFire(ev);
      case ORD_HoldPosition:    return applyOrderHoldPosition(ev);
      case ORD_Cloak:           return applyOrderCloak(ev);
      case ORD_UseActiveRadar:  return applyOrderUseActiveRadar(ev);
      case ORD_ShutDown:        return applyOrderShutDown(ev);
      case ORD_ZigZag:          return applyOrderZigZag(ev);
      case ORD_Acknowledge:     return applyOrderAcknowledge(ev);
   }
   return false;
}
