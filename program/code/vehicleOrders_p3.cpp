// Reconstruction (partial file p3 of vehicleOrders.cpp, Starsiege-only). Retail 1.000 from 0x4ac4f4: 0x4ac4f4, 0x4ac578, 0x4ac5a8, 0x4ac5f0, 0x4ac650, 0x4ac710, 0x4ac740, 0x4ac760, 0x4ac798
// Read vehicleOrders.cpp for the file bounds, the evidence and the guessed names; the functions here are its exact run.
#include "vehicleOrders.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

// 0x4ac4f4
bool Vehicle::applyOrderHoldFire(const IssueOrderEvent *ev)
{
   if (ev->playSound)
   {
      if (ev->param != 0)
         playOrderSound(0x11, 1, 1.0f, 2.0f, 0);
      else
         playOrderSound(0x12, 2, 1.0f, 2.0f, 0);
   }
   orderFlags.set(ORD_HoldFire, ev->param != 0);
   return true;
}

// 0x4ac578
bool Vehicle::applyOrderHoldPosition(const IssueOrderEvent *ev)
{
   orderFlags.set(ORD_HoldPosition, ev->param != 0);
   return true;
}

// 0x4ac5a8
bool Vehicle::applyOrderCloak(const IssueOrderEvent *ev)
{
   orderFlags.set(ORD_Cloak, ev->param != 0);
   setCloaked(ev->param != 0);
   return true;
}

// 0x4ac5f0
bool Vehicle::applyOrderUseActiveRadar(const IssueOrderEvent *ev)
{
   orderFlags.set(ORD_UseActiveRadar, ev->param != 0);
   flags5d4.set(0x800, ev->param != 0);
   return true;
}

// 0x4ac650
bool Vehicle::applyOrderShutDown(const IssueOrderEvent *ev)
{
   if (ev->playSound)
   {
      if (ev->param != 0)
         playOrderSound(0x14, 1, 1.0f, 2.0f, 0);
      else
         playOrderSound(0x15, 1, 0.67f, 2.0f, 0);
   }
   orderFlags.set(ORD_ShutDown, ev->param != 0);
   flags5d4.set(0x10, ev->param != 0);
   setPowered(ev->param == 0);
   return true;
}

// 0x4ac710
bool Vehicle::applyOrderZigZag(const IssueOrderEvent *ev)
{
   orderFlags.set(ORD_ZigZag, ev->param != 0);
   return true;
}

// 0x4ac740
bool Vehicle::applyOrderAcknowledge(const IssueOrderEvent *ev)
{
   playOrderSound(2, 4, 1.0f, 1.0f, 0);
   return true;
}

// 0x4ac760
void Vehicle::pushOrder(Order *o)
{
   if (!orderLock)
   {
      orderLock = true;
      o->vehicle = this;
      if (o->accept())
         o->update(0);
      orderLock = false;
   }
}

// 0x4ac798
void Vehicle::popOrder()
{
   if (orders.size())
   {
      delete orders.last();
      orders.decrement();
   }
   if (orders.size())
   {
      bool saved = orderLock;
      orderLock = true;
      orders.last()->update(0);
      orderLock = saved;
   }
}
