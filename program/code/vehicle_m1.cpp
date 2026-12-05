// Reconstruction (draft of the part of the Vehicle file A between 0x4728fc and 0x475220, Starsiege-only; retail 1.000 0x4728fc-0x475220; matcher veh6, 2026-11-21). All names are
// GUESSES (see vehicle_p.h and vehicle_m.h). Reconstruction, not recovered source. Swapped parts: vehicle_m1b (0x474d68). vehicle_m1a (0x473b44) is exact but needs communal pins
// (see the report recon/notes/reports/veh6_2026-11-21.md).
//
// Bounds. The range holds no file boundary: no static ctor/dtor pair, no block of type descriptors, no helper-set copy, no Vector template group of its own (the Vector<PartInstance*>
// of 0x4738f4 reuses the Tank file's instance 0x432b00/0x432b30); every function uses Vehicle members (or is called only by them). It is the head of the middle of file A
// (0x4679ec-0x47ae00, veh4's bounds): 0x4728fc is called only from Vehicle::unpackUpdate 0x47fd5c (file C) and holds the literal at 0x6c6001, 0x474d98 the empty string at 0x6c602d
// (the same literal pool as vehicle_p0.cpp's 0x6c602f ff.), so both own data that starts and ends mid-dword: exact or not, they cannot be swapped. The five float constants of
// 0x4740c8 (0x474d54-0x474d68) and the eight of 0x473b44 (0x473f80), the five of 0x474ec0 (0x47520c-0x475220) are part of those functions, in the code segment.
//
// Functions (address, guessed name, verdict):
//  0x4728fc 4088 B  Vehicle::explode(int part) (string "Vehicle::explode: componentId out of range", GUESS 0.4): NOT WRITTEN. Client/server destruction of one part: prints the message
//                   for a part outside [unk660, unk660+unk664), else (mode 0) splits the shape (inline 3x3 inverse of the node transform, breakShape, SimPartDebrisCloud ...).
//  0x4738f4  592 B  sub_4738f4: DIFF 90% (retail keeps the manager in edi for the findObject(2) call and evaluates getDetail(0) before the stack arguments of breakShape)
//  0x473b44 1092 B  sub_473b44: EXACT (vehicle_m1a, needs pins for the ESDestroyEvent communals)
//  0x473f88  320 B  sub_473f88: functional (this/event registers swapped)
//  0x4740c8 3232 B  sub_4740c8: DIFF (-S 98.0%: inline `level()`/`ok()` of embedded objects, kill-report `ko`)
//  0x474d68   48 B  sub_474d68: EXACT, swapped (vehicle_m1b)
//  0x474d98  296 B  announce: DIFF 2 B (the manager copy in esi); owns the literal
//  0x474ec0  864 B  sub_474ec0: functional (this/debris registers swapped)
#include "vehicle_m.h"
#include "hudManager_p.h"        // SimGui::HudManager (sub_509ca4); was a stub in vehicle_p.h (W-046)
#include "vehicleRenderImage_p.h"   // VehicleRenderImage (clearSkin 0x4831bc, clearSkinned 0x482b60; was HercImage::sub_4831bc/sub_482b60, 2026-12-04)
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
#include <m_mat3.h>
#include "actionCoordinator.h"   // ActionCoordinator (was a partial declaration here with only the members this file calls, W-046 2026-11-28)

// inline in retail (GUESS name): the side bits `b` are hostile to the side `a` (neither may be 0)
inline bool isHostile(char a, char b)
{
   if (a == 0 || b == 0)
      return false;
   return (hostileMask[sub_4194c4(a)] & b) != 0;
}

inline float lvl(Sub0a04 *s) { return s->rec54 ? s->rec54->f1c * s->scale58 : 0.0f; }
inline float lvl2(Sub0a04 &s) { if (s.rec54) return s.rec54->f1c * s.scale58; return 0.0f; }

// retail's inline pushAttack takes the vehicle and the target as parameters (both are spilled to the stack); the header's member form does not copy `this`
inline void pushAttackOn(Vehicle *v, int tgt)
{
   Vehicle::OrderAttack *o = new Vehicle::OrderAttack;
   o->type = ORD_Attack;
   o->target = tgt;
   o->unk18 = 0;
   v->pushOrder(o);
}


// 0x4728fc (4088 B, GUESS name Vehicle::explode 0.4): not written, see the header comment. Owns the literal at 0x6c6001.

// 0x4738f4 (GUESS name 0.3): on a client the destroyed vehicle breaks up: the shape is split into parts and the first part is thrown off as a piece of debris
void Vehicle::sub_4738f4()
{
   if (mode == 0)
   {
      Vector<TS::PartInstance *> parts(5);
      ResHolder *rh = (ResHolder *)manager->findObject(2);
      ResourceManager *rm;
      if (rh == 0)
         rm = 0;
      else
         rm = rh->rm;
      sub_472724(1);
      if (isFlagged())
      {
         ActionCoordinator *o = (ActionCoordinator *)manager->findObject(ActionCoordinatorId);
         o->sub_45990c(this);
      }
      ((VehicleRenderImage *)image)->clearSkin();   // was image->sub_4831bc() (stand-in), 2026-12-04
      for (int i = 0; i < obj594->collDetail; i++)
         obj594->animateDetail(i);
      int dl = 0;
      TS::PartInstance::breakShape((TS::ShapeInstance *)obj594, obj594->getDetail(dl), 0, parts, true, *rm);
      int explId = 0x55c6d;
      float explImpulse = 600.0f;
      SimDebrisPartInfo *pi = &vehPartInfoA[0];
      pi->p = 0.8f - 0.6f * debrisDetail;
      if (parts.size() != 0)
      {
         TS::PartInstance *part0 = parts[0];
         TMat3F tm;
         m_mul(part0->fRootDeltaTransform, xform, &tm);
         SimPartDebris *d = new SimPartDebris(part0, pi, 1000.0f);
         d->setPosition(tm, true);
         d->setLinearVelocity(getLinearVelocity());
         part0->fRootDeltaTransform.identity();
         d->setExplosion(explId, explImpulse);
         manager->addObject(d);
      }
   }
}

// 0x473b44 (GUESS name 0.3): part number `part` of the vehicle was destroyed (ev: the damage event that did it, or 0)
void Vehicle::sub_473b44(int part, SimDamageEvent *ev)
{
   if (mode == 0 && def->f180 != 0)
   {
      if (unk660 <= part && unk660 + unk664 > part)
      {
         if (unk67c[part - unk660])
         {
            sub_472724(1);
            collisionMask = 0x3002;
            lVelocity.set(0, 0, 0);
            unk500 = 0;
            unk680 = part;
            if (ev && ev->collisionInfo)
            {
               hitMomentum() = ev->mv;
               CollisionSurfaceList &sl = ev->collisionInfo->surfaces;
               m_mul(sl[0].position, sl.tWorld, &hitPos());
               hitPos() -= xform.p;
            }
            else
            {
               hitMomentum().set(0, 0, 0);
               hitPos().set(0, 0, 0);
            }
            if (unk680 == unk660)
            {
               SimDamageEvent dev;
               dev.origin = id;
               dev.damageType = 2;
               if (obj9c8.ref)
               {
                  dev.damageValue = ((Obj9c8Target *)obj9c8.ref)->f0c0;
                  ssRadiusDamage(&getTransform().p, Point3F(0, 0, 0), ssDamageTable, obj594->getShape().fRadius * 2.0f, coefficient.mass * 0.125f, &dev, id, manager);
               }
            }
         }
         else
         {
            sub_47233c(part);
            Point3F pos;
            sub_471f70(part, &pos, 0);
            Point3F out;
            if (ev && ev->collisionInfo)
            {
               CollisionSurfaceList &sl = ev->collisionInfo->surfaces;
               m_mul(sl[0].position, sl.tWorld, &out);
               out -= pos;
            }
            else
               out.set(0, 0, 0);
            SimSet *clients = (SimSet *)manager->findObject(0x24);
            for (int i = 0; i < clients->size(); i++)
            {
               Net::GhostManager *gm = (Net::GhostManager *)(*clients)[i];
               int index = gm->getGhostIndex(this);
               if (index != -1)
               {
                  ESDestroyEvent *e = new ESDestroyEvent;
                  e->flags |= 0x11;
                  e->part = part;
                  e->v24 = out;
                  if (ev)
                     e->v30 = ev->mv;
                  else
                     e->v30.set(0, 0, 0);
                  e->address.set(index, gm->getOwner()->getId());
                  manager->postCurrentEvent(e);
               }
            }
         }
      }
   }
}

// 0x473f88 (GUESS name 0.3): a part of the vehicle was regenerated (server): tells every client that ghosts the vehicle with an ESRegenEvent. functional: -S identical after
// normalisation; retail keeps `this` in esi and the new event in ebx, ours the reverse (the permuter, 107 variants, and the `lo` local did not move it)
void Vehicle::sub_473f88(int part)
{
   if (mode == 0 && def->f180 != 0)
   {
      int lo = unk660;
      if (lo <= part && lo + unk664 > part)
      {
         sub_472368(part);
         SimSet *clients = (SimSet *)manager->findObject(0x24);
         for (int i = 0; i < clients->size(); i++)
         {
            Net::GhostManager *gm = (Net::GhostManager *)(*clients)[i];
            int index = gm->getGhostIndex(this);
            if (index != -1)
            {
               ESRegenEvent *ev = new ESRegenEvent;
               ev->flags |= 0x11;
               ev->part = part;
               ev->address.set(index, gm->getOwner()->getId());
               manager->postCurrentEvent(ev);
            }
         }
      }
   }
}

// 0x4740c8 (GUESS name 0.3)
char Vehicle::sub_4740c8(SimDamageEvent *ev)
{
   if (mode != 0)
      return 0;
   bool aimed = false;
   if (SimGame::get()->getManager(SimGame::SERVER) == manager || isFlagged())
   {
      unk9ac = obj234.getHealthFraction(0x41);
      unk9b0 = obj234.getHealthFraction(0x42);
   }
   if (SimGame::get()->getManager(SimGame::SERVER) != manager && isFlagged() && !flags5d8.test(0x200))
   {
      if (sub0a04.ref.p != 0 && sub0a04.level() == 0.0f)
      {
         flags5d8.set(0x200);
         if (sub0a04.ref.p != 0)
            announce(0x72c18, 0);
      }
      else if (!flags5d8.test(0x100))
      {
         if (sub0a04.level() < 0.25f)
         {
            flags5d8.set(0x100);
            if (sub0a04.ref.p != 0)
               announce(0x72c1e, 0);
         }
      }
   }
   VectorPtr<DmgNote *> *dl = &obj234.destroyed;
   for (int i = 0; i < dl->size(); i++)
   {
      switch ((*dl)[i]->part)
      {
      case 0x38: case 0x39: case 0x3a: case 0x3b: case 0x3c: case 0x3d: case 0x3e: case 0x3f:
         if (SimGame::get()->getManager(SimGame::SERVER) == manager)
         {
            if (!aimed)
               weapons->aimAll((float *)&aimBlock, &xform, 0);
            aimed = true;
            sub_474ec0((*dl)[i]->part - 0x38, ev);
         }
         weapons->removeAt((*dl)[i]->part - 0x38);
         setMaskBits(0x80);
         break;
      case 0x00: case 0x01: case 0x02: case 0x03: case 0x04: case 0x05: case 0x06: case 0x07: case 0x08: case 0x09: case 0x0a: case 0x0b: case 0x0c: case 0x0d: case 0x0e: case 0x0f:
      case 0x10: case 0x11: case 0x12: case 0x13: case 0x14: case 0x15: case 0x16: case 0x17: case 0x18: case 0x19: case 0x1a: case 0x1b: case 0x1c: case 0x1d: case 0x1e: case 0x1f:
      case 0x20: case 0x21: case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27: case 0x28: case 0x29: case 0x2a: case 0x2b: case 0x2c: case 0x2d: case 0x2e: case 0x2f:
      case 0x30: case 0x31: case 0x32:
      {
         int p = (*dl)[i]->part;
         if (SimGame::get()->getManager(SimGame::SERVER) == manager)
            sub_473b44(p, ev);
         if (p == 0x2a || p == 0x2c || p == 0x2b || p == 0x2d)
            setMaskBits(0x10);
         break;
      }
      case 0x43:
         if (SimGame::get()->getManager(SimGame::SERVER) == manager)
            SimMessageEvent::post(this, manager->getCurrentTime() + 2.5f, 8);
         else if (isFlagged())
         {
            ActionCoordinator *sh = ActionCoordinator::find(manager);   // W-052: was ShakeObj *sh = sub_45920c(manager) (mode50 v54 f60 f64 = fade)
            sh->fade.color = Point3F(0.3f, 0.0f, 0.01f);
            sh->fade.mode = 2;
            sh->fade.duration = 2.5f;
            sh->fade.start = 0;
            SimMessageEvent::post(this, manager->getCurrentTime() + 2.5f, 8);
         }
         break;
      }
   }
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      if (flagA00 == 0 && ((SysStatus20 *)&obj9c8)->ok())
      {
         flagA00 = 1;
         if (!isFlagged())
            sub_46d208(0x15);
         SimMessageEvent::post(this, manager->getCurrentTime() + 3.0f, 0x15);
      }
      else if (obj374.failAnnounced == 0 && ((SysStatus24 *)&obj374)->ok())
      {
         obj374.failAnnounced = 1;
         SimMessageEvent::post(this, manager->getCurrentTime() + 3.0f, 0x15);
      }
   }
   if (mode != 0)
   {
      for (int j = 0x38; j <= 0x3f; j++)
      {
         if (obj234.hasPart(j) && obj234.getPart(j)[0x20] == 0)
            sub_474ec0(j - 0x38, ev);
      }
   }
   {
   VectorPtr<DmgNote *> *rl = &obj234.regen;
   for (int k = 0; k < rl->size(); k++)
   {
      if (SimGame::get()->getManager(SimGame::SERVER) == manager)
         sub_473f88((*rl)[k]->part);
   }
   }
   if (SimGame::get()->getManager(SimGame::SERVER) == manager && mode == 0 && ev != 0 && (ev->damageType == 0 || ev->damageType == 1))
   {
      char buf[10];
      itoa(ev->origin ? ev->origin : id, buf, 10);
      executeVehicleScript(this, 3, &scr340, idString, buf);
      if (timer994.getElapsed() > 15.0f)
      {
         if (isHostile(unk428, ev->team))
            playOrderSound(0x1a, 2, 0.1f, 0, 0);
         else if (ev->projectileId != -1)
            playOrderSound(0x22, 2, 0.1f, 0, 0);
      }
   }
   if (type & 0x208000)
   {
      if (SimGame::get()->getManager(SimGame::SERVER) == manager && isFlagged() && unk604 == 0 && !flags750.test(0x10000000) && !aiOutOfAmmo() && ev != 0
          && isHostile(unk428, ev->team))
      {
         int attacker = ev->origin ? ev->origin : id;
         if (attacker != id && !sub_479fbc(attacker))
            pushAttackOn(this, attacker);
      }
   }
   if (ev != 0 && ev->origin != 0)
      attackerId = ev->origin;
   if (mode != 0)
   {
      if (SimGame::get()->getManager(SimGame::SERVER) == manager)
      {
         unk9b4 = 0;
         PlayerMgrObj *pm = (PlayerMgrObj *)manager->findObject(0x273);
         if (pm)
         {
            int killer;
            if (ev != 0 && ev->origin != 0)
               killer = ev->origin;
            else
               killer = sub_46fd84();
            ((PlayerManager *)pm)->onPlayerKilled(killer, id);   // was PlayerMgrObj::sub_420a18 (stand-in), 2026-12-04
            Obj604 *ko = (Obj604 *)manager->findObject(killer);
            int tgt = 0;
            if (ko)
            {
               BitSet32 t = ko->getType();
               if (t & 0x4200)
               {
                  ((Vehicle *)ko)->playOrderSound(0x20, 2, 1.0f, 0, 0);
                  tgt = ((Vehicle *)ko)->sub_46fca4(-1);   // retail calls Vehicle::sub_46fca4 (129th; was Obj604::)
               }
               else
               {
                  BitSet32 t2 = ko->getType();
                  if (t2 & 0x801000)
                     tgt = ko->sub_454a78(-1);
               }
            }
            if (tgt != 0 && controlType != 0x800)
               sub_40741c(manager, controlType, tgt);
            char buf[10];
            itoa(killer, buf, 10);
            promoteLeader();
            executeVehicleScript(this, 3, &scr34c, idString, buf);
            ChannelEvent *ce = new ChannelEvent;
            ce->channelId = id;
            ce->command = 1;
            ce->flags |= 1;
            ce->flags |= 8;
            ce->address.set(0x286, 0x800);
            ce->time = manager->getCurrentTime();
            ce->address.set(0x286, 0);
            manager->postEvent(ce, true);
            playOrderSound(0x2c, 1, 1.0f, 0, 1);
            setTarget(0);
            if (hudExtra)
               reporter.report(manager, killer, this);
         }
      }
   }
   SimGui::HudManager *hud = dynamic_cast<SimGui::HudManager *>(manager->findObject(0x28b));
   if (hud)
      hud->sub_509ca4(0xc);
   if (weapons)
   {
      if (weapons->setMultiplier(getAmmoMultiplier()))
         setMaskBits(0x100);
   }
   return dl->size() != 0;
}

// 0x474d68 (GUESS 0.2)
void Vehicle::sub_474d68()
{
   if (!manager->isServer())
   {
      if (obj9c8.sub_54cb00())
         announce(0x72bfa, 0);
   }
}

// 0x474d98 (GUESS name 0.3): announces a message (an id of the string table and an optional text)
// vehm round: 98.4% strict; left: retail keeps `manager` in esi (a SimManager local) for the findObject(0x287); tried m as local at top/in else/before ev, null-guard, m=0: all worse or equal
void Vehicle::announce(int msg, const char *text)
{
   if (mode == 0)
   {
      if (obj0af8.rec->techBase == 1 && msg > 470000 && msg < 0x72cb7)
         msg += 200;
      else if (obj0af8.rec->techBase == 2 && msg > 0x72cb8 && msg < 0x72d1b)
         msg -= 200;
      if (manager->isServer())
      {
         manager->findObject(controlType);
         int ct = controlType;
         if (text == 0)
            text = "";
         if (ct > 0x800)
            chat46704cSendB(manager, ct, 0x6f158, text, msg);
      }
      else
      {
         ChatEvent ev;
         ev.dest = ev.fromId = id;
         ev.kind = *(char *)&unk428;
         ev.tag = 0x6f158;
         if (text)
            strcpy(ev.text, text);
         else
            ev.text[0] = 0;
         ev.soundTag = msg;
         SimManager *m = manager;
         ChatScheduler *cs = (ChatScheduler *)m->findObject(0x287);
         if (cs)
            cs->sub_558f2c(&ev);
      }
   }
}

// 0x474ec0 (GUESS name 0.3): the weapon of a destroyed mount comes off as a piece of debris (shape = the weapon's load name) that is thrown away from the hit; a tracker object follows it
void Vehicle::sub_474ec0(int mount, SimDamageEvent *ev)
{
   Weapon *w = weapons->getWeapon(mount);
   if (!w->noShape)
   {
      SimObject *root = manager->findObject(7);
      SimDebris *d = new SimDebris(0x5dfe8, -1, 10.0f, false);
      d->setShape(w->data->loadName, 800, -1, -1.0f);
      d->setPosition(*w->getMountTransform(), false);
      d->setLinearVelocity(getLinearVelocity());
      float light;
      if (sub_482b68(&light, &xform, obj594, root))
         d->setLighting(light);
      Point3F pos;
      Point3F imp;
      if (ev && ev->collisionInfo)
      {
         m_mul(ev->collisionInfo->surfaces[0].position, ev->collisionInfo->surfaces.tWorld, &pos);
         pos -= w->getMountTransform()->p;
         pos *= 1.5f;
         imp = ev->mv;
         imp *= 0.6f;
      }
      else
      {
         pos = getTransform().p;
         pos -= w->getMountTransform()->p;
         imp = pos;
         imp *= 1000.0f;
      }
      if (imp.z < 0.0f)
         imp.z = 1000.0f;
      else
         imp.z += 1000.0f;
      d->applyImpulse(pos, imp);
      Point3F av = getAngulerVelocity();
      av *= 0.5f;
      d->setAngulerVelocity(av);
      DebrisTracker *t = new DebrisTracker(d, &w->getMountTransform()->p);
      manager->addObject(t);
   }
}
