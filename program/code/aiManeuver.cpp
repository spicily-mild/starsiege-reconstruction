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
// (The two lines above are the state of 2026-11-27; the code below is that first draft, superseded by the parts. Current state:)
//
// FILE IN RETAIL ADDRESS ORDER (lead, 2026-12-02, AI file close; [in] = in the relink, [draft] = written, not swapped, figure = strict try_func;
// `python3 -I scripts/range_state.py 0x425c98 0x42dafc` gives the byte totals): the parts ARE the source, no merged copy is kept.
//   0x425c98 constructor p30 | 0x425db4 p1 | 0x425f7c p31 | 0x4260cc p2 | 0x4260ec p20 | 0x4262a4 p3 | 0x426310 p26 | 0x42659c p4
//   | 0x426710 p13 | 0x42686c p16                                                        [in]
//   0x426ca4  turn toward the heading          aiManeuver_p17.cpp  [draft] 94.0% (Vehicle::def loaded twice in retail)
//   0x426e54  sub_426e54                       aiManeuver_p29.cpp  [draft] 98.3%
//   0x4270b8  avoid-mode-2 turn step           aiManeuver_p35.cpp  [draft] 99.7%
//   0x42752c p36                                                                         [in]
//   0x427948  probe-ray hit test               aiManeuver_p37.cpp  [draft] 93.7% (-S 99.6%: parameter registers)
//   0x427ca0 p21 | 0x427d30 p38                                                         [in]
//   0x427fb8  path-meet prediction             aiManeuver_p39.cpp  [draft] 88.7%
//   0x428668  hit/out ray step                 aiManeuver_p41.cpp  [draft] 97.3%
//   0x428d34 p40 | 0x42923c p32 (ArrivedEvent creator) | 0x429478 p5                    [in]
//   0x4294e8  follow-an-object step            aiManeuver_p42.cpp  [draft] 95.0%
//   0x429e54  per-tick step (TimedOutEvent)    aiManeuver_p33.cpp  [draft] functional (C117)
//   0x42a018 p22 | 0x42a0f4 p23 | 0x42a1e0 p15 | 0x42a30c p27 | 0x42a4b4 p6 | 0x42a4f4 p19 | 0x42a574 p28 | 0x42a728 p18 (maneuver switch)  [in]
//   0x42a890  range step (lo, hi)              aiManeuver_p46.cpp  [draft] 97.2% (C117)
//   0x42af78 p7 (Snipe)                                                                  [in]
//   0x42af98  StraightIn step                  aiManeuver_p44.cpp  [draft] functional (C117)
//   0x42b44c p8 | 0x42b460 p34                                                          [in]
//   0x42b700  Flank step                       aiManeuver_p48.cpp  [draft] 78.3% (-S 99.3%: case 4 pointer spill, 4-byte frame shift)
//   0x42c480 p47                                                                         [in]
//   0x42cb64  Circle step                      aiManeuver_p45.cpp  [draft] functional (C117)
//   0x42d078 p50 (maneuverName, speed names) | 0x42d800 p10 | 0x42d834 p9 | 0x42d880 p49 (ignore list, statics, findInt)  [in]
//   0x42d904-0x42da08  TimedOutEvent type descriptor, destructor and inline virtuals: never written, they come with p33 (blockers.csv)
//   0x42da08 helperSet_42da08.cpp                                                        [in]
//   Superseded drafts kept for their notes: aiManeuver_p11.cpp, aiManeuver_p12.cpp (both inside p49).
#include "aiManeuver_p.h"

// 0x425c98 (the constructor): EXACT since 2026-12-02 and moved to aiManeuver_p30.cpp (ten member structs, one memset each; the flat
// form that stood here, ten memsets of member addresses with literal sizes after `unk100 = 0`, gave 88%).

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

// 0x42d834
void Navigator::sub_42d834(bool b)
{
   if ((self.vehicle == 0 || self.vehicle->orderFlags.test(0x200)) && b != fl194.unk197)
   {
      fl194.unk197 = b;
      st17c.f17c = 0;
      if (man.maneuver == 4 && b)
         man.unkFc = 1.0f;
   }
}

// 0x4294b8
void Navigator::sub_4294b8(int a, bool b)
{
   avoid.unkB4 = false;
   avoid.unkA8 = avoid.unkA4;
   avoid.unkA4 = a;
   if (b)
      sub_429e54(0, avoid.unkCc + 1);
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

// 0x4260cc (GUESS: clear the steering outputs)
void Navigator::sub_4260cc()
{
   unk04 = 0;
   unk00 = 0;
   goal.unk50 = false;
   avoid.unkBC = false;
   avoid.unkB0 = 0;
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
   SimGroup *g = self.vehicle->getGroup();
   int b, a;
   if (!sub_4260ec(g, tgt.zone98, &a, &b, tgt.unk94))
   {
      Point2F t(tgt.zone98->spot[tgt.unk94].x, tgt.zone98->spot[tgt.unk94].y - tgt.zone98->spot[a].y);
      Point3F pt(t.x, t.y, 0);
      moveToObject((*g)[b], &pt, 0);
      tgt.unk9f = true;
   }
   else
   {
      moveToObject(tgt.target7c, &tgt.zone98->spot[tgt.unk94], 0);
      tgt.unk9f = false;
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
      tgt.zone98 = (ManeuverZone *)zone;
      tgt.target7c = obj;
      tgt.unk94 = idx;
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

// 0x429478 (GUESS 0.2: when the last update is old enough, run the next step)
void Navigator::sub_429478()
{
   float now = self.vehicle->getManager()->getCurrentTime();
   float d = now - avoid.unkC4;
   if (d >= 3.0f)
      sub_427d30();
}

// 0x42a4b4 (as vehicle_p.h: told that an object is gone)
void Navigator::sub_42a4b4(SimObject *obj)
{
   if (obj == tgt.target)
   {
      tgt.target = 0;
      unk00 = 0;
      unk04 = 0;
      sub_4294b8(5, false);
      man.maneuver = 0;
      avoid.unkAc = 0;
      avoid.unkA4 = 0;
   }
}

// 0x42a4f4 (GUESS 0.2: apply a navigation command)
void Navigator::sub_42a4f4(NavCommand *c, int unk)
{
   switch (c->kind)
   {
      case 1:
         moveToPoint(&c->pos, 0);
         if (tgt.target == 0)
            goal.unk54 = c->v38;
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
   switch (man.maneuver)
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
   fl194.unk195 = true;
   goal.unk74 = 5.0f;
   sub_42a890(first, 150.0f, 350.0f);
}

// 0x42b44c
void Navigator::sub_42b44c()
{
   if (man.unkE8 == 1)
      man.unkE8 = 2;
}
