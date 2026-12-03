// Reconstruction (partial file x1 of the HudMapView file, Starsiege-only; retail 1.000 0x50d2b8-0x50d31c: icon sort comparator, GUESS 0.2).
// Orders two HudMapIcon pointers by a rank taken from flags (+4): bit 0x80000 -> 0, bit 0x1000 -> 1, else 2.
#include "hudBase_p.h"

namespace SimGui
{

// 0x50d2b8 (GUESS 0.2)
int __cdecl hudMapIconCompare(const HudMapIcon *a, const HudMapIcon *b)
{
   unsigned fa = a->flags;
   unsigned fb = b->flags;
   if (fa == fb)
      return 0;
   int ra = 2;
   if (fa & 0x1000)
      ra = 1;
   if (fa & 0x80000)
      ra = 0;
   int rb = 2;
   if (fb & 0x1000)
      rb = 1;
   if (fb & 0x80000)
      rb = 0;
   if (ra > rb)
      return 1;
   if (ra < rb)
      return -1;
   return 0;
}

}
