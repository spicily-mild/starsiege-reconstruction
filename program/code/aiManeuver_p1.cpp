// Reconstruction (partial file p1 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file). Retail 1.000 0x425db4-0x425f7c: exact run of 0x425db4, 0x425e7c, 0x425eb0.
// Read aiManeuver.cpp for the file bounds, the evidence and the guessed names.
#include "aiManeuver_p.h"

// 0x425db4 (GUESS: start a new goal: clears the working state)
void Navigator::sub_425db4()
{
   unk04 = 0;
   unk00 = 0;
   unk50 = false;
   unkA8 = 0;
   unkBC = false;
   unkB0 = 0;
   unkB6 = false;
   maneuver = 0;
   unk9c = false;
   unk9f = false;
   unk90 = 0;
   sub_42d834(false);
   unk74 = 20.0f;
   unk198 = false;
   unk199 = false;
   unk168 = 999.0f;
   unk16c = 999.0f;
   if (unkA4 == 4 || unkA4 == 0 || unkA4 == 5)
   {
      unkB8 = 1;
      sub_4294b8(1, false);
   }
   if (vehicle->flag20d && unk54 != 3)
      unk54 = 2;
}

// 0x425e7c
void Navigator::clear()
{
   target = 0;
   unk00 = 0;
   unk04 = 0;
   sub_4294b8(5, false);
   maneuver = 0;
   unkAc = 0;
}

// 0x425eb0 (GUESS 0.3: attack an object for a time range; the retail code registers the delete notification twice)
void Navigator::attack(SimObject *obj, int id, float unk, float range)
{
   if (obj->isRemoved() == false)
   {
      if (target)
         vehicle->clearNotify(target);
      target = obj;
      unk9e = ((target->getType()) & 0x200000) != 0;
      vehicle->deleteNotify(target);
      unk6c = range;
      unk70 = vehicle->getManager()->getCurrentTime() + range;
      vehicle->deleteNotify(target);
      unk8c = unk;
      unk54 = 3;
      unk178 = id;
      unkAc = 3;
      sub_425db4();
      setManeuver(1);
      unk194 = true;
   }
}
