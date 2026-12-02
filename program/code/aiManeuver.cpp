// Reconstruction (Starsiege-only; the AI pilot maneuver file of retail 1.000, draft of the head; the exact runs are swapped as aiManeuver_p1..p9.cpp).
// All names are GUESSES, see aiManeuver_p.h. The class is the "Navigator" that Vehicle+0x2f4 points to (vehicleOrders.h, vehicle_p.h); the brief
// called the file "Redbook" by mistake (no RTTI, no vtable, no Redbook string).
//
// File bounds (evidence). Start 0x425c98 (the Navigator constructor): 0x425a84-0x425c98 is the PlayerManager tail (the deleting destructors of
// its Vector instances, the type descriptors of DNet::Session / SimIdGenerator / ScoreRowInfo ... and the tiny inline virtuals 0x425ba4-0x425c94);
// 0x425450-0x4254e0 are PlayerManager/TaggedClass<GameStatusEvent> virtuals. End: 0x42d8f0 (findInt, a Vector search template instance) is the last
// code; 0x42d8c0/0x42d8e0 are the static constructor/destructor pair of the global Vector at 0x71e474 that 0x42d880 (push) and 0x42d8b8 (clear)
// use, and 0x42d904-0x42d9ec are the event type descriptors/virtuals (LocalNavigationArrivedEvent, LocalNavigationTimedOutEvent; TaggedClass
// block). tank_p1.cpp's head comment puts the Tank file at 0x42dafc and calls 0x42d988-0x42dafc the end block of the previous file (this one).
// So: 0x425c98-0x42dafc (about 32.2 KB), 65 functions. Contents: the goal setters (attack, followObject, moveToObject, moveToPoint, goTo,
// aimAt), the steering helpers (the float code 0x426710-0x42923c), the maneuver state machines (0x42a890-0x42d16c), the event creators
// (LocalNavigationArrivedEvent 0x42923c, TimedOutEvent 0x429e54: inline constructors with TaggedClass vtables) and maneuverName (0x42d078, the
// strings StraightIn/Snipe/Ram/Strafe/Flank/Circle and the Low/Medium/High/Custom/Absolute speed names of 0x42d698).
//
// Written: the goal setters and small helpers listed in aiManeuver_p1..p9 (exact). Not exact: the constructor 0x425c98 (retail keeps the member
// addresses in registers: the original has nested structs with inline constructors; flat memsets here give 88%), 0x4260ec / 0x4261d0 (local
// frame and loop pointer: retail keeps the loop counter in a stack slot), 0x42a4f4 (96.6%: retail loads the speed before the target test),
// 0x42a728 (-S 100%: the switch register). NOT WORKED: everything else (see the report).
#include "aiManeuver_p.h"

// 0x425c98 (the constructor: ten clears)
Navigator::Navigator()
{
   unk100 = 0;
   memset(&vehicle, 0, 0x38);
   memset(&pos44, 0, 0x34);
   memset(&target, 0, 0x28);
   memset(&unkA0, 0, 0x44);
   memset(&unk100, 0, 0x70);
   memset(&maneuver, 0, 0x1c);
   memset(&f170, 0, 0xc);
   memset(&f17c, 0, 0x18);
   memset(&unk194, 0, 4);
   memset(&unk198, 0, 2);
   unk00 = 0;
   unk04 = 0;
   unk194 = true;
   unk195 = true;
   unk196 = true;
   sub_42d834(false);
   unk08 = false;
   unkD4 = 0;
   unkD8.clear();
}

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

// 0x42d834
void Navigator::sub_42d834(bool b)
{
   if ((vehicle == 0 || vehicle->orderFlags.test(0x200)) && b != unk197)
   {
      unk197 = b;
      f17c = 0;
      if (maneuver == 4 && b)
         unkFc = 1.0f;
   }
}

// 0x4294b8
void Navigator::sub_4294b8(int a, bool b)
{
   unkB4 = false;
   unkA8 = unkA4;
   unkA4 = a;
   if (b)
      sub_429e54(0, unkCc + 1);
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

// 0x4260cc (GUESS: clear the steering outputs)
void Navigator::sub_4260cc()
{
   unk04 = 0;
   unk00 = 0;
   unk50 = false;
   unkBC = false;
   unkB0 = 0;
}

// 0x4260ec (GUESS 0.2: finds, among the ground objects of the vehicle's group, the zone spot nearest in y that shares x)
bool Navigator::sub_4260ec(SimGroup *g, ManeuverZone *zone, int *pa, int *pb, int idx)
{
   int a = 0;
   float best = 1e31f;
   Point3F *p = &zone->spot[a];
   Point3F *q = &zone->spot[idx];
   for (int i = 0; i < g->size(); i++)
   {
      SimObject *o = (*g)[i];
      BitSet32 t = o->getType();
      if ((t & 0x200) && o->isRemoved() == false)
      {
         if (q->y < p->y)
         {
            float d;
            if (q->y - p->y <= 0.0f)
               d = -(q->y - p->y);
            else
               d = q->y - p->y;
            if (a != idx && p->x == q->x && d < best)
            {
               *pb = i;
               *pa = a;
               best = d;
            }
         }
         a++;
         p++;
      }
   }
   return pb != 0;
}

// 0x4261d0
void Navigator::sub_4261d0()
{
   SimGroup *g = vehicle->getGroup();
   int b, a;
   if (!sub_4260ec(g, zone98, &a, &b, unk94))
   {
      Point2F t(zone98->spot[unk94].x, zone98->spot[unk94].y - zone98->spot[a].y);
      Point3F pt(t.x, t.y, 0);
      moveToObject((*g)[b], &pt, 0);
      unk9f = true;
   }
   else
   {
      moveToObject(target7c, &zone98->spot[unk94], 0);
      unk9f = false;
   }
}

// 0x4262a4 (as vehicleOrders.h: follow an object, formation maneuver 7)
void Navigator::followObject(SimObject *obj, void *zone, int idx)
{
   BitSet32 t = obj->getType();
   if (!(t & 0x200))
   {
      moveToObject(obj, &((ManeuverZone *)zone)->spot[idx], 0);
      setManeuver(7);
   }
   else
   {
      zone98 = (ManeuverZone *)zone;
      target7c = obj;
      unk94 = idx;
      sub_4261d0();
      setManeuver(7);
   }
}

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
   if (target)
      vehicle->clearNotify(target);
   target = 0;
   unk178 = id;
   unk68 = v;
   unkAc = 4;
   sub_425db4();
}

// 0x426628
void Navigator::sub_426628(int id, Point3F *offset, int x)
{
   moveToObject(vehicle->getManager()->findObject(id), offset, x);
}

// 0x426658 (as vehicleOrders.h)
void Navigator::moveToPoint(Point3F *p, int unk)
{
   if (target)
      vehicle->clearNotify(target);
   target = 0;
   pos44 = *p;
   unk54 = 1;
   unk6c = 0;
   unk70 = 0;
   unk178 = unk;
   unkAc = 1;
   sub_425db4();
}

// 0x4266b4 (as vehicleOrders.h)
void Navigator::goTo(void *spotArg, int speed, int when)
{
   Point3F *spot = (Point3F *)spotArg;
   if (target)
      vehicle->clearNotify(target);
   target = 0;
   pos44 = *spot;
   unk54 = speed;
   unk178 = when;
   unkAc = 1;
   sub_425db4();
}

// 0x429478 (GUESS 0.2: when the last update is old enough, run the next step)
void Navigator::sub_429478()
{
   float now = vehicle->getManager()->getCurrentTime();
   float d = now - unkC4;
   if (d >= 3.0f)
      sub_427d30();
}

// 0x42a4b4 (as vehicle_p.h: told that an object is gone)
void Navigator::sub_42a4b4(SimObject *obj)
{
   if (obj == target)
   {
      target = 0;
      unk00 = 0;
      unk04 = 0;
      sub_4294b8(5, false);
      maneuver = 0;
      unkAc = 0;
      unkA4 = 0;
   }
}

// 0x42a4f4 (GUESS 0.2: apply a navigation command)
void Navigator::sub_42a4f4(NavCommand *c, int unk)
{
   switch (c->kind)
   {
      case 1:
         moveToPoint(&c->pos, 0);
         if (target == 0)
            unk54 = c->v38;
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

// 0x42a728 (run the code of the current maneuver)
void Navigator::sub_42a728(bool first)
{
   switch (maneuver)
   {
      case 1: sub_42af98(first); break;
      case 2: sub_42af78(first); break;
      case 3: sub_42b460(first); break;
      case 4: sub_42c480(first); break;
      case 5: sub_42b700(first); break;
      case 6: sub_42cb64(first); break;
   }
}

// 0x42af78 (maneuver 2, Snipe: GUESS)
void Navigator::sub_42af78(bool first)
{
   unk195 = true;
   unk74 = 5.0f;
   sub_42a890(first, 150.0f, 350.0f);
}

// 0x42b44c
void Navigator::sub_42b44c()
{
   if (unkE8 == 1)
      unkE8 = 2;
}
