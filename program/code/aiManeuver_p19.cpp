// Reconstruction (partial file p19 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file): retail 0x42a4f4. GUESS name 0.2.
// Read aiManeuver.cpp for the file bounds and the evidence.
#include "aiManeuver_p.h"

// 0x42a4f4 (GUESS 0.2: apply a navigation command)
void Navigator::sub_42a4f4(NavCommand *c)
{
   switch (c->kind)
   {
      case 1:
         moveToPoint(&c->pos, 0);
         {
            int s = c->v38;
            if (tgt.target == 0)
               goal.unk54 = s;
         }
         break;
      case 2:
         moveToObject(c->obj, &c->pos, 0);
         setManeuver(7);
         break;
      case 3:
         attack(c->obj, 0, *(float *)&c->v30, *(float *)&c->v34);
         setManeuver(c->maneuver);
         break;
      case 4:
         sub_4265e4(0, *(float *)&c->v30);
         break;
   }
}
