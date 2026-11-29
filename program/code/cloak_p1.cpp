// Reconstruction (Starsiege-only; run vehsys40f644, 2026-11-29). File name: PLACEHOLDER (GUESS 0.1: the file of the object at Vehicle +0x3ac,
// vehicle_p.h C3ac; the 1.004 class CloakDefinition is its record). PARTIAL file, first part: retail 0x40f734-0x40f84c (3 functions).
// Retail 1.000 file bounds: the file opens at 0x40f640 with the header helper set (swapped, helperSet_40f640.cpp) and ends with its static pair
// 0x40fa90/0x40faa0 (the Vector of 0xc8-byte records at BSS 0x71e044); 0x40fab0 opens the next file (engine, helper A copy). Inside it:
// 0x40f84c (ScopeOwner::getScope, a twin function that is swapped on its own, recon/twins/int/code/ScopeOwner_40f84c.cpp: it is a member of
// this object, `this` = the cloak object, +0x18 = mass) splits the file into this part and cloak_p2.cpp.
// Evidence: Vehicle::setCloaked 0x468690 (vehicleOrders.h / vehicle_p.h) is the callee; callers 0x4686fa (setCloaked), 0x468810, 0x469b51
// (Vehicle tick 0x469938). All names GUESSES (0.1-0.3). Layout: vehsys40f644_p.h.
#include "vehsys40f644_p.h"
#include <stdlib.h>

char C3ac::sub_40f734(float t)                           // 0x40f734 (vehicle_p.h; GUESS 0.2: starts, false when 0.5 s have not passed since the last stop)
{
   // (the overlay is spelled out each time and the failing test returns first: a local pointer moves the `mov edx, eax` before the prologue)
   if (((CloakMem *) this)->rec == 0 || t - ((CloakMem *) this)->lastStop < 0.5f)
      return false;
   ((CloakMem *) this)->armed = true;
   return true;
}

void CloakMem::tick(Vehicle *v, float now)               // 0x40f764 (GUESS 0.2)
{
   if (rec != 0 && armed)
   {
      if (!flag)
         v->setCloaked(false);
      else if (b30)
      {
         if (now > f34)
         {
            b30 = false;
            v->setCloaked(true);
         }
      }
      else if (def != 0)
      {
         float x = def->f1c * scale;
         if (!(x > rec->f0c0))
         {
            int r = rand() % 100;
            if (r > (int) ((x - 1.0f) * f2c) + 100)
               v->setCloaked(false);
         }
      }
   }
}

void C3ac::sub_40f814(bool on, Obj9c8 *o)                // 0x40f814 (vehicle_p.h; GUESS 0.2: registers the cloak with the energy registry, or removes it)
{
   if (on)
   {
      o->add(&((CloakMem *) this)->key, &((CloakMem *) this)->flag, 0.0f, ((ScopeOwner *) this)->getScope((ScopeObj **) o));
      return;
   }
   o->remove(&((CloakMem *) this)->key);
}
