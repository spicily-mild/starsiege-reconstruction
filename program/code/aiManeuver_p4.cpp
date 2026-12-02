// Reconstruction (partial file p4 of aiManeuver.cpp, Starsiege-only AI pilot maneuver file). Retail 1.000 0x42659c-0x426710: exact run of 0x42659c, 0x4265e4, 0x426628, 0x426658, 0x4266b4.
// Read aiManeuver.cpp for the file bounds, the evidence and the guessed names.
#include "aiManeuver_p.h"

// 0x42659c (as vehicleOrders.h: ask the object for its transform, aim at its heading plus v)
void Navigator::aimAt(SimObject *obj, int a, float v)
{
   SimObjectTransformQuery q;
   if (obj->processQuery(&q))
      sub_4265e4(a, tmatHeading(&q.tmat) + v);
}

// 0x4265e4
void Navigator::sub_4265e4(int id, float v)
{
   if (tgt.target)
      self.vehicle->clearNotify(tgt.target);
   tgt.target = 0;
   st170.unk178 = id;
   goal.unk68 = v;
   avoid.unkAc = 4;
   sub_425db4();
}

// 0x426628
void Navigator::sub_426628(int id, Point3F *offset, int x)
{
   moveToObject(self.vehicle->getManager()->findObject(id), offset, x);
}

// 0x426658 (as vehicleOrders.h)
void Navigator::moveToPoint(Point3F *p, int unk)
{
   if (tgt.target)
      self.vehicle->clearNotify(tgt.target);
   tgt.target = 0;
   goal.pos44 = *p;
   goal.unk54 = 1;
   goal.unk6c = 0;
   goal.unk70 = 0;
   st170.unk178 = unk;
   avoid.unkAc = 1;
   sub_425db4();
}

// 0x4266b4 (as vehicleOrders.h)
void Navigator::goTo(void *spotArg, int speed, int when)
{
   Point3F *spot = (Point3F *)spotArg;
   if (tgt.target)
      self.vehicle->clearNotify(tgt.target);
   tgt.target = 0;
   goal.pos44 = *spot;
   goal.unk54 = speed;
   st170.unk178 = when;
   avoid.unkAc = 1;
   sub_425db4();
}
