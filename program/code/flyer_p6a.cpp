// Reconstruction (partial file; retail 1.000 0x43ff3c-0x440008: the tracker object embedded at Flyer +0xce4). Names are GUESSES (see flyer_p.h).
#include "flyer_p.h"

// the event this hook reads (GUESS 0.2 layout from 0x44006c: the kind at +0x20, a vector at +0x24, an object at +0x3c)
struct FlyerTrackEvent { char pad00[0x20]; int kind; Point3F v24; char pad30[0x3c - 0x30]; SimObject *obj3c; };

// 0x43ff3c
void FlyerTrack::sub_43ff3c()
{
   mode30 = 1;
   state2c = 0;
}

// 0x43ff4c
void FlyerTrack::sub_43ff4c()
{
   setRefA(0);
   setRefB(0);
   setRefC(0);
   mode30 = 2;
   state2c = 0;
}

// 0x43ff78
void FlyerTrack::setRefB(SimObject *o)
{
   if (o != refB)
   {
      if (refB)
         owner->clearNotify(refB);
      if (o)
         owner->deleteNotify(o);
      refB = o;
   }
}

// 0x43ffa8
void FlyerTrack::setRefC(SimObject *o)
{
   if (o != refC)
   {
      if (refC)
         owner->clearNotify(refC);
      if (o)
         owner->deleteNotify(o);
      refC = o;
   }
}

// 0x43ffd8
void FlyerTrack::setRefA(SimObject *o)
{
   if (o != refA)
   {
      if (refA)
         owner->clearNotify(refA);
      if (o)
         owner->deleteNotify(o);
      refA = o;
   }
}

