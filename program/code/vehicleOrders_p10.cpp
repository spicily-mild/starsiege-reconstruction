// Reconstruction (partial file p10 of vehicleOrders.cpp, Starsiege-only; vehord1 2026-12-03). Retail 1.000: 0x4ac80c
// Read vehicleOrders.cpp for the file bounds, the evidence and the guessed names; the functions here are its exact run.
// The `Vehicle *self = this` / `Vehicle *w = v` copies before a push call reproduce retail's lazy copy of `this` (inlined push helper with
// its own parameter register); GroupWalk is a stack object whose members stay in memory like retail's SimSet iterator (guess of the form).
#include "vehicleOrders.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

// 0x4ac80c (GUESS 0.3)
static inline void eraseOrder(Order **it, Vector<Order *> *v)   // retail: the erase is an inline call taking the vector as a parameter
{
   v->erase(it);
}

void Vehicle::removeOrder(Order *o)
{
   for (Order **it = orders.begin(); it != orders.end(); it++)
   {
      if (*it == o)
      {
         delete o;
         eraseOrder(it, &orders);
         return;
      }
   }
}
