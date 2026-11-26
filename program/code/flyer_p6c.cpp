// Reconstruction (partial file; retail 1.000 0x44006c-0x4400a0: the event hook that feeds the tracker). Names are GUESSES (see flyer_p.h).
#include "flyer_p.h"

// the event this hook reads (GUESS 0.2 layout from 0x44006c: the kind at +0x20, a vector at +0x24, an object at +0x3c)
struct FlyerTrackEvent { char pad00[0x20]; int kind; Point3F v24; char pad30[0x3c - 0x30]; SimObject *obj3c; };

// 0x44006c
bool Flyer::sub_44006c(const SimEvent *ev)
{
   const FlyerTrackEvent *e = (const FlyerTrackEvent *)ev;
   switch (e->kind)
   {
   case 1:
      notifyCE4.sub_43fc88(0, &e->v24);
      break;
   case 2:
   case 3:
   case 4:
      notifyCE4.sub_43fc88(e->obj3c, &e->v24);
      break;
   }
   return true;
}
