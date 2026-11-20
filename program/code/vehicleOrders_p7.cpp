// Reconstruction (partial file p7 of vehicleOrders.cpp, Starsiege-only). Retail 1.000 from 0x4ac1d4: 0x4ac1d4
// Read vehicleOrders.cpp for the file bounds, the evidence and the guessed names; the functions here are its exact run.
#include "vehicleOrders.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

// 0x4ac1d4
bool Vehicle::applyOrderSpeed(const IssueOrderEvent *ev)
{
   orderSpeed = ev->speed;
   nav->setSpeed(orderSpeed);
   return true;
}
