// Reconstruction (partial file of the Flyer; retail 1.000 0x43fc88-0x43ff3c: two members of the tracker object at Flyer +0xce4). Names are GUESSES (see flyer_rc.h).
#include "code/flyer_rc.h"

// 0x43fc88 (GUESS 0.1: aim the tracker: o is a movable thing, a collideable thing or a group; a group with one member stands for that member)
void FlyerTrack::sub_43fc88(SimObject *o, const Point3F *p)
{
   if (refC)
      flag3d = 0;
   setRefA(0);
   setRefB(0);
   setRefC(0);
   SimMovement *mov = 0;
   SimCollideable *col = 0;
   SimSet *grp = 0;
   if (o)
      mov = dynamic_cast<SimMovement *>(o);
   if (o && !mov)
      col = dynamic_cast<SimCollideable *>(o);
   if (o && !mov && !col)
      grp = dynamic_cast<SimSet *>(o);
   if (grp && grp->size() == 1)
      sub_43fc88(*grp->begin(), p);
   else
   {
      mode30 = 0;
      state2c = 0;
      pos14 = pos20 = *p;
      setRefC(grp);
      setRefB(mov);
      if (grp)
      {
         flag3d = 1;
         sub_43fe00();
      }
      else
      {
         setRefA(o);
         if (!mov && col)
            pos14 += col->getTransform().p;
      }
   }
}

// 0x43fe00 (GUESS 0.1: step to the next member of the group (the first one after the last), look at it)
void FlyerTrack::sub_43fe00()
{
   if (refC && refC->begin() != refC->end())
   {
      SimObject *next;
      if (!refA)
         next = *refC->begin();
      else
      {
         SimSet::iterator it = refC->find(refC->begin(), refC->end(), refA);
         ++it;
         if (it != refC->end())
            next = *it;
         else
            next = *refC->begin();
      }
      setRefA(next);
      SimMovement *mov = 0;
      SimCollideable *col = 0;
      if (next)
         mov = dynamic_cast<SimMovement *>(next);
      if (next && !mov)
         col = dynamic_cast<SimCollideable *>(next);
      mode30 = 0;
      state2c = 0;
      pos14 = pos20;
      setRefB(mov);
      if (!mov && col)
         pos14 += col->getTransform().p;
   }
}
