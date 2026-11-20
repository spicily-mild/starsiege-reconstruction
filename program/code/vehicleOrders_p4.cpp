// Reconstruction (partial file p4 of vehicleOrders.cpp, Starsiege-only). Retail 1.000 from 0x4ac884: 0x4ac884, 0x4ac8b4, 0x4ac984, 0x4ac9b4, 0x4aca6c
// Read vehicleOrders.cpp for the file bounds, the evidence and the guessed names; the functions here are its exact run.
#include "vehicleOrders.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

// 0x4ac884
bool Vehicle::OrderFormation::accept()
{
   Order *self = this;
   vehicle->orders.push_back(self);
   return true;
}

// 0x4ac8b4
void Vehicle::OrderFormation::update(int arg)
{
   vehicle->formationA = a;
   vehicle->formationB = b;
   vehicle->formationLeader = target;
   vehicle->setTarget(0);
   SimObject *obj = vehicle->getManager()->findObject(target);
   if (target == 0 || (obj != 0 && !obj->getType().test(0x10000)))
      obj = 0;
   if (target == 0 || obj == 0 || vehicle->getType().test(0x4000))
   {
      vehicle->popOrder();
      return;
   }
   vehicle->nav->followObject(obj, &zoneTable[a], b);
   vehicle->nav->setManeuver(7);
   vehicle->orderChanged();
}

// 0x4ac984 (GUESS 0.1: an order class that nothing constructs)
bool Vehicle::OrderSwing::accept()
{
   Order *self = this;
   vehicle->orders.push_back(self);
   return true;
}

// 0x4ac9b4
void Vehicle::OrderSwing::update(int arg)
{
   vehicle->setTarget(0);
   SimObject *obj = vehicle->getManager()->findObject(target);
   if (target == 0 || (obj != 0 && !obj->getType().test(0x10000)))
      obj = 0;
   if (target == 0 || obj == 0 || vehicle->getType().test(0x4000))
   {
      vehicle->popOrder();
      return;
   }
   vehicle->nav->aimAt(obj, 0, zoneTable[(int) zone].value[slot]);
   vehicle->popOrder();
}

// 0x4aca6c
bool Vehicle::OrderGuard::accept()
{
   Order *self = this;
   vehicle->orders.push_back(self);
   return true;
}
