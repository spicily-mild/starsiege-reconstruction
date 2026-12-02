// Reconstruction (partial file p1 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file). Retail 1.000 0x425db4-0x425f7c: exact run of 0x425db4, 0x425e7c, 0x425eb0.
// Read aiManeuver.cpp for the file bounds, the evidence and the guessed names.
#include "aiManeuver_p.h"

// 0x425db4 (GUESS: start a new goal: clears the working state)
void Navigator::sub_425db4()
{
   unk04 = 0;
   unk00 = 0;
   goal.unk50 = false;
   avoid.unkA8 = 0;
   avoid.unkBC = false;
   avoid.unkB0 = 0;
   avoid.unkB6 = false;
   man.maneuver = 0;
   tgt.unk9c = false;
   tgt.unk9f = false;
   tgt.unk90 = 0;
   sub_42d834(false);
   goal.unk74 = 20.0f;
   fl198.unk198 = false;
   fl198.unk199 = false;
   st100.unk168 = 999.0f;
   st100.unk16c = 999.0f;
   if (avoid.unkA4 == 4 || avoid.unkA4 == 0 || avoid.unkA4 == 5)
   {
      avoid.unkB8 = 1;
      sub_4294b8(1, false);
   }
   if (self.vehicle->flag20d && goal.unk54 != 3)
      goal.unk54 = 2;
}

// 0x425e7c
void Navigator::clear()
{
   tgt.target = 0;
   unk00 = 0;
   unk04 = 0;
   sub_4294b8(5, false);
   man.maneuver = 0;
   avoid.unkAc = 0;
}

// 0x425eb0 (GUESS 0.3: attack an object for a time range; the retail code registers the delete notification twice)
void Navigator::attack(SimObject *obj, int id, float unk, float range)
{
   if (obj->isRemoved() == false)
   {
      if (tgt.target)
         self.vehicle->clearNotify(tgt.target);
      tgt.target = obj;
      tgt.unk9e = ((tgt.target->getType()) & 0x200000) != 0;
      self.vehicle->deleteNotify(tgt.target);
      goal.unk6c = range;
      goal.unk70 = self.vehicle->getManager()->getCurrentTime() + range;
      self.vehicle->deleteNotify(tgt.target);
      tgt.unk8c = unk;
      goal.unk54 = 3;
      st170.unk178 = id;
      avoid.unkAc = 3;
      sub_425db4();
      setManeuver(1);
      fl194.unk194 = true;
   }
}
