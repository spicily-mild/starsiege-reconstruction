// Reconstruction (partial file p20 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file): retail 0x4260ec-0x4262a4. GUESS names 0.2.
// Read aiManeuver.cpp for the file bounds and the evidence.
// Evidence: 0x4261d0 pushes (unk94, &local, &local) after (g, zone98) in edx/ecx: the stack parameters of 0x4260ec are idx, pi, pa in retail order.
#include "aiManeuver_p.h"

// 0x4260ec (GUESS 0.2: among the ground objects of the vehicle's group (type 0x200, not removed), find the zone spot nearest in y
// above spot idx that shares x; *pi = group index, *pa = spot index)
bool Navigator::sub_4260ec(SimGroup *g, ManeuverZone *zone, int idx, int *pi, int *pa)
{
   int a = 0;
   float best = 1e31f;
   float *q = &zone->spot[idx].y;
   float *p = &zone->spot[a].y;
   for (int i = 0; i < g->size(); i++)
   {
      SimObject *o = (*g)[i];
      BitSet32 t = o->getType();
      if ((t & 0x200) && o->isRemoved() == false)
      {
         if (*q < *p)
         {
            float d = (*q - *p > 0.0f) ? *q - *p : -(*q - *p);
            if (a != idx && p[-1] == q[-1] && d < best)
            {
               *pi = i;
               *pa = a;
               best = d;
            }
         }
         a++;
         p += 3;
      }
   }
   return pi != 0;
}

// 0x4261d0 (GUESS 0.2)
void Navigator::sub_4261d0()
{
   SimGroup *g = vehicle->getGroup();
   int b, a;
   if (sub_4260ec(g, zone98, unk94, &b, &a))
   {
      moveToObject(target7c, &zone98->spot[unk94], 0);
      unk9f = false;
   }
   else
   {
      float x = zone98->spot[unk94].x;
      float y = zone98->spot[unk94].y - zone98->spot[a].y;
      Point3F pt;
      pt.x = x;
      pt.y = y;
      pt.z = 0;
      moveToObject((*g)[b], &pt, 0);
      unk9f = true;
   }
}
