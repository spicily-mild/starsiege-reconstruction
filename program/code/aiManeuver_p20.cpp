// Reconstruction (partial file p20 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file): retail 0x4260ec-0x4262a4 (both functions
// SAME-SHAPE by strict try_func.py since 2026-12-02; before that 50.5% and 62.9%). GUESS names 0.2.
// Read aiManeuver.cpp for the file bounds and the evidence.
// Evidence: 0x4261d0 pushes (unk94, &local, &local) after (g, zone98) in edx/ecx: the stack parameters of 0x4260ec are idx, pi, pa in retail order.
// What decided 0x4260ec (lead, 2026-12-02): retail's two pointers (ebx stepping by 12 next to `inc [a]`, ecx fixed, both at +0x24 with the
// x read at -4) are the compiler's own induction pointer and hoisted address of an INDEXED source, `zone->spot[a].y` and `zone->spot[idx].y`;
// a hand-written pointer pair gave 50.5%. The type test reads the by-value BitSet32 of getType() through its int conversion
// (`mov edx,[tmp] / test dh,2`); a named BitSet32 local tests the stack byte. `!o->isRemoved()`, not `== false`.
// What decided 0x4261d0: retail pushes the last argument (0) before it reads the spot, so the point is a temporary built inside the call
// (Point3F's inline constructor with by-value floats gives the two extra stack temporaries), not three assignments to a named local.
#include "aiManeuver_p.h"

// 0x4260ec (GUESS 0.2: among the ground objects of the vehicle's group (type 0x200, not removed), find the zone spot nearest in y
// above spot idx that shares x; *pi = group index, *pa = spot index)
bool Navigator::sub_4260ec(SimGroup *g, ManeuverZone *zone, int idx, int *pi, int *pa)
{
   int a = 0;
   float best = 1e31f;
   for (int i = 0; i < g->size(); i++)
   {
      SimObject *o = (*g)[i];
      if ((o->getType() & 0x200) && !o->isRemoved())
      {
         if (zone->spot[idx].y < zone->spot[a].y)
         {
            float d = (zone->spot[idx].y - zone->spot[a].y > 0.0f) ? zone->spot[idx].y - zone->spot[a].y : -(zone->spot[idx].y - zone->spot[a].y);
            if (a != idx && zone->spot[a].x == zone->spot[idx].x && d < best)
            {
               *pi = i;
               *pa = a;
               best = d;
            }
         }
         a++;
      }
   }
   return pi != 0;
}

// 0x4261d0 (GUESS 0.2: with a spot found, move relative to the group member it names, offset (spot.x, spot.y - found spot's y, 0),
// and set unk9f; else move relative to target7c at the zone's spot unk94)
void Navigator::sub_4261d0()
{
   SimGroup *g = self.vehicle->getGroup();
   int b, a;
   if (sub_4260ec(g, tgt.zone98, tgt.unk94, &b, &a))
   {
      moveToObject(tgt.target7c, &tgt.zone98->spot[tgt.unk94], 0);
      tgt.unk9f = false;
   }
   else
   {
      moveToObject((*g)[b], &Point3F(tgt.zone98->spot[tgt.unk94].x, tgt.zone98->spot[tgt.unk94].y - tgt.zone98->spot[a].y, 0), 0);
      tgt.unk9f = true;
   }
}
