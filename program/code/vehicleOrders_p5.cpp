// Reconstruction (partial file p5 of vehicleOrders.cpp, Starsiege-only). Retail 1.000 from 0x4ad1e0: 0x4ad1e0
// Read vehicleOrders.cpp for the file bounds, the evidence and the guessed names; the functions here are its exact run.
#include "vehicleOrders.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

// 0x4ad1e0 (GUESS 0.2: next member after `start` (wrapping) that has type bit 0x10000; -1 when there is none)
int Vehicle::nextLiveMember(SimSet *set, int start)
{
   int i = (start + 1) % set->size();
   while (i != start)
   {
      if ((*set)[i]->getType().test(0x10000))
         return i;
      i = (i + 1) % set->size();
   }
   return -1;
}
