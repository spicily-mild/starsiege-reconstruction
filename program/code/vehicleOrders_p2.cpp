// Reconstruction (partial file p2 of vehicleOrders.cpp, Starsiege-only). Retail 1.000 from 0x4abe70: 0x4abe70
// Read vehicleOrders.cpp for the file bounds, the evidence and the guessed names; the functions here are its exact run.
#include "vehicleOrders.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

// 0x4abe70
bool Vehicle::applyOrderClear(const IssueOrderEvent *ev)
{
   orders.clear();
   setTarget(0);
   nav->clear();
   orderChanged();
   return true;
}
