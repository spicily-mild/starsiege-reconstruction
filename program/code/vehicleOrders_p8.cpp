// Reconstruction (partial file p8 of vehicleOrders.cpp, Starsiege-only; vehord1 2026-12-03). Retail 1.000: 0x4abe9c, 0x4abf08, 0x4ac010
// Read vehicleOrders.cpp for the file bounds, the evidence and the guessed names; the functions here are its exact run.
// The `Vehicle *self = this` / `Vehicle *w = v` copies before a push call reproduce retail's lazy copy of `this` (inlined push helper with
// its own parameter register); GroupWalk is a stack object whose members stay in memory like retail's SimSet iterator (guess of the form).
#include "vehicleOrders.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

// 0x4abe9c
static inline void clrBits(BitSet32 *b, int m) { b->clear(m); }   // retail: the flag clear is an inline call through a pointer (ecx)

bool Vehicle::applyOrderAttack(const IssueOrderEvent *ev)
{
   unsigned t = ev->targetId;   // unsigned compare reproduces retail's operand order (cmp ecx, ebx)
   if (t == (unsigned) id)
      return false;
   clrBits(&orderFlags, ORD_HoldPosition);
   clrBits(&orderFlags, ORD_HoldFire);
   Vehicle *self = this;
   self->pushAttack(ev->targetId);
   return true;
}

// 0x4abf08
bool Vehicle::applyOrderGuard(const IssueOrderEvent *ev)
{
   if (ev->param == 0)
   {
      Vehicle *self = this;
      self->pushGuard(ev->targetId, Point3F(0, 0, 0));
   }
   else
   {
      const Point3F *pos = (const Point3F *) ev->param;
      Vehicle *self = this;
      self->pushGuard(ev->targetId, *pos);
   }
   return true;
}

// 0x4ac010
bool Vehicle::applyOrderFormation(const IssueOrderEvent *ev)
{
   if (ev->playSound)
      playOrderSound(10, 2, 1.0f, 2.0f, 0);
   if (!orderFlags.test(ORD_MakeLeader))
   {
      if (ev->param != 0)
         return true;
      Vehicle *self = this;
      self->pushFormation(formationLeader, formationA, formationB);
      return true;
   }
   int slot = 1;
   for (SimSetIterator it(group); *it; ++it)
   {
      Vehicle *v = dynamic_cast<Vehicle *>(*it);
      if (v && (v->getType() & 0x200) && id != v->id)
      {
         Vehicle *w = v;
         w->pushFormation(ev->targetId, (int) ev->param, slot);
         slot++;
      }
   }
   return true;
}
