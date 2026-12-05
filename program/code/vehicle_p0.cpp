// Reconstruction (draft of the middle of the Vehicle file A, Starsiege-only; retail 1.000 0x475220-0x477cc0, the run before the tail of vehicle_p1.cpp; the file
// bounds and evidence are in vehicle_p1.cpp (file A = 0x4679ec-0x47ae00). All names are GUESSES, see vehicle_p.h. Reconstruction, not recovered source.
// Swapped parts: vehicle_p0a (0x47766c-0x477b68), vehicle_p0b (0x4757d4-0x475b18), vehicle_p0c (0x475dc0-0x4760ac), vehicle_p0d (0x47621c-0x4766cc). Verdicts of the rest:
// - 0x475220 sub_475220 (1430 B): identical to retail except the first two m_dot calls (retail passes the argument pointers through stack temporaries, 30 B more); tried: m_dot with
//   references and copies, an inline wrapper, lenSq (this header's lenSq is x*x+y*y+z*z, no call).
// - 0x475b18 sub_475b18 (680 B): stack layout and code identical, only the register roles differ (retail: this in ebx, event in esi, two extra pointer registers for the inline m_mul).
// - 0x4760ac sub_4760ac (172 B): 85%: retail builds the Point2F as a temporary and copies it (two copies), compares through the cached terrain pointer in ebp; tried five spellings.
// - 0x477b68 sumComponentMass, 0x477be0 sumComponentF18: identical except that retail stores the 0.0 start value before `xor esi,esi` (a deferred store in ours); 0x477c54 maxComponentSize:
//   -S identical (register roles ebp/edi swapped): functional.
// - 0x4766cc readPacketControlled (slot 74, 4000 B) NOT WRITTEN: the reader twin of writePacketControlled. Structure read off the decompilation: ~25 inline BitStream::readFlag expansions
//   (flags5d0 0x20 0x40 0x80, flags5d8 0x10 0x20, flags5d0 0x100 0x200 0x400 0x20000 0x40000, then the probe3e4/probe3fc on-flags (0x40e5d0, ToggledSystem::setActive 0x40eae0, both with
//   &obj9c8), flags5d0 0x8000, two flags (the second is flagB20; then two 4-byte reads into fB24/fB28)), the UseActiveRadar and Cloak script announcements (literals "UseActiveRadar",
//   "true", "false", "Cloak" at 0x6c602f-0x6c6054, so the function owns literals and cannot go in a part: its data does not end on a dword), 0x46d0c0/0x46d13c/0x40db2c/0x40dacc/0x46d208
//   reactions to the control flags, WeaponArray::readFiredMask (0x496f2c), the target as a ghost index (readInt 10, resolveGhostParent through the object at *(recHost+0x4c)+0x9e0, then
//   setTarget), three more quantised values (6, 16, 16, 6 bits: the inverse of writePacketControlled's: x*(2/62)-1 for the throttle, i*(2pi/65534)-pi for the two angles), the pose from
//   the heading (EulerF(0,0,a).makeMatrix, flags |= 2, sub_586878) when the navigator (+0x2f4)->+0xa4 is 0, the +0xa04 record (0x4669cc, 0x466800), flags 0x40/0x10 bookkeeping with
//   setMaskBits(0x40), setPowered (slot 57), a ScanEvent (event 0x469, 0x24 B, address = the target's id) posted to the manager, 0x4693b8, and the onSpot script call.
#include "vehicle_p.h"
#include "PlayerManager.h"   // PlayerManager::onPlayerKilled 0x420a18 (was PlayerMgrObj::sub_420a18, 2026-12-04)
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
#include <m_dot.h>
#include <m_mul.h>

CompRec *findComponent(int id);            // 0x4192a8 (GUESS name 0.3: the component record of an id, 0 when unknown)

// inline in retail (GUESS name; as vehicle_p2h.cpp): the side bits `b` are hostile to the side `a` (neither may be 0)
inline bool isHostile(char a, char b)
{
   if (a == 0 || b == 0)
      return false;
   return (hostileMask[sub_4194c4(a)] & b) != 0;
}

// 0x475220 (GUESS name 0.3): two vehicles collide at `hit`: for each of them a VehicleCollisionEvent (event 0x44b) is built from the closing speed, the masses and the
// shield ratios of both (a vehicle with the 0x800000 bit scales the factor), and handled by sub_475b18: first by the other vehicle (kind 2 unless the sides are
// hostile), and, when the local player's vehicle is hit and the HUD flag is set, this vehicle is pushed away from the other; then by this vehicle
void Vehicle::sub_475220(Vehicle *other, const Point3F &hit)
{
   bool hostile = isHostile(unk428, other->unk428);
   float f4 = 1.0f;
   float f8 = 1.0f;
   float a, b;
   m_dot(hit, hit);
   m_dot(other->lVelocity, other->lVelocity);
   VehicleCollisionEvent ev;
   ev.dir30 = hit;
   ev.dir30 -= other->lVelocity;
   float len = ev.dir30.lenf();
   if (len < 0.1f)
      len = 0.1f;
   ev.dir30 /= len;
   ev.dir24 = getTransform().p;
   ev.dir24 -= other->getTransform().p;
   float len2 = ev.dir24.lenf();
   ev.dir24 *= 1.0f / len2;
   ev.zoff40 = obj594->getShape().fCenter.z - other->obj594->getShape().fCenter.z;
   if (m_dot(ev.dir30, ev.dir24) < 0.0f)
   {
      ev.mass48 = coefficient.mass;
      ev.objectId = id;
      ev.factor4c = f8;
      a = ratioB08();
      b = other->ratioB08();
      if (flags714 & 0x800000)
         ev.factor4c = ((1.0f - a) * 1.0f + 2.5f * a) * ev.factor4c;
      if (other->flags714 & 0x800000)
         ev.factor4c = ((1.0f - b) * 1.0f + 0.5f * b) * ev.factor4c;
      if (!hostile)
      {
         ev.kind = 2;
         ev.flag54 = 0;
      }
      other->sub_475b18(&ev);
      if (hudExtra && flag20d && !other->flags5d8.test(1))
      {
         Point3F d = getTransform().p;
         d -= other->getTransform().p;
         d.z = 0;
         float l = d.len();
         if (l > 0.0f)
         {
            d /= l;
            d *= 10.0f;
            float saved = coefficient.invMass;
            coefficient.invMass = 1.0f;
            applyImpulse(d);
            coefficient.invMass = saved;
         }
      }
   }
   ev.mass48 = other->coefficient.mass;
   ev.dir30 *= -1.0f;
   ev.dir24 *= -1.0f;
   ev.zoff40 *= -1.0f;
   ev.objectId = other->id;
   ev.factor4c = f4;
   if (flags714 & 0x800000)
      ev.factor4c = ((1.0f - a) * 1.0f + a * 0.5f) * ev.factor4c;
   if (other->flags714 & 0x800000)
      ev.factor4c = ((1.0f - b) * 1.0f + b * 2.5f) * ev.factor4c;
   if (!hostile)
      ev.kind = 1;
   sub_475b18(&ev);
}

// 0x4757d4 (GUESS name 0.3): damage from a collision: the excess of the speed over a limit (18, and with a hazard-type other object whose value is not above 10 a bonus 18) times
// the mass gives the damage that a SimDamageEvent (type 1) carries to the other object; then the radius damage around the hit point; unless the damage ran, the vehicle
// goes to mode 2
void Vehicle::sub_4757d4(Obj604 *other, const Point3F *p, char applyDamage)
{
   Point3F v = vel304;
   float excess = v.lenf();
   excess -= 18.0f;
   ObjHazard *hz = 0;
   BitSet32 t = other->getType();
   if (t & 0x1000)
   {
      hz = (ObjHazard *)other;
      if (hz->f20c <= 10.0f)
         excess += 18.0f;
   }
   if (applyDamage == 0 || excess < 0.0f)
   {
      setMode(2);
      return;
   }
   float dmg = coefficient.mass * excess * 2.0f;
   char plain = (hz == 0 || hz->notBit2());
   SimDamageEvent ev;
   ev.origin = id;
   ev.mv = *p;
   ev.mv -= getTransform().p;
   ev.damageValue = 0.25f * dmg;
   if (flags714 & 0x800000)
      ev.damageValue = 2.5f * ev.damageValue;
   ev.damageType = 1;
   ev.collisionInfo = new SimCollisionInfo;
   ev.collisionInfo->object = this;
   ev.collisionInfo->image = 0;
   other->processEvent(&ev);
   delete ev.collisionInfo;
   if (flags714 & 0x800000)
      dmg = 0.5f * dmg;
   sub_475dc0(p, id, obj594->getShape().fRadius, dmg);
   if (plain == 0 || hz == 0 || hz->notBit2())
      setMode(2);
}

// 0x475a30 (vtable slot 55, retail: the base of Tank::setMode, called by it and by Herc): tells every client that ghosts this vehicle about the new mode: a
// guaranteed, ordered message to the ghost on that client (the sender id is the client's)
void Vehicle::setMode(int newMode)
{
   SimSet *clients = (SimSet *)manager->findObject(0x24);
   for (int i = 0; i < clients->size(); i++)
   {
      Net::GhostManager *gm = (Net::GhostManager *)(*clients)[i];
      int index = gm->getGhostIndex(this);
      if (index != -1)
      {
         SimMessageEvent *ev = new SimMessageEvent;
         ev->flags |= 0x19;
         ev->message = newMode;
         ev->address.set(index, gm->getOwner()->getId());
         manager->postCurrentEvent(ev);
      }
   }
}

// 0x475b18 (GUESS name 0.3, event 0x44b VehicleCollisionEvent, called by Tank's and Herc's processEvent): the vehicle is thrown by the collision: in mode 0 only. Depending on
// the event kind (and the velocity and its direction against the event's) it goes to mode 4; the impulse follows from the closing speed and the two masses; when the
// event allows damage, the radius damage is applied around a point in front of the vehicle
bool Vehicle::sub_475b18(const SimEvent *e)
{
   const VehicleCollisionEvent *ev = (const VehicleCollisionEvent *)e;
   if (mode != 0)
      return true;
   Point3F v;
   if (flag300)
      v = vel304;
   else
      v = lVelocity;
   switch (ev->kind)
   {
   case 0:
      if (m_dot(v, v) >= 0.1f && m_dot(ev->dir30, v) >= 0.0f)
         break;
   case 1:
      setMode(4);
   case 2:
      break;
   }
   Point3F imp = ev->dir30;
   float k = ev->speed3c * 2.0f * ev->mass48 / (ev->mass48 + coefficient.mass);
   float k2 = 1.2f * k;
   imp.x = k2 * imp.x;
   imp.y = k2 * imp.y;
   imp.z = k2 * imp.z;
   if (flag300)
      imp += vel304;
   applyImpulse(imp);
   vfunc58(&imp);
   if (ev->flag54)
   {
      float dmg = (ev->speed3c - 2.0f) * ev->mass48 * 2.0f;
      dmg = ev->factor4c * dmg;
      if (dmg > 0.0f)
      {
         Point3F r, q;
         Point3F tmp;
         Point3F c = m_mul(obj594->getShape().fCenter, getTransform(), &tmp);
         q = c;
         q.z += ev->zoff40;
         r = ev->dir24;
         float s = ev->scale44;
         r.x = s * r.x;
         r.y = s * r.y;
         r.z = s * r.z;
         r += q;
         float rad = 1.25f * ev->scale44;
         sub_475dc0(&r, ev->objectId, rad, dmg);
      }
   }
   return true;
}

// 0x475dc0 (GUESS name 0.2): damage to this vehicle from an explosion or a hit at *pos (the radius of the sphere and the damage as arguments): a SimDamageEvent of type 1 whose
// collision info is filled by testing a sphere at pos against the images of this vehicle (the first is replaced by the vehicle's own image); every image that is hit
// gets its own event, the damage of the first one is divided by the number of surfaces it was hit at
void Vehicle::sub_475dc0(const Point3F *pos, int id, float radius, float dmg)
{
   SimObject *target = manager->findObject(id);
   SimDamageEvent ev;
   ev.origin = id;
   ev.mv = getTransform().p;
   ev.mv -= *pos;
   ev.damageValue = dmg;
   ev.damageType = 1;
   ev.collisionInfo = new SimCollisionInfo;
   ev.collisionInfo->object = target;
   ev.collisionInfo->image = 0;
   Vehicle *tv = dynamic_cast<Vehicle *>(target);
   if (tv)
      ev.team = tv->unk428;
   SimCollisionSphereImage sphere;
   Vehicle *self = this;
   sphere.center = *pos;
   sphere.radius = radius;
   sphere.transform.identity();
   int saved = sub518.f44;
   SimCollisionImageQuery q;
   q.detail = SimCollisionImageQuery::High;
   processQuery(&q);
   CollImg *own = sub518.img48;
   own->xf10 = q.image[0]->transform;
   own->flag44 = 0;
   q.image[0] = (SimCollisionImage *)own;
   int i;
   SimCollisionImage **ip;
   for (i = 0, ip = q.image; i < q.count; ev.collisionInfo->surfaces.clear(), i++, ip++)
   {
      if (SimCollisionImage::test(&sphere, *ip, &ev.collisionInfo->surfaces))
      {
         ev.collisionInfo->imageIndex = i;
         if (i == 0 && ev.collisionInfo->surfaces.size() != 0)
            ev.damageValue = ev.damageValue / (float)ev.collisionInfo->surfaces.size();
         if (i != 0 && ev.collisionInfo->surfaces.size() != 0)
            ev.collisionInfo->surfaces.setSize(1);
         if (ev.collisionInfo->surfaces.size() != 0)
            sub_471854(&ev);
      }
   }
   sub518.img48->flag44 = 1;
   sub518.f44 = saved;
   delete ev.collisionInfo;
}

// 0x4760ac (GUESS name Vehicle::sub_4760ac, declared in vehicle_p.h): the height of the ground below a position (the terrain is looked up by sending message 6 to
// itself while it is not known)
bool Vehicle::sub_4760ac(const Point3F *pos, float *z)
{
   if (terrain == 0)
   {
      SimMessageEvent ev;
      ev.message = 6;
      processEvent(&ev);
   }
   if (terrain != 0)
   {
      Point2F p(pos->x, pos->y);
      CollisionSurface info;
      if (terrain->getSurfaceInfo(p, &info))
      {
         *z = info.position.z;
         return true;
      }
   }
   return false;
}

// inline in retail (GUESS name): a value in 0..1 as a 6-bit number (0..62)
inline int quant6(float t)
{
   return (int)(t * 62.0f + 0.5f);
}

// 0x47621c (vtable slot 73, GUESS name Vehicle::writePacketControlled: the writer twin of readPacketControlled 0x4766cc): the packet the controlling client sends: fifteen flags of the
// control state and of the systems, the one-shot values at +0xb20, the fired mask, the target (as a ghost index), the throttle, the heading, a second angle and the aim
// quantised into 6 and 16 bits, then the record of the +0xa04 object
void Vehicle::writePacketControlled(BitStream *stream)
{
   stream->writeFlag(flags5d0.test(0x20));
   stream->writeFlag(flags5d0.test(0x40));
   stream->writeFlag(flags5d0.test(0x80));
   stream->writeFlag(flags5d0.test(0x2000));
   stream->writeFlag(flags5d0.test(0x4000));
   stream->writeFlag(flags5d0.test(0x100));
   stream->writeFlag(flags5d0.test(0x200));
   stream->writeFlag(flags5d0.test(0x400));
   stream->writeFlag(flags5d0.test(0x20000));
   stream->writeFlag(sensor.sub_54d5d0() == 0);
   stream->writeFlag(probe3e4.sub_466f4c());
   stream->writeFlag(probe3fc.sub_466f90());
   stream->writeFlag(flags5d0.test(0x8000));
   stream->writeFlag(flags5d0.test(0x10000) && manager->getCurrentTime() > f61c);
   flags5d0 &= ~0x100;
   flags5d0 &= ~0x200;
   flags5d0 &= ~0x8000;
   flags5d0 &= ~0x20000;
   flags5d0 &= ~0x400;
   stream->writeFlag(flagB20);
   if (flagB20)
   {
      float a = fB24;
      ((StreamIO *)stream)->write(4, &a);
      float b = fB28;
      ((StreamIO *)stream)->write(4, &b);
   }
   flagB20 = 0;
   bool fired = weapons->firedMask != 0;
   if (flag2fc && weapons->firedMask != 0)
      writeRecordedFireMask();
   weapons->writeFiredMask(stream);
   if (stream->writeFlag(!(unk604 == ctl.lastTarget && !fired)))
   {
      ctl.lastTarget = unk604;
      if (stream->writeFlag(unk604 != 0))
         {
            int g = unk604->getGhostId();
            stream->writeInt(g, 10);
         }
   }
   int q = quant6((axisB->sub_466f3c() * unk4fc + 1.0f) * 0.5f);
   stream->writeInt(q, 6);
   float h = tmatHeading(&xform);
   float f1 = (h + 3.14159265358979323846) * (1.0L / 6.283185307179586);
   stream->writeInt((int)((f1 > 1.0f ? f1 - (int)f1 : f1 < -1.0f ? f1 - ((int)f1 - 1) : f1) * 65534.0f + 0.5f), 16);
   float f2 = (aVelocity.z + 3.14159265358979323846) * (1.0L / 6.283185307179586);
   stream->writeInt((int)((f2 > 1.0f ? f2 - (int)f2 : f2 < -1.0f ? f2 - ((int)f2 - 1) : f2) * 65534.0f + 0.5f), 16);
   stream->writeInt((int)((1.0f + unk4f4) * 0.5f * 62.0f + 0.5f), 6);
   PackBuf buf;
   sub0a04.packRecord(&buf, 4, 0, 5);
   buf.write(stream, 4, 0, 5);
}

// 0x47766c (GUESS name 0.3, called by PlayerPacketStreamClient::processRec): reads one recorded event of the player's stream and applies it; a SimActionEvent is
// rebuilt from the value and the action number that writeRecordedAction (0x4777c0) wrote
bool Vehicle::readRecordedEvent(StreamIO *s)
{
   unsigned char kind;
   s->read(1, &kind);
   switch (kind)
   {
   case 0:
   {
      SimActionEvent ev;
      s->read(4, &ev.fValue);
      s->read(4, &ev.action);
      processEvent(&ev);
      break;
   }
   case 1:
      readRecordedControls(s);
      break;
   case 2:
   {
      int ghost;
      s->read(4, &ghost);
      if (ghost == 0)
         setTarget(0);
      else
      {
         Net::GhostManager *gm = (Net::GhostManager *)manager->findObject(0x25);
         setTarget(gm->resolveGhost(ghost));
      }
      break;
   }
   case 3:
   {
      unsigned char *fm = &weapons->firedMask;
      s->read(1, fm);
      break;
   }
   case 4:
      readRecordedGroups(s);
      break;
   case 5:
   {
      unsigned char cur;
      s->read(1, &cur);
      weapons->getGroup(weapons->curGroup)->setCurrent(cur);
      break;
   }
   case 6:
      sub_4792fc();
   }
   return true;
}

// 0x4777c0 (GUESS name 0.3): records an action event of the player: kind 0, the value, the action number
void Vehicle::writeRecordedAction(const SimActionEvent *ev)
{
   StreamIO *s = sub_41a498(recHost, this);
   if (s)
   {
      char kind = 0;
      s->write(1, &kind);
      float v = ev->fValue;
      s->write(4, &v);
      int a = ev->action;
      s->write(4, &a);
   }
}

// 0x477824 (GUESS name 0.2): records the fired-mask byte (kind 3) and the current weapon of the current group (kind 5); retail keeps the four bytes in one word
void Vehicle::writeRecordedFireMask()
{
   StreamIO *s = sub_41a498(recHost, this);
   if (s)
   {
      char b[4];
      b[0] = 3;
      s->write(1, &b[0]);
      b[1] = weapons->firedMask;
      s->write(1, &b[1]);
      s = sub_41a498(recHost, this);
      char cur = weapons->getGroup(weapons->curGroup)->getCurrent();
      b[2] = 5;
      s->write(1, &b[2]);
      b[3] = cur;
      s->write(1, &b[3]);
   }
}

// 0x4778cc (GUESS name 0.3): records the target (kind 2): its ghost index, 0 for none
void Vehicle::writeRecordedTarget()
{
   StreamIO *s = sub_41a498(recHost, this);
   if (s)
   {
      char kind[4];
      int g, none;
      kind[0] = 2;
      s->write(1, &kind[0]);
      if (unk604)
      {
         g = unk604->getGhostId();
         s->write(4, &g);
      }
      else
      {
         none = 0;
         s->write(4, &none);
      }
   }
}

// 0x47793c (GUESS name 0.3): records the weapon groups (kind 4): for each of the three groups the member count and the indices of the members
void Vehicle::sub_47793c()
{
   StreamIO *s = sub_41a498(recHost, this);
   if (s)
   {
      char kind[4];
      int groups;
      char n[4];
      int g;
      char b[4];
      kind[0] = 4;
      s->write(1, &kind[0]);
      groups = 3;
      n[0] = groups;
      s->write(1, &n[0]);
      for (g = 0; g < groups; g++)
      {
         WeaponGroup *grp = weapons->getGroup(g);
         int count = grp->countMembers();
         b[0] = count;
         s->write(1, &b[0]);
         for (int i = 0; i < count; i++)
            if (grp->isMember(i))
            {
               b[1] = i;
               s->write(1, &b[1]);
            }
      }
   }
}

// 0x477a30 (GUESS name 0.3): reads the groups back (the reader of the kind 4 record)
void Vehicle::readRecordedGroups(StreamIO *s)
{
   unsigned char groups;
   s->read(1, &groups);
   for (int g = 0; g < groups; g++)
   {
      WeaponGroup *grp = weapons->getGroup(g);
      grp->clear();
      unsigned char count;
      s->read(1, &count);
      for (int i = 0; i < count; i++)
      {
         unsigned char idx;
         s->read(1, &idx);
         grp->setMember(idx, true);
      }
   }
}

// 0x477ac8 (GUESS name 0.2; PlayerManager_wpmb.cpp declares it as PlayerObj::unlink, called by PlayerManager::removeClient): when a player's vehicle is dropped in
// mode 0: sets mode 2, reports the kill to the player manager (the killer and the vehicle's own id), runs the onDestroyed script with the killer's number as text,
// promotes a new leader, clears the target and, with the HUD flag set, reports the kill to the score object
void Vehicle::sub_477ac8()
{
   if (mode == 0)
   {
      sub_472724(2);
      PlayerMgrObj *pm = (PlayerMgrObj *)manager->findObject(0x273);
      int killer = sub_46fd84();
      ((PlayerManager *)pm)->onPlayerKilled(killer, id);   // was PlayerMgrObj::sub_420a18 (stand-in), 2026-12-04
      char buf[8];
      itoa(killer, buf, 10);
      promoteLeader();
      executeVehicleScript(this, 3, &scr34c, idString, buf);
      setTarget(0);
      if (hudExtra)
         reporter.report(manager, killer, this);
   }
}

// (97.8%/97.6%: retail stores 0.0 before `xor esi,esi`; tried total/i/p declaration order, init in the for, total set in for-init, total declared before d: no change)
// 0x477b68 (GUESS name 0.3, called by recalcMass): the mass of the mounted components: the weight of each (scaled by the definition's factor when the component says so)
float Vehicle::sumComponentMass()
{
   VehicleDef *d = findVehicleDefinition(vehicleId);
   if (d == 0)
      return 0.0f;
   float total = 0;
   int i;
   unsigned short *p;
   for (i = 0, p = getSlotCopy(); i < d->slotList.getCount(); i++, p++)
   {
      if (*p)
      {
         CompRec *c = findComponent(*p);
         if (c)
            total += c->f24 ? c->mass * d->massLimit5c : c->mass;
      }
   }
   return total;
}

// 0x477be0 (GUESS name 0.3, called by recalcMass): the sum of the +0x18 values (a float) of the mounted components
float Vehicle::sumComponentF18()
{
   VehicleDef *d = findVehicleDefinition(vehicleId);
   if (d == 0)
      return 0.0f;
   float total = 0;
   int i;
   unsigned short *p;
   for (i = 0, p = getSlotCopy(); i < d->slotList.getCount(); i++, p++)
   {
      if (*p)
      {
         CompRec *c = findComponent(*p);
         total += c ? c->combatValue : 0.0f;
      }
   }
   return total;
}

// 0x477c54 (GUESS name 0.3, called by recalcMass): the largest +0x10 value (an int) among the mounted components
int Vehicle::maxComponentSize()
{
   VehicleDef *d = findVehicleDefinition(vehicleId);
   if (d == 0)
      return 0;
   int best = 0;
   int i;
   unsigned short *p;
   for (i = 0, p = getSlotCopy(); i < d->slotList.getCount(); i++, p++)
   {
      if (*p)
      {
         CompRec *c = findComponent(*p);
         int v = c ? c->techLevel : 0;
         if (v >= best)
            best = c ? c->techLevel : 0;
      }
   }
   return best;
}
