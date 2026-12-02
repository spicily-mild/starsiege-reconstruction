// Reconstruction (partial file p15 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file): retail 0x42a1e0-0x42a30c (SAME-SHAPE by strict
// try_func.py since 2026-12-02; before that 67.5%). GUESS names 0.2.
// What decided it (lead, 2026-12-02): (1) the file's global list 0x71e474 is a VectorPtr<SimObject *> (its size and element are loaded into a
// register before each compare and the index is `shl 2 / add [array]`, the form SimSet's list gives in 0x4260ec; a Vector<SimObject *> gives an
// induction pointer and `cmp reg,[mem]`). It is the list the console command `localNavIgnoreObject(%object);` fills (HercPlugin, retail
// 0x4a8bb0: the found object's pointer goes to 0x42d880; error text `ERROR --- localNavIgnoreObject: "%s" not found`), and
// `localNavIgnoreEverything(%object, t/f); causes %object to ignore all obsticles` (0x4a8d99/0x4a8dab) writes this class's byte +8 (unk08) and
// pushes the object too. So obj here is an obstacle, the list holds what local navigation ignores, and "local navigation" is the developers'
// word for this class's job (also in the RTTI names LocalNavigationArrivedEvent / LocalNavigationTimedOutEvent).
// (2) the second type test reads getType()'s by-value BitSet32 without a named local (`mov ebx,[eax] / test bh,0x30`). (3) the direction
// kept at +0xd8 is row 1 of the vehicle's transform (TMat3F +0x10..+0x18) read through RMat3F::getRow; the draft read from +0x14.
// (4) the window is 5.0f seconds (0x40a00000), not 4.
#include "aiManeuver_p.h"

extern VectorPtr<SimObject *> aiObjList;   // retail 0x71e474 (the objects local navigation ignores: console command localNavIgnoreObject; name GUESS 0.3)

// 0x42a1e0 (GUESS 0.3: the vehicle met an obstacle `obj` (callers: Tank 0x4322b8, Herc 0x4a2752): unless it is the Ram target or on the ignore
// list, switch to avoidance mode 1, and after three such events less than 5 s apart (+0xd4 counts them) to mode 7, noting the vehicle's
// forward direction)
void Navigator::sub_42a1e0(SimObject *obj)
{
   if (avoid.unkA4 != 0)
   {
      if (!(obj->getType() & 2) && !unk08)
      {
         if (man.maneuver == 3 && obj == tgt.target)
            sub_42b44c();
         else
         {
            if ((obj->getType() & 0x3000) != 0 || avoid.unkA4 == 1)
            {
               for (int i = 0; i < aiObjList.size(); i++)
                  if (obj == aiObjList[i])
                     return;
               avoid.unkB4 = true;
               avoid.unkB6 = true;
               avoid.unkA4 = 1;
               float now = self.vehicle->getManager()->getCurrentTime();
               if (now - avoid.unkC8 > 5.0f || avoid.unkA4 == 7)
                  avoid.unkD4 = 0;
               else
               {
                  avoid.unkD4++;
                  if (avoid.unkD4 > 2)
                  {
                     avoid.unkA4 = 7;
                     self.vehicle->getTransform().getRow(1, &avoid.unkD8);   // unkD8 is a Point3F in truth (the header's Int3c stand-in: the cast makes no code)
                  }
               }
               avoid.unkC8 = now;
            }
         }
      }
   }
}
