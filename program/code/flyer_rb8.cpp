// Reconstruction (partial file of the Flyer, Starsiege-only; retail 1.000 0x438f94-0x43901c: sub_438f94, sub_438fb0, onPreLoad). Names are GUESSES (see flyer_rb.h).
#include "code/flyer_rb.h"
#include "simPreLoadManager.h"

// 0x438f94 (processQuery case 0x401): bring the vehicle up to date, then the base answers
bool Flyer::sub_438f94(SimQuery *q)
{
   stepIfDue();
   return Vehicle::processQuery(q);
}

// the Flyer vehicle definition names two shapes at +0x188 and +0x1a8 (retail 0x438fcc passes their addresses to preLoadTSShape); vehicle_p.h's VehicleDef
// has aimRate/slotsTail there (the tank/herc reading): HEADER REQUEST, until then this overlay (GUESS 0.3 names)
struct FlyerDefShapes { char pad[0x188]; char shape188[0x20]; char shape1a8[0x20]; };

// 0x438fb0 (GUESS 0.2)
void Flyer::sub_438fb0(Point3F *out)
{
   *out = xform.p;
}

// 0x438fcc (vtable slot 19): the base preloads its shapes, then the two of the definition
void Flyer::onPreLoad(SimPreLoadManager *plm)
{
   Vehicle::onPreLoad(plm);
   FlyerDefShapes *d = (FlyerDefShapes *) def;
   if (d)
   {
      if (d->shape188[0])
         plm->preLoadTSShape(d->shape188, 0);
      if (d->shape1a8[0])
         plm->preLoadTSShape(d->shape1a8, 0);
   }
}
