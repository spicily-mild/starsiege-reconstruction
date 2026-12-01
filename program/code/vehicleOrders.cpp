// Reconstruction (Starsiege-only; no Tribes file). Retail 1.000 0x4abbe0-0x4ad8a8: the order code of Vehicle (a Vehicle method
// file of the 1999 source, whose other parts lie elsewhere: Vehicle's vtable functions are at 0x4679ec-0x481388). Bounds: 0x4abbe0
// is the first function that only this file calls (called once, from Vehicle 0x468078); 0x4ad7ec/0x4ad7fc are the static
// constructor and destructor of the global vector at 0x7208f0 (a file-end pair); 0x4ad80c-0x4ad8a8 are the type descriptors of
// Vehicle::OrderFormation and Vehicle::OrderGuard (code-segment data); 0x4ad8a8 begins the DropPod file. All names GUESSES.
// Order enum, class layouts and evidence: vehicleOrders.h.
// Status (matcher5): exact functions are cut into vehicleOrders_p1,p2,p3,p4,p6,p7 (tools_orders/split.py regenerates them from this
// file; p5 = nextLiveMember is exact but dead: ILINK32 drops an unreferenced object, so it is not swapped). Not exact, stop rule
// reached: applyOrderAttack/Guard/Formation/Retreat/Rotation (retail copies `this` lazily: the 1999 push helpers are inlined with their
// own parameter registers; only register numbers differ in Retreat), applyOrderMakeLeader (retail keeps group and iterator in stack
// slots: an iterator object passed by reference), removeOrder, OrderGuard::update, OrderAttack::accept/update, aiUpdateManeuver (retail
// loads nav into edx / unk78 into ecx), nearestGroupMember (functional since 2026-12-01: C54 form, frame slot only), OrderRetreat::accept/update.
#include "vehicleOrders.h"
#include "simGame.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

// 0x4abbe0 (GUESS 0.3)
void Vehicle::onHostArrived()
{
   if (SimGame::get()->getManager(SimGame::SERVER) == manager && isFlagged())
      updateTopOrder(0);
}

// 0x4abc20 (GUESS 0.2)
bool Vehicle::onNavigationStopped(const SimEvent *ev)
{
   nav->sub_42a4f4((NavCommand *)ev);
   return true;
}

// 0x4abc30
bool Vehicle::onLocalNavigationArrived(const VehicleNavEvent *ev)
{
   char buf[12];
   itoa(id, idString, 10);
   itoa(ev->waypoint, buf, 10);
   executeVehicleScript(this, 3, (char **)scriptName, idString, buf);
   updateTopOrder(ev->waypoint);
   orderChanged();
   return true;
}

// 0x4abc90
bool Vehicle::onLocalNavigationTimedOut(const VehicleNavEvent *ev)
{
   updateTopOrder(0);
   orderChanged();
   return true;
}

// 0x4abca8
bool Vehicle::onIssueOrderEvent(const IssueOrderEvent *ev)
{
   if (getType() & 0x4000)
      return false;
   if (ev->playSound && ev->order != ORD_Acknowledge && (ev->order != ORD_Attack || ev->timeBits() != 0))
      playOrderSound(2, 4, 0.2f, 0, 0);
   switch (ev->order)
   {
      case ORD_Clear:           return applyOrderClear(ev);
      case ORD_Attack:          return applyOrderAttack(ev);
      case ORD_Guard:           return applyOrderGuard(ev);
      case ORD_Formation:       return applyOrderFormation(ev);
      case ORD_Speed:           return applyOrderSpeed(ev);
      case ORD_Rotation:        return applyOrderRotation(ev);
      case ORD_Retreat:         return applyOrderRetreat(ev);
      case ORD_MakeLeader:      return applyOrderMakeLeader(ev);
      case ORD_HoldFire:        return applyOrderHoldFire(ev);
      case ORD_HoldPosition:    return applyOrderHoldPosition(ev);
      case ORD_Cloak:           return applyOrderCloak(ev);
      case ORD_UseActiveRadar:  return applyOrderUseActiveRadar(ev);
      case ORD_ShutDown:        return applyOrderShutDown(ev);
      case ORD_ZigZag:          return applyOrderZigZag(ev);
      case ORD_Acknowledge:     return applyOrderAcknowledge(ev);
   }
   return false;
}

// 0x4abe70
bool Vehicle::applyOrderClear(const IssueOrderEvent *ev)
{
   orders.clear();
   setTarget(0);
   nav->clear();
   orderChanged();
   return true;
}

// 0x4abe9c
bool Vehicle::applyOrderAttack(const IssueOrderEvent *ev)
{
   if (ev->targetId == id)
      return false;
   orderFlags.clear(ORD_HoldPosition);
   orderFlags.clear(ORD_HoldFire);
   pushAttack(ev->targetId);
   return true;
}

// 0x4abf08
bool Vehicle::applyOrderGuard(const IssueOrderEvent *ev)
{
   if (ev->param == 0)
      pushGuard(ev->targetId, Point3F(0, 0, 0));
   else
      pushGuard(ev->targetId, *(const Point3F *) ev->param);
   return true;
}

// 0x4ac010
bool Vehicle::applyOrderFormation(const IssueOrderEvent *ev)
{
   if (ev->playSound)
      playOrderSound(10, 2, 1.0f, 2.0f, 0);
   if (!orderFlags.test(ORD_MakeLeader))
   {
      if (ev->param == 0)
      {
         pushFormation(formationLeader, formationA, formationB);
         return true;
      }
      return true;
   }
   int slot = 1;
   for (SimSetIterator it(group); *it; ++it)
   {
      Vehicle *v = dynamic_cast<Vehicle *>(*it);
      if (v && (v->getType() & 0x200) && id != v->id)
      {
         v->pushFormation(ev->targetId, (int) ev->param, slot);
         slot++;
      }
   }
   return true;
}

// 0x4ac1d4
bool Vehicle::applyOrderSpeed(const IssueOrderEvent *ev)
{
   orderSpeed = ev->speed;
   nav->setSpeed(orderSpeed);
   return true;
}

// 0x4ac1f4
bool Vehicle::applyOrderRetreat(const IssueOrderEvent *ev)
{
   if (ev->playSound)
      playOrderSound(12, 2, 1.0f, 2.0f, 0);
   pushRetreat(ev->targetId, (const Point3F *) ev->param);
   return true;
}

// 0x4ac290
bool Vehicle::applyOrderRotation(const IssueOrderEvent *ev)
{
   int slot = 1;
   for (SimSetIterator it(group); *it; ++it)
   {
      Vehicle *v = dynamic_cast<Vehicle *>(*it);
      if (v && (v->getType() & 0x200) && id != v->id)
      {
         v->pushFormation(ev->targetId, (int) ev->param, slot);
         slot++;
      }
   }
   return true;
}

// 0x4ac3bc
bool Vehicle::applyOrderMakeLeader(const IssueOrderEvent *ev)
{
   SimGroup *g = group;
   for (SimSet::iterator it = g->begin(); (it == g->end() ? (SimObject *) 0 : *it) != 0; ++it)
   {
      Vehicle *v = dynamic_cast<Vehicle *>(it == g->end() ? (SimObject *) 0 : *it);
      if (v)
         v->orderFlags.clear(ORD_MakeLeader);
   }
   group->reOrder(this, group->front());
   orderFlags.set(ORD_MakeLeader, ev->param != 0);
   if (ev->param)
   {
      itoa(id, idString, 10);
      executeVehicleScript(this, 2, (char **)&scriptName[4], idString);
   }
   return true;
}

// 0x4ac4f4
bool Vehicle::applyOrderHoldFire(const IssueOrderEvent *ev)
{
   if (ev->playSound)
   {
      if (ev->param != 0)
         playOrderSound(0x11, 1, 1.0f, 2.0f, 0);
      else
         playOrderSound(0x12, 2, 1.0f, 2.0f, 0);
   }
   orderFlags.set(ORD_HoldFire, ev->param != 0);
   return true;
}

// 0x4ac578
bool Vehicle::applyOrderHoldPosition(const IssueOrderEvent *ev)
{
   orderFlags.set(ORD_HoldPosition, ev->param != 0);
   return true;
}

// 0x4ac5a8
bool Vehicle::applyOrderCloak(const IssueOrderEvent *ev)
{
   orderFlags.set(ORD_Cloak, ev->param != 0);
   setCloaked(ev->param != 0);
   return true;
}

// 0x4ac5f0
bool Vehicle::applyOrderUseActiveRadar(const IssueOrderEvent *ev)
{
   orderFlags.set(ORD_UseActiveRadar, ev->param != 0);
   flags5d4.set(0x800, ev->param != 0);
   return true;
}

// 0x4ac650
bool Vehicle::applyOrderShutDown(const IssueOrderEvent *ev)
{
   if (ev->playSound)
   {
      if (ev->param != 0)
         playOrderSound(0x14, 1, 1.0f, 2.0f, 0);
      else
         playOrderSound(0x15, 1, 0.67f, 2.0f, 0);
   }
   orderFlags.set(ORD_ShutDown, ev->param != 0);
   flags5d4.set(0x10, ev->param != 0);
   setPowered(ev->param == 0);
   return true;
}

// 0x4ac710
bool Vehicle::applyOrderZigZag(const IssueOrderEvent *ev)
{
   orderFlags.set(ORD_ZigZag, ev->param != 0);
   return true;
}

// 0x4ac740
bool Vehicle::applyOrderAcknowledge(const IssueOrderEvent *ev)
{
   playOrderSound(2, 4, 1.0f, 1.0f, 0);
   return true;
}

// 0x4ac760
void Vehicle::pushOrder(Order *o)
{
   if (!orderLock)
   {
      orderLock = true;
      o->vehicle = this;
      if (o->accept())
         o->update(0);
      orderLock = false;
   }
}

// 0x4ac798
void Vehicle::popOrder()
{
   if (orders.size())
   {
      delete orders.last();
      orders.decrement();
   }
   if (orders.size())
   {
      bool saved = orderLock;
      orderLock = true;
      orders.last()->update(0);
      orderLock = saved;
   }
}

// 0x4ac80c (GUESS 0.3)
void Vehicle::removeOrder(Order *o)
{
   for (Vector<Order *>::iterator it = orders.begin(); it != orders.end(); ++it)
   {
      if (*it == o)
      {
         delete o;
         orders.erase(it);
         return;
      }
   }
}

// 0x4ac884
bool Vehicle::OrderFormation::accept()
{
   Order *self = this;
   vehicle->orders.push_back(self);
   return true;
}

// 0x4ac8b4
void Vehicle::OrderFormation::update(int arg)
{
   vehicle->formationA = a;
   vehicle->formationB = b;
   vehicle->formationLeader = target;
   vehicle->setTarget(0);
   SimObject *obj = vehicle->getManager()->findObject(target);
   if (target == 0 || (obj != 0 && !obj->getType().test(0x10000)))
      obj = 0;
   if (target == 0 || obj == 0 || vehicle->getType().test(0x4000))
   {
      vehicle->popOrder();
      return;
   }
   vehicle->nav->followObject(obj, &zoneTable[a], b);
   vehicle->nav->setManeuver(7);
   vehicle->orderChanged();
}

// 0x4ac984 (GUESS 0.1: an order class that nothing constructs)
bool Vehicle::OrderSwing::accept()
{
   Order *self = this;
   vehicle->orders.push_back(self);
   return true;
}

// 0x4ac9b4
void Vehicle::OrderSwing::update(int arg)
{
   vehicle->setTarget(0);
   SimObject *obj = vehicle->getManager()->findObject(target);
   if (target == 0 || (obj != 0 && !obj->getType().test(0x10000)))
      obj = 0;
   if (target == 0 || obj == 0 || vehicle->getType().test(0x4000))
   {
      vehicle->popOrder();
      return;
   }
   vehicle->nav->aimAt(obj, 0, zoneTable[(int) zone].value[slot]);
   vehicle->popOrder();
}

// 0x4aca6c
bool Vehicle::OrderGuard::accept()
{
   Order *self = this;
   vehicle->orders.push_back(self);
   return true;
}

// 0x4aca9c
void Vehicle::OrderGuard::update(int arg)
{
   vehicle->setTarget(0);
   if (target == 0)
   {
      if (vehicle->nav->mode == 5 || (arg != 0 && arg == index))
      {
         if (vehicle->nav->mode == 5 && arg == index)
            vehicle->playOrderSound(0x10, 2, 1.0f, 2.0f, 0);
      }
      else
      {
         index = GetTickCount();
         vehicle->nav->goTo(&pos, vehicle->orderSpeed, index);
         vehicle->nav->unk194 = true;
         if (!flags.test(1))
            vehicle->playOrderSound(0xe, 2, 1.0f, 2.0f, 0);
         vehicle->setWaypoint(0, 0, Point2F(pos.x, pos.y));
         flags.set(1);
      }
   }
   else
   {
      SimObject *obj = vehicle->getManager()->findObject(target);
      if (obj == 0 || vehicle->getType().test(0x4000))
      {
         groupId = 0;
         index = 0;
         vehicle->removeOrder(this);
      }
      else
      {
         SimObject *wp;
         SimSet *set = dynamic_cast<SimSet *>(obj);
         if (set == 0)
         {
            if (arg != 0 && arg == obj->getId())
            {
               vehicle->playOrderSound(0x10, 1, 1.0f, 2.0f, 0);
               return;
            }
            wp = obj;
         }
         else
         {
            if (set->size() == 0)
            {
               groupId = 0;
               index = 0;
               vehicle->removeOrder(this);
               return;
            }
            if (set->getId() == groupId)
            {
               if (vehicle->nav->mode == 5)
               {
                  index++;
                  index = index % set->size();
                  wp = (*set)[index];
                  vehicle->playOrderSound(0x10, 1, 1.0f, 2.0f, 0);
               }
               else
                  wp = (*set)[index];
            }
            else
            {
               if (!flags.test(1))
                  vehicle->playOrderSound(8, 2, 0.67f, 2.0f, 0);
               flags.set(1);
               groupId = set->getId();
               index = vehicle->nearestGroupMember(set);
               if (index == -1)
               {
                  groupId = 0;
                  index = 0;
                  vehicle->removeOrder(this);
                  return;
               }
               wp = (*set)[index];
            }
         }
         Point3F zero(0, 0, 0);
         vehicle->nav->moveToObject(wp, &zero, wp->getId());
         vehicle->nav->setSpeed(vehicle->orderSpeed);
         vehicle->nav->unk194 = (set == 0);
         vehicle->orderChanged();
      }
   }
}

// 0x4acd9c
bool Vehicle::OrderAttack::accept()
{
   for (Vector<Order *>::iterator it = vehicle->orders.begin(); it != vehicle->orders.end(); ++it)
   {
      Order *o = *it;
      if (o->type == ORD_Attack &&
          (o->target == target ||
           (target == 0 && vehicle->attackTarget != 0 && o->target == vehicle->attackTarget->getId())))
      {
         delete o;
         vehicle->orders.erase(it);
         break;
      }
   }
   Order *self = this;
   vehicle->orders.push_back(self);
   return true;
}

// 0x4ace84 (name GUESS 0.6, 2026-11-30: the 1999 method is "process": build 0249 prints "Attack::process %s:%i, form %i, slot %i, angle %f" in slot 1 of Vehicle::OrderAttack, 0x49af10; scripts/prerelease_names.py. Was update; the rename in vehicleOrders.h is a headers request)
void Vehicle::OrderAttack::update(int arg)
{
   SimObject *obj = vehicle->getManager()->findObject(target);
   if (target == 0 || (obj != 0 && !obj->getType().test(0x10000)))
      obj = 0;
   vehicle->setTarget(obj);
   if (target == 0 || obj == 0 || vehicle->getType().test(0x4000) ||
       (vehicle->def->unk110 && vehicle->getSpeedFraction() == 0.0f))
   {
      vehicle->popOrder();
      return;
   }
   int idx = 0;
   int zoneSlot = vehicle->getZoneClass();
   char name[8];
   sprintf(name, "Att%i", zoneClassOf(obj));
   for (int i = 0; i < zoneTable.size(); i++)
      if (strcmp(name, zoneTable[i].name) == 0)
         idx = i;
   if (idx == 0)
      zoneSlot = 0;
   Point3F pt = zoneTable[idx].spot[zoneSlot];
   float ang = 0;
   if (pt.x != 0 || pt.y != 0)
      ang = atan2(pt.y, pt.x);
   if (vehicle->getId() != arg || ang != unk18)
   {
      unk18 = ang;
      vehicle->nav->attack(obj, vehicle->getId(), 120.0f, unk18);
   }
   vehicle->aiUpdateManeuver();
}

// 0x4ad060 (name GUESS 0.4, 2026-11-30: build 0249 0x49b0fc, called from OrderAttack slot 1 and placed after it as here, prints "ManeuverEvaluation %s:%i, maneuver %s"; was aiUpdateManeuver)
void Vehicle::aiUpdateManeuver()
{
   if (attackTarget != 0 && attackTarget->getType().test(0x10000))
   {
      Navigator *n = nav;
      if (n->unk78 != 0)
      {
         int m = chooseManeuver();
         if (m != nav->maneuver)
         {
            nav->setManeuver(m);
            orderChanged();
         }
         sub8d8.update();
      }
   }
}

// 0x4ad0c8 (GUESS 0.3: the member of a group nearest to this vehicle; -1 when none answers)
int Vehicle::nearestGroupMember(SimSet *set)
{
   int best = -1;
   int i = 0;
   float bestDist = 1000000.0f;
   for (SimSetIterator it(set); *it; ++it)
   {
      PositionQuery q;
      q.type = 0x401;
      if ((*it)->processQuery(&q))
      {
         // 2026-12-01 lead: the used compound assignment (BORLAND_QUIRKS C54) gives retail's fst + fstp st(0) per component
         // and its size (278 B). Left (functional, stop rule; six spellings): retail's frame is 0xc larger (one unused Point3F
         // slot above d) and it loads len into edx before best = i. Tried: Point3F(q.pos) temp, d; d = q.pos, Point3F(p) copy
         // (frame right, +28 B), d(q.pos), (q.pos - p).len(), d = q.pos - p.
         Point3F d = q.pos;
         float len = (d -= getTransform().p).len();
         if (bestDist > len)
         {
            best = i;
            bestDist = len;
         }
      }
      i++;
   }
   return best;
}

// 0x4ad1e0 (GUESS 0.2: next member after `start` (wrapping) that has type bit 0x10000; -1 when there is none)
int Vehicle::nextLiveMember(SimSet *set, int start)
{
   int i = (start + 1) % set->size();
   while (i != start)
   {
      if ((*set)[i]->getType().test(0x10000))
         return i;
      i = (i + 1) % set->size();
   }
   return -1;
}

// 0x4ad238
bool Vehicle::OrderRetreat::accept()
{
   for (Vector<Order *>::iterator it = vehicle->orders.begin(); it != vehicle->orders.end(); ++it)
   {
      if ((*it)->type == ORD_Retreat && (*it)->target == 0)
      {
         delete *it;
         vehicle->orders.erase(it);
         break;
      }
   }
   Order *self = this;
   vehicle->orders.push_back(self);
   return true;
}

// 0x4ad2ec
void Vehicle::OrderRetreat::update(int arg)
{
   if (vehicle->attackTarget)
      unk10 = vehicle->attackTarget->getId();
   vehicle->setTarget(0);
   SimObject *obj = vehicle->getManager()->findObject(target);
   if (obj == 0 || vehicle->getType().test(0x4000))
   {
      groupId = 0;
      index = 0;
      vehicle->removeOrder(this);
      return;
   }
   if (obj != 0 && target != 0)
   {
      SimSet *set = dynamic_cast<SimSet *>(obj);
      if (set->size() == 0)
      {
         groupId = 0;
         index = 0;
         vehicle->removeOrder(this);
         return;
      }
      SimObject *wp;
      if (set->getId() == groupId)
      {
         if (vehicle->nav->mode == 5)
         {
            index++;
            index = index % set->size();
            wp = (*set)[index];
         }
         else
            wp = (*set)[index];
      }
      else
      {
         groupId = set->getId();
         index = vehicle->nearestGroupMember(set);
         if (index == -1)
         {
            groupId = 0;
            index = 0;
            vehicle->removeOrder(this);
            return;
         }
         wp = (*set)[index];
      }
      vehicle->nav->moveToObject(wp, &pos, 0);
      vehicle->nav->setSpeed(2);
      vehicle->orderChanged();
   }
   if (obj == 0 || target == 0 || vehicle->getType().test(0x4000))
   {
      if (unk10 == 0)
      {
         float x = globalRandom.getInt() * 2.3283064e-10f;
         float y = globalRandom.getInt() * 2.3283064e-10f;
         float z = globalRandom.getInt() * 2.3283064e-10f;
         pos = Point3F(x, y, z);
      }
      else
      {
         SimObject *o2 = vehicle->getManager()->findObject(unk10);
         if (o2 == 0 || !o2->getType().test(0x10000))
         {
            vehicle->orders.decrement();
            delete this;
            return;
         }
         pos = vehicle->getTransform().p;
         pos -= ((Vehicle *) o2)->getTransform().p;
      }
      float k = 100.0f / pos.len();
      pos *= k;
      pos += vehicle->getTransform().p;
      vehicle->nav->moveToPoint(&pos, 0);
      vehicle->nav->setSpeed(2);
      vehicle->orderChanged();
   }
}

// 0x4ad648
void Vehicle::updateTopOrder(int unused)
{
   if (orders.size())
   {
      orderLock = true;
      orders.last()->update(unused);
      orderLock = false;
   }
}

// 0x4ad684 (GUESS 0.3: the first group member that can lead and is not the leader gets the leader order)
void Vehicle::promoteLeader()
{
   if (orderFlags.test(ORD_MakeLeader) && group->size() != 0)
   {
      for (SimSetIterator it(group); *it; ++it)
      {
         Vehicle *v = (Vehicle *) *it;
         if ((v->getType() & 0x200) && !v->orderFlags.test(ORD_MakeLeader))
         {
            IssueOrderEvent ev;
            ev.order = ORD_MakeLeader;
            ev.param = (void *) 1;
            v->applyOrderMakeLeader(&ev);
            return;
         }
      }
   }
}

// 0x4ad7a0 (GUESS 0.3)
bool Vehicle::isFleeing()
{
   return unk7f0 > 0.6 || (orders.size() && orders.last()->type == ORD_Retreat);
}

Vector<ManeuverZone> zoneTable;
