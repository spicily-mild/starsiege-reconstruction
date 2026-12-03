// Reconstruction (partial file p9 of vehicleOrders.cpp, Starsiege-only; vehord1 2026-12-03). Retail 1.000: 0x4ac1f4, 0x4ac290, 0x4ac3bc
// Read vehicleOrders.cpp for the file bounds, the evidence and the guessed names; the functions here are its exact run.
// The `Vehicle *self = this` / `Vehicle *w = v` copies before a push call reproduce retail's lazy copy of `this` (inlined push helper with
// its own parameter register); GroupWalk is a stack object whose members stay in memory like retail's SimSet iterator (guess of the form).
#include "vehicleOrders.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

// 0x4ac1f4
bool Vehicle::applyOrderRetreat(const IssueOrderEvent *ev)
{
   if (ev->playSound)
      playOrderSound(12, 2, 1.0f, 2.0f, 0);
   Vehicle *self = this;
   self->pushRetreat(ev->targetId, (const Point3F *) ev->param);
   return true;
}

// 0x4ac290
bool Vehicle::applyOrderRotation(const IssueOrderEvent *ev)
{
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

// 0x4ac3bc
struct GroupWalk
{
   SimGroup *g;
   SimObject **it;
   GroupWalk(SimGroup *grp) : g(grp), it(grp->begin()) {}
   SimObject *cur() { return it == g->end() ? (SimObject *) 0 : *it; }
   SimObject *next() { SimObject **e = g->end(); ++it; return it == e ? (SimObject *) 0 : *it; }
};

bool Vehicle::applyOrderMakeLeader(const IssueOrderEvent *ev)
{
   for (GroupWalk w(group); w.cur() != 0; w.next())
   {
      Vehicle *v = dynamic_cast<Vehicle *>(w.cur());
      if (v)
         v->orderFlags.clear(ORD_MakeLeader);
   }
   group->reOrder(this, group->front());
   orderFlags.set(ORD_MakeLeader, ev->param != 0);
   if (ev->param)
   {
      itoa(id, idString, 10);
      executeVehicleScript(this, 2, (char **)&scriptName[4], idString);
   }
   return true;
}
