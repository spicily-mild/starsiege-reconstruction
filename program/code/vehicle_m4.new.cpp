// Reconstruction (draft of the Vehicle file A between 0x46ab2c and 0x46d6c4, Starsiege-only; retail 1.000; matcher veh9, 2026-11-21). All names are GUESSES (see vehicle_p.h, vehicle_m4.h).
// Bounds: no file boundary inside the range (no static ctor/dtor pair, no type-descriptor block, no helper-set copy, no template group); every function belongs to Vehicle or to
// VehicleCollisionImage (0x46d2b8-0x46d460: constructor, destructor, vfunc_1 and Sub518::sub_46d460; vtable 0x6c62d8, the embedded object at Vehicle +0x518), whose members are not written.
// Written (retail order): 0x46b474, 0x46b4c0, 0x46b4cc, 0x46c4d0, processQuery 0x46c7dc, 0x46c930, 0x46caf0, 0x46cd0c, 0x46cd58 (as sub_46cd58), 0x46d0c0, 0x46d13c, 0x46d208.
// Swapped: vehicle_m4a (0x46b474, 0x46b4c0), vehicle_m4b (0x46c930, 0x46caf0, 0x46cd0c), vehicle_m4c (0x46d0c0, 0x46d13c, 0x46d208). Exact but not swapped: 0x46cd58 (the swapped Tank
// and Herc files call it as Vehicle::sub_46cd58() and Vehicle::sub_46cd58(SimQuery*): ILINK32 reported both as unresolved once it was in a swapped part; since 2026-11-21 one name, bool sub_46cd58(SimQuery *), and the function is in part m4b). DIFF: 0x46b4cc (register choice
// in the push_back), 0x46c4d0 (97.8%), 0x46c7dc (-S 99.0%: the zero stores of the light query). Not written: 0x46ab2c (baseMessageEvent), 0x46b6f8 (baseActionEvent), 0x46cdc0 (drop point
// placement), 0x46d2b8, 0x46d2f4, 0x46d350 (VehicleCollisionImage), 0x46d460. Report: recon/notes/reports/veh9_2026-11-21.md.
#include "vehicle_m4.h"
#include <string.h>
#include <stdlib.h>
#include "console.h"
#include <m_base.h>
#include "simTagDictionary.h"
#include <stdarg.h>
#include <memstrm.h>
#include <stdio.h>
#include <m_trig.h>
#include <m_quat.h>
#include <m_euler.h>
#include "simAction.h"
#include "netGhostManager.h"
#include "simTerrain.h"
#include "simDamageEv.h"
#include "simLightGrp.h"
#include <m_dot.h>
#include <m_mul.h>
#include <m_mat3.h>

// 0x46b474 (GUESS 0.2): an event naming an object: the onScan script (+0x35c) is called with this vehicle's id string, the object's id and the display name for no team
bool Vehicle::sub_46b474(const SimEvent *ev)
{
   char buf[8];
   itoa(((const ObjEvent *)ev)->obj->getId(), buf, 10);
   executeVehicleScript(this, 4, &scr35c, idString, buf, sub_46fca4(-1));
   return true;
}

// 0x46b4c0 (GUESS 0.2): remembers the event's flag (read and cleared by processQuery case 0x496)
bool Vehicle::sub_46b4c0(const SimEvent *ev)
{
   flag63c = ((const FlagEvent *)ev)->flag;
   return true;
}

// 0x46cd0c (processQuery case 0x494, GUESS 0.2): hands out the type bits, the team, the control type, the definition's name tag, the shape and what slot 56 returns
bool Vehicle::sub_46cd0c(SimQuery *q)
{
   Query494 *r = (Query494 *)q;
   BitSet32 t = type;
   r->bits = t;
   r->team = unk428;
   r->nameTag = def->nameTag;
   r->ctlType = controlType;
   r->shape = obj594;
   r->mode = vfunc56();
   return true;
}

// 0x46cd58 (processQuery case 0x495, GUESS 0.2): hands out the transform and three vectors of the movement state
bool Vehicle::sub_46cd58(SimQuery *q)
{
   Query495 *r = (Query495 *)q;
   r->tm = getTransform();
   r->v38 = lVelocity;
   r->v44 = aVelocity;
   r->v50 = lastPos;
   return true;
}

// 0x46c930 (processQuery case 0x401, GUESS 0.2): hands out the transform of the vehicle (that of the part it rides on, advanced to now, when there is one; on a ghost the
// extrapolated copy), less the centre of the shape
bool Vehicle::sub_46c930(SimQuery *q)
{
   Query401 *r = (Query401 *)q;
   if (mode == 0)
   {
      r->tm = getTransform();
      if (obj594)
         r->off = obj594->getShape().fCenter;
      else
         r->off.set(0, 0, 0);
   }
   else if (part69c)
   {
      r->tm = part69c->xf94;
      float dt = manager->getCurrentTime() - part69c->t308;
      r->tm.p += part69c->vel194 * dt;
      if (obj594)
         r->tm.p -= obj594->getShape().fCenter;
   }
   else
   {
      if (SimGame::get()->getManager(SimGame::SERVER) != manager && isFlagged())
      {
         r->tm = xform2;
         if (obj594)
            r->tm.p -= obj594->getShape().fCenter;
      }
      else
         r->tm = getTransform();
   }
   return true;
}

// 0x46c7dc (vtable slot 9, retail name Vehicle::processQuery): the queries the vehicle answers itself; the others go to the base
bool Vehicle::processQuery(SimQuery *q)
{
   TeamMarker * m;
   switch (q->type)
   {
   case 0x493:
      return sub_46caf0(q);
   case 0x494:
      return sub_46cd0c(q);
   case 0x495:
      return sub_46cd58(q);
   case 0x401:
      return sub_46c930(q);
   case 0x496:
      {
         bool r = flag63c;
         flag63c = 0;
         return r;
      }
   case 0x403:
      {
         if (mode != 0)
            return false;
         m = marker218;
         const Point3F &p = getTransform().p;
         m->pos = p;
         m->hidden = 0;
         // the Tribes SimLightQuery (simLightGrp.h; count +4, ambientIntensity +8, light[0] +0x14, as retail reads them) and the Tribes call
         // ambientIntensity.set(); was the stand-in Query403 { count, ambient, light0 } (same bytes, 2026-11-27)
         SimLightQuery *r = (SimLightQuery *)q;
         r->count = 1;
         r->light[0] = (TSLight *)marker218;
         r->ambientIntensity.set();
      }
      break;
   case 0x407:
      {
         SimCollisionImageQuery *r = (SimCollisionImageQuery *)q;
         r->count = 1;
         r->image[0] = (SimCollisionImage *)&sub518;
         sub518.f44 = r->detail;
         *(NodeXform *)((char *)&sub518 + 0x10) = *(NodeXform *)&getTransform();
         if (r->detail == 3)
         {
            if (weapons)
            {
               weapons->aimAll((float *)&aimBlock, &xform, 0);
               weapons->processQuery(r);
            }
         }
      }
      break;
   default:
      return SimMovement::processQuery(q);
   }
   return true;
}

// 0x46caf0 (processQuery case 0x493, GUESS 0.2): the status of the vehicle for the HUD: type bits, team, a float of the +0xaa8 object plus the definition's, the powered/sensor
// flags and the speed class (the flags 4, 8, 0x10 from the length of the velocity), the two probe floats when the systems at +0x3e4 / +0x3fc are on
// (the query is cast at every use: a local pointer for it takes the other register)
bool Vehicle::sub_46caf0(SimQuery *q)
{
   BitSet32 t = type;
   ((Query493 *)q)->bits = t;
   ((Query493 *)q)->team = unk428;
   ((Query493 *)q)->f0c = obj0aa8.sub_466f1c() + def->f68;
   ((Query493 *)q)->flags = 0;
   ((Query493 *)q)->flags.set(1, !flags5d4.test(0x40));
   ((Query493 *)q)->flags.set(0x40, isFlag5d4_20());
   ((Query493 *)q)->flags.set(0x100, sub0a04.f30);
   ((Query493 *)q)->flags.set(0x20, flags5d4.test(0x800));
   ((Query493 *)q)->flags.set(0x80, flags5d4.test(0x1000));
   ((Query493 *)q)->flags.set(0x400, flag20b);
   float l = lVelocity.lenf();
   if (l * l >= 1e-12f)
   {
      ((Query493 *)q)->flags.set(8, l < 5.5f);
      ((Query493 *)q)->flags.set(0x10, !((Query493 *)q)->flags.test(8));
   }
   else
      ((Query493 *)q)->flags |= 4;
   if (probe3e4.on)
   {
      ((Query493 *)q)->f10 = probe3e4.sub_466f74();
      ((Query493 *)q)->flags.set(0x80, true);
   }
   if (probe3fc.on)
   {
      ((Query493 *)q)->f14 = probe3fc.sub_466fb8();
      ((Query493 *)q)->flags.set(0x200, true);
   }
   return true;
}

// 0x46b4cc (GUESS 0.2): another vehicle enters (ev->add) or leaves the vector of contacts at +0x31c (the ids and control types); an AI vehicle far away (>= 1500) is not
// reported to the controller; the script at +0x368 (onTargeted) is told of an arrival
bool Vehicle::sub_46b4cc(const ContactEvent *ev)
{
   if (ev->add)
   {
      Vector<TargetEntry> &l = list31c;
      int id = ev->other->getId();
      int ct = ev->other->controlType;
      TargetEntry p;
      p.id = id;
      p.value = ct;
      l.push_back(p);
      setMaskBits(8);
      char buf[8];
      int dist[1];
      if (ev->other->controlType != 0x800 || (Point3F(ev->other->getTransform().p) -= getTransform().p).len() < 1500.0f)
         ((Obj604 *)this)->sub_46963c(ev->other->controlType, 0);
      itoa(ev->other->getId(), buf, 10);
      executeVehicleScript(this, 3, &scr368, idString, buf);
   }
   else
   {
      int id = ev->other->getId();
      for (TargetEntry *it = list31c.begin(); it != list31c.end(); it++)
      {
         if (id == it->id)
         {
            list31c.erase(it);
            if (ev->other->controlType != 0x800 || (Point3F(ev->other->getTransform().p) -= getTransform().p).len() < 1500.0f)
               ((Obj604 *)this)->sub_46963c(ev->other->controlType, 1);
            break;
         }
      }
   }
   return true;
}

// 0x46d0c0 (GUESS 0.2): the +0xa04 object's float goes through the helper at +0xac0 together with the +0xa24 value; message 0xa or 0xb (by its answer) is sent to the controller, on the server only
void Vehicle::sub_46d0c0()
{
   int msg;
   if (part0ac0.sub_40e204(&sub0a04.f20, this, sub0a04.getCapacity(), SimGame::get()->getManager(SimGame::SERVER) == manager))
      msg = 0xb;
   else
      msg = 0xa;
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      sub0a04.f3c = 1;
      sub_46d208(msg);
   }
}

// 0x46d13c (GUESS 0.2): the +0x9c8 object's two floats: when the first is above 0.01 the product goes through the helper at +0xab0 (message 0xd or 0xe by its answer) and
// the object is set to the ratio; message 0xc otherwise; sent to the controller, on the server only (the net object is marked for an update first)
void Vehicle::sub_46d13c()
{
   int msg = 0xc;
   float a = obj9c8.sub_54cb44();
   float b = obj9c8.sub_54ca58() * a;
   if (a > 0.01)
   {
      if (part0ab0.sub_40e204(&b, this, a, SimGame::get()->getManager(SimGame::SERVER) == manager))
         msg = 0xe;
      else
         msg = 0xd;
      obj9c8.sub_54cabc(b / a);
   }
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      setMaskBits(0x40);
      sub_46d208(msg);
   }
}

// 0x46d208 (GUESS 0.2, declared in vehicle_p.h): sends the message `a` to the machine of the controlling client, as a guaranteed message to this vehicle's ghost there
void Vehicle::sub_46d208(int a)
{
   SimMessageEvent *ev = new SimMessageEvent;
   ev->flags |= 0x19;
   ev->message = a;
   ClientObj *c = (ClientObj *)manager->findObject(controlType);
   int index = c ? c->gm->getGhostIndex(this) : -1;
   if (index >= 0)
   {
      ev->address.set(index, controlType);
      manager->postCurrentEvent(ev);
   }
}

// 0x46c4d0 (GUESS 0.2; processEvent case for a trigger-like event): kind 3 (the +0x234 object's list is advanced by the value, and a value above 0 fills the first empty weapon
// mount from the weapon list) and kind 4 (the value, scaled by 0.01 and clamped to +-1, adds or removes that fraction of the ammunition of every weapon that uses ammunition)
bool Vehicle::sub_46c4d0(const TriggerEvent *ev)
{
   switch (ev->kind)
   {
   case 3:
      {
         int before = obj234.computeStates();
         if (obj234.sub_462e44(0, ev->value))
         {
            setMaskBits(4);
            sub_4740c8(0);
         }
         else if (ev->value > 0.0f)
         {
            WeaponArray *wa = weapons;
            if (wa && wa->getCount() < wa->mounts.size())
            {
               int i = 0;
               unsigned char *p = &weapons->sel.ids[0];
               for (; i < wa->mounts.size(); i++, p++)
                  if (wa->getWeapon(i) == 0 && (!weapons->hasSel || *p != 0))
                     break;
               if (i != wa->mounts.size() && weapons && weapons->hasSel)
               {
                  int id = weapons->sel.ids[i];
                  if (findWeaponData(id))
                  {
                     Weapon *w = new Weapon(id);
                     Weapon *old = 0;
                     manager->addObject(w);
                     wa->setWeaponAt(i, w, &old);
                     setMaskBits(0x80);
                  }
               }
            }
         }
         if (obj234.computeStates() != before)
            setMaskBits(8);
      }
      break;
   case 4:
      {
         float f;
         if (ev->value > 99.0f)
            f = 1.0f;
         else if (ev->value < -99.0f)
            f = -1.0f;
         else
            f = 0.01L * ev->value;
         if (ev->value > 0.0f)
         {
            WeaponArray *wa = weapons;
            for (int i = 0; i < wa->mounts.size(); i++)
            {
               Weapon *w = wa->getWeapon(i);
               if (w && w->data->useAmmo)
               {
                  int max = w->maxAmmo;
                  int n = (int)(max * f);
                  if (n < 1)
                     n = 1;
                  n += w->ammo;
                  if (n > max)
                     n = max;
                  w->ammo = n;
                  setMaskBits(0x100);
               }
            }
         }
         else
         {
            for (int i = 0; i < weapons->mounts.size(); i++)
            {
               Weapon *w = weapons->getWeapon(i);
               if (w && w->data->useAmmo)
               {
                  int n = (int)(w->maxAmmo * f) + w->ammo;
                  if (n <= 0)
                     n = 0;
                  w->ammo = n;
                  setMaskBits(0x100);
               }
            }
         }
      }
      break;
   default:
      return false;
   }
   return true;
}
