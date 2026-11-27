// Reconstruction (partial file p15 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file): retail 0x42a1e0-0x42a30c. GUESS names 0.2.
#include "aiManeuver_p.h"

extern Vector<SimObject *> aiObjList;   // retail 0x71e474 (the file's global Vector, see p11; the list of objects the pilot ignores; GUESS)

// 0x42a1e0 (GUESS 0.2: an object attacked/seen the pilot: switch to mode 1, and after three such events within 4 s (+0xd4 counts them) to mode 7, noting the vehicle's orientation)
void Navigator::sub_42a1e0(SimObject *obj)
{
   if (unkA4 != 0)
   {
      if (!(obj->getType() & 2) && !unk08)
      {
         if (maneuver == 3 && obj == target)
            sub_42b44c();
         else
         {
            BitSet32 t2 = obj->getType();
            if ((t2 & 0x3000) != 0 || unkA4 == 1)
            {
               for (int i = 0; i < aiObjList.size(); i++)
                  if (obj == aiObjList[i])
                     return;
               unkB4 = true;
               unkB6 = true;
               unkA4 = 1;
               float now = vehicle->getManager()->getCurrentTime();
               if (now - unkC8 > 4.0f || unkA4 == 7)
                  unkD4 = 0;
               else
               {
                  unkD4++;
                  if (unkD4 > 2)
                  {
                     unkA4 = 7;
                     unkD8.set((const int *)&vehicle->getTransform().m[1][1]);
                  }
               }
               unkC8 = now;
            }
         }
      }
   }
}
