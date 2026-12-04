// Reconstruction (DRAFT, GUESS name Vehicle::placeAtDropPointCaller, retail 1.000 0x46cdc0, 768 B; the one caller of placeAtDropPoint 0x487df0).
// Builds an identity transform, asks the drop point group (object 0x202 of the manager) for the transform of the drop point the vehicle's index
// (+0x42c) names (an index of -2: a named one, or a group chosen by name), corrects the height by the ground height below, and posts a
// SimObjectTransformEvent (0x405) with the result to itself. Not matched: the first branch (index -2) is a stand-in.
#include "code/vehicle_vm_p.h"
#include "staticShape_p.h"
#include <string.h>
#include <console.h>
#include "navigation.h"

bool placeAtDropPoint(Vehicle *obj, SimSet *group, SimManager *mgr);   // 0x487df0 (stand-in first parameter type; navigation.cpp names it NavDropTarget *)

void Vehicle::placeAtDropPointCaller()
{
   TMat3F tm;
   tm.identity();
   if (unk42c == -2)
   {
      SimSet *g = dynamic_cast<SimSet *>(manager->findObject(0x202));
      if (g && placeAtDropPoint(this, g, manager))
         return;
   }
   else
   {
      SimSet *g = dynamic_cast<SimSet *>(manager->findObject(0x202));
      if (g && g->size())
      {
         const char *name = Console->getVariable("$Client::DropPointName");
         SimObject *o = 0;
         if (*name)
            o = dynamic_cast<SimObject *>(manager->findObject(name));
         if (!o)
            o = (*g)[unk42c % g->size()];
         SimObjectTransformQuery q;
         if (o->processQuery(&q))
            tm = q.tmat;
      }
   }
   SimObjectTransformEvent ev(tm);
   processEvent(&ev);
}
