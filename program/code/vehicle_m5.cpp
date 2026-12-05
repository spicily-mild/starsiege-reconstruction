// Reconstruction (draft of the head of the Vehicle file A, Starsiege-only; retail 1.000 0x4679ec-0x46ab2c; matcher veh10, 2026-11-21). All names are GUESSES (see vehicle_p.h, vehicle_m5.h). Reconstruction, not recovered source.
// Bounds (veh10): file A starts at 0x466f1c, not at the constructor 0x4670f8 and not at 0x4679ec: 0x466ec8/0x466ef4 (44/40 B) are a static constructor/destructor pair of three global Vectors (0x71f434/444/454:
// `Vector(5)` and the dtor 0x402528 each) = the END of the previous file; the data between 0x6c5bd0 and 0x6c5c10 is that file's. 0x466f1c-0x4670f8 are small helper members of Vehicle's embedded classes
// (C44, ProbeA ... sub_466f1c/466f74 in vehicle_p.h) followed by the Vehicle constructor 0x4670f8 (calls the ESDamage ctor 0x462f60 for the embedded Obj234 at +0x234, so ESDamage's vtable user 0x4670f8 is the
// Vehicle constructor: no file boundary). The previous file is the ES plugin/shield file whose data ends before ".dtb" at 0x6c5c10; file A's _DATA begins there with the default-argument literals
// ".dtb .dtf .sae .bay" (headers grdBlock.h, grdFile.h, vehicle_p.h (simAction.h), BayesNet.h in that order, as vehicle_p2a.cpp), then the file's own literals in function order:
// 0x6c5c24 "vehicles\%s" and 0x6c5c30 "training\%s" (findFvhObject 0x467dc8), 0x6c5c3c "squad" (0x468078), 0x6c5c42 "Aux_**" (0x468950), 0x6c5c49 "%s " (0x4692dc), 0x6c5c4d "MissionCleanupGroup",
// 0x6c5c61 "PlayerPSC", 0x6c5c6b "orbitCamera" (0x469fa0), 0x6c5c77 "GhostGroup", 0x6c5c82/0x6c5c89/0x6c5c9a "player", 0x6c5c90 "oldPlayer", 0x6c5ca1 focusCamera("player"); (0x46a654), 0x6c5cb8 "Camera" (0x46a88c).
// A part may end its literals only on a dword: 0x6c5c3c (before "squad") is such a place; "squad" ends at 0x6c5c42, "Aux_**" at 0x6c5c49, "%s " at 0x6c5c4d: those functions (0x468078, 0x468950, 0x4692dc) are unswappable
// as single functions with their literals unless the next literal owner goes in with them (0x4692dc ends at 0x6c5c4d, mid-dword).
// Written (retail order): see the table in recon/notes/reports/veh10_2026-11-21.md. Swapped parts: vehicle_m5a (0x467d54-0x468078), vehicle_m5c (0x469530-0x469938), vehicle_m5d (0x4690b8-0x469174);
// vehicle_m5b (0x468e78, the eye shake) is exact but waits for herc_p1.cpp/herc_p1a.cpp to call it sub_468e78 (they call it vehicleGhostStep). Since 2026-11-30 also vehicle_m5e (0x468690-0x4688fc), vehicle_m5f (0x4693b8-0x469530) and vehicle_m5g (0x46a4fc-0x46a71c, data 0x6c5c77 mid-dword).
// Recurring difference, SOLVED 2026-11-30 (lead; was "not reproduced", blockers.csv row 15): where retail reloads `this->manager` (+0x44) at every use, the source spelling differs, not the compiler state:
// Sfx::Manager::Play(manager, id) (setPowered), `manager == SimGame::get()->getManager(...)` with the manager on the left (setCloaked, onGroupAdd), Sfx::Manager::find(manager) without a local (onRemove), findPM(manager) and `ev.tmat = getTransform()` (sub_4693b8).
#include "grdBlock.h"
#include "grdFile.h"
#include "vehicle_m5.h"
#include "soundFX.h"   // Sfx::Manager (was the stand-in EffectManager of the headers)
#include "BayesNet.h"
#include "PlayerManager.h"
#include "SaveGame.h"                  // gSaveGame.flag16f0 at 0x74d85c (onRemove)
#include "actionCoordinator.h"   // ActionCoordinator (was a partial declaration here with only the members this file calls, W-046 2026-11-28)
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
#include "netGhostManager.h"
#include "simTerrain.h"
#include "simDamageEv.h"
#include <m_dot.h>
#include <m_mul.h>
#include <m_mat3.h>
#include "persist.h"
#include "resManager.h"
#include "esNavMarker_p.h"   // ESNavMarker::setEnabled 0x488e48, ESNavMarkerEvent::post 0x489610 (headers H-004 2026-11-30; was the free stand-ins sub_488e48 / sub_489610)

inline ResourceManager *getResourceManager(SimManager *m)
{
   ResHolder *holder = (ResHolder *)m->findObject(2);
   return holder ? holder->rm : 0;
}

// 0x467d54 (GUESS 0.3): loads a persistent object from the stream; a Vehicle without a load error is returned, anything else is deleted
Vehicle *sub_467d54(StreamIO &stream)
{
   Persistent::Base::Error err;
   Persistent::Base *obj = Persistent::Base::load(stream, &err);
   Vehicle *v = dynamic_cast<Vehicle *>(obj);
   if (!v || err)
   {
      if (obj)
         delete obj;
      return 0;
   }
   return v;
}

// 0x467da0 (retail name loadVehicleFromMemory): the vehicle stored in a memory block
Vehicle *loadVehicleFromMemory(int size, const void *data)
{
   MemRWStream ms(size, (void *)data);
   return sub_467d54(ms);
}

// 0x467dc8 (guessed name findFvhObject, as SaveGame.h): the vehicle file of a name: vehicles\<name>, then training\<name>, then the resource manager's copy
SimObject *findFvhObject(const char *name, SimManager *mgr)
{
   Vehicle *result = 0;
   char path[256];
   Persistent::Base::Error err;
   if (strlen(name) > 0)
   {
      sprintf(path, "vehicles\\%s", name);
      Persistent::Base *obj = Persistent::Base::fileLoad(path, &err);
      result = dynamic_cast<Vehicle *>(obj);
      if (!result || err)
      {
         if (obj)
            delete obj;
         sprintf(path, "training\\%s", name);
         obj = Persistent::Base::fileLoad(path, &err);
         result = dynamic_cast<Vehicle *>(obj);
         if (!result || err)
         {
            if (obj)
               delete obj;
            result = 0;
            ResourceManager *rm = getResourceManager(mgr);
            if (rm)
            {
               void *data = rm->lock(path);
               if (data)
                  result = loadVehicleFromMemory(rm->getSize(name), data);
            }
         }
      }
   }
   return result;
}

// 0x467ef8 (retail name Vehicle::recalcMass): the mass, the combat value and the tech level of the definition, the mounted components and the weapons, then handed to the two embedded objects
void Vehicle::recalcMass()
{
   mass414 = baseMass420;
   combat418 = 0;
   tech41c = 0;
   if (vehicleId > 0)
   {
      mass414 += findVehicleDefinition(vehicleId)->unk58;
      combat418 += findVehicleDefinition(vehicleId)->combat60;
      tech41c = tech41c < findVehicleDefinition(vehicleId)->tech64 ? findVehicleDefinition(vehicleId)->tech64 : tech41c;
      mass414 += sumComponentMass();
      combat418 += sumComponentF18();
      tech41c = maxComponentSize() > tech41c ? maxComponentSize() : tech41c;
      if (weapons)
      {
         mass414 += weapons->getTotalMass();
         combat418 += weapons->getTotalCombatValue();
         tech41c = weapons->getMaxTechLevel() > tech41c ? weapons->getMaxTechLevel() : tech41c;
      }
      obj374.sub_40fae8(findVehicleDefinition(vehicleId), mass414);
      obj3ac.sub_40f910(findVehicleDefinition(vehicleId), mass414);
   }
}

// 0x468690 (GUESS 0.2): switches the shield-like system at +0x3ac on or off (client: its sounds; server: its own state and a net update), mirrors the choice in flag 0x20 of flags5d4
void Vehicle::setCloaked(bool on)
{
   if (manager == SimGame::get()->getManager(SimGame::SERVER))
   {
      bool cur = isFlag5d4_20();
      if (cur == on)
         return;
      if (!on)
         obj3ac.sub_40f8d4(manager->getCurrentTime());
      else if (!obj3ac.sub_40f734(manager->getCurrentTime()))
         return;
      setMaskBits(0x8000000);
   }
   else
   {
      if (!on && flags5d4.test(0x20) && flags5d0.test(0x40))
         flags5d0.clear(0x40);
      if (isFlagged() && manager)
      {
         if (on && !flags5d4.test(0x20))
            Sfx::Manager::Play(manager, (DWORD) 0x706da);
         else if (!on && flags5d4.test(0x20))
            Sfx::Manager::Play(manager, (DWORD) 0x706da);
      }
      if (image)
         image->flag238 = on;
   }
   flags5d4.set(0x20, on);
   obj3ac.sub_40f814(on, &obj9c8);
}

// 0x46881c (retail name Vehicle::setPowered, slot 57): on a client of a remote vehicle the power sounds, then the flag and the +0x9d0 byte
void Vehicle::setPowered(bool on)
{
   SimManager *m = manager;
   if (m)
   {
      if (m != SimGame::get()->getManager(SimGame::SERVER) && isFlagged() && unk9b8 == 0)
      {
         if (on && !flags5d4.test(0x40))
            Sfx::Manager::Play(manager, (DWORD) 0x706db);
         else if (!on && flags5d4.test(0x40))
            Sfx::Manager::Play(manager, (DWORD) 0x706dc);
      }
   }
   flags5d4.set(0x40, on);
   powered = on;
}

// 0x4688fc (veh7 GUESS 0.2, declared in vehicle_p.h): the node of a part (idx -1: the last of its list)
TS::ShapeInstance::NodeInstance *Vehicle::sub_4688fc(int part, int idx)
{
   DmgLookup *lk = (DmgLookup *)def->f180;
   if (lk == 0)
      return 0;
   Vector<int> *l = (*lk)[part - unk660];
   if (idx < 0)
      idx = l->size() - 1;
   int n = (*l)[idx];
   if (n < 0)
      return 0;
   return obj594->getNode(n);
}

// 0x468e24 (slot 58, retail name Vehicle::vfunc_58): rotates the given vector by the vehicle's rotation (a copy of it), keeps the result normalised at +0x648 and flags the update
void Vehicle::vfunc58(const Point3F *v)
{
   RMat3F rot = getInvRotation();
   m_mul(*v, rot, &v648);
   m_Point3F_normalizef(&v648);
   setMaskBits(0x20000);
}

// 0x468e78 (GUESS 0.2): the eye shake after a hit: while the hit direction +0x648 is not zero a random kick is made from it and the direction is cleared; the offset +0x654 eases (0.7 old, 0.3 new) toward the kick and moves the eye position +0x4e0 by its change
void sub_468e78(Vehicle *v)
{
   Point3F kick(0, 0, 0);
   if (!vecZero(v->v648))
   {
      kick.x = shakeRandom.getFloat(-0.2f, 0.2f);
      kick.y = shakeRandom.getFloat(-0.2f, 0.2f);
      kick.z = shakeRandom.getFloat(-0.2f, 0.2f);
      kick.x = -v->v648.x * 0.6f + kick.x;
      kick.y = -v->v648.y * 0.6f + kick.y;
      kick.z = -v->v648.z * 0.6f + kick.z;
      v->v648.set(0, 0, 0);
   }
   v->eyePos -= v->v654;
   v->v654.x = 0.3f * kick.x + 0.7f * v->v654.x;
   v->v654.y = 0.3f * kick.y + 0.7f * v->v654.y;
   v->v654.z = 0.3f * kick.z + 0.7f * v->v654.z;
   v->eyePos += v->v654;
}

// 0x4690b8 (GUESS 0.2): the marker the selected id names
NavMarker *Vehicle::sub_4690b8()
{
   return (NavMarker *) ESNavMarker::findEnabled(markerId620, manager);
}

// 0x4690c8 (GUESS 0.2): releases the selected marker and selects the next one of the team's list
void Vehicle::sub_4690c8()
{
   NavMarker *n = sub_4690b8();
   if (n)
      sub_4885a8(n, 0);
   markerId620 = sub_488cb0(markerId620, unk428, manager);
}

// 0x4690fc (GUESS 0.2): as 0x4690c8 with the other list function
void Vehicle::sub_4690fc()
{
   NavMarker *n = sub_4690b8();
   if (n)
      sub_4885a8(n, 0);
   markerId620 = sub_488d7c(markerId620, unk428, manager);
}

// 0x469130 (GUESS 0.2): releases the selected marker and selects the marker of an id (-1 when it does not exist)
void Vehicle::sub_469130(int id)
{
   NavMarker *n = sub_4690b8();
   if (n)
      sub_4885a8(n, 0);
   n = (NavMarker *) ESNavMarker::findEnabled(id, manager);
   if (n)
      markerId620 = n->index198;
   else
      markerId620 = -1;
}

// 0x469174 (GUESS 0.2): the list of the team's navigation markers (position, distance from the vehicle, two values, a side bit) at +0x624, rebuilt when asked
Vector<NavInfo> *Vehicle::sub_469174(bool refresh)
{
   if (!refresh)
      return &markers624;
   markers624.clear();
   int prev = -1;
   int id = sub_488cb0(prev, unk428, manager);
   while (id > prev)
   {
      prev = id;
      NavMarker *n = (NavMarker *) ESNavMarker::findEnabled(prev, manager);
      if (n)
      {
         Vector<NavInfo> *v = &markers624;
         v->increment();
         NavInfo *e = &(*v)[v->size() - 1];
         e->pos = n->pos;
         float f = n->f48;
         e->f10 = f;
         e->f14 = n->f3c;
         e->kind = sub_419534(n->kind194);
         Point3F d = getTransform().p;
         d -= e->pos;
         e->dist = m_Point3F_lenf(&d);
      }
      id = sub_488cb0(prev, unk428, manager);
   }
   return &markers624;
}

// 0x4692b0 (GUESS 0.2): stores the two floats of a pending message and flags the update
// functional (2026-12-05, tables/functional.csv): try_func -S REGISTERS-ONLY, strict 81.8%: only the choice of registers differs from retail.
void Vehicle::sub_4692b0(float f, float g)
{
   flags5d0.set(0x20000);
   flagB20 = true;
   fB24 = g;
   fB28 = f;
}

// 0x4692dc (GUESS 0.2): on the server the marker object at +0xb1c is given the label "<pilot/default name> <text>" and the vehicle's team
// functional (2026-12-05, tables/functional.csv): try_func -S REGISTERS-ONLY, strict 86.8%: only the choice of registers differs from retail.
void Vehicle::sub_4692dc()
{
   SimManager *m;
   if (markerB1c && (m = manager))
   {
      if (m == SimGame::get()->getManager(SimGame::SERVER))
      {
         const char *name = (const char *)sub_46fca4(-1);
         if (!name)
            name = SimTagDictionary::getString(manager, 0x1fc77);
         const char *text = SimTagDictionary::getString(manager, 0x2003e);
         int len = strlen(text);
         char buf[0x50];
         sprintf(buf, "%s ", text);
         strncpy(buf + len + 1, name, 0x50 - (len + 2));
         ((ESNavMarker *)markerB1c)->setLabel(buf);
         ((ESNavMarker *)markerB1c)->setNavType(sub_4194f0(unk428));
         ((ESNavMarker *)markerB1c)->setTeamMask(unk428);
      }
   }
}

// 0x4693b8 (GUESS 0.2): makes the marker object at +0xb1c when there is none (added to the manager), gives it its label and moves it to this vehicle's transform; the position is the given point on the terrain unless `exact`
// is set; `announce` also sends the marker to this vehicle's client
static inline PlayerManager *findPM(SimManager *m) { return dynamic_cast<PlayerManager *>(m->findObject(0x273)); }   // as in actionCoordinator.cpp, chatScheduler_p*.cpp (GUESS: an inline helper)

void Vehicle::sub_4693b8(bool announce, bool exact, Point2F where)
{
   if (!markerB1c)
   {
      markerB1c = new NavMarker;
      manager->addObject((SimObject *)markerB1c);
      deleteNotify((SimObject *)markerB1c);
   }
   sub_4692dc();
   ((ESNavMarker *)markerB1c)->setEnabled(true);   // 0x488e48 (as vehicle_m5f.cpp)
   SimObjectTransformEvent ev;
   ev.tmat = getTransform();
   if (!exact)
   {
      ev.tmat.p.x = where.x;
      ev.tmat.p.y = where.y;
      ev.tmat.p.z = 0;
      SimTerrain *ter = dynamic_cast<SimTerrain *>(manager->findObject(8));
      CollisionSurface info;
      if (ter->getSurfaceInfo(where, &info))
         ev.tmat.p.z = info.position.z;
   }
   ((SimObject *)markerB1c)->processEvent(&ev);
   if (announce)
   {
      ESNavMarkerEvent::post(manager, (ESNavMarker *)markerB1c, &findPM(manager)->findClient(this)->id, true);   // 0x489610 (as vehicle_m5f.cpp)
   }
}

// 0x469530 (retail name Vehicle::orderChanged, as vehicleOrders.h): drops the marker object at +0xb1c (the order marker)
void Vehicle::orderChanged()
{
   if (markerB1c)
   {
      clearNotify((SimObject *)markerB1c);
      manager->deleteObject((SimObject *)markerB1c);
      markerB1c = 0;
   }
}

// 0x469560 (GUESS 0.2): writes the flag "unk70c is set", its 10 bits (less 0x800) and the 2-bit unk708
void Vehicle::sub_469560(BitStream *stream)
{
   if (stream->writeFlag(unk70c != 0))
   {
      int w = unk70c;
      w -= 0x800;
      stream->writeInt(w, 10);
   }
   stream->writeInt(unk708, 2);
}

// 0x4695b0 (GUESS 0.2): the reader twin of 0x469560; ends with sub_46963c
void Vehicle::sub_4695b0(BitStream *stream)
{
   if (stream->readFlag())
      unk70c = stream->readInt(10) + 0x800;
   else
      unk70c = 0;
   unk708 = stream->readInt(2);
   ((Obj604 *)this)->sub_46963c(unk70c, unk708);
}

// 0x46963c (GUESS 0.2; declared as Obj604::sub_46963c, which vehicle_m3.cpp calls on a vehicle: `this` is a Vehicle): the pilot message of a kind (0 own order, 1 cancel, 2 hold, 3 attack) for a controlling object
// `id`. The server stores the kind and id, flags the update and sets the systems active or not; a client announces the message (with the player's name when id is a player)
void Obj604::sub_46963c(int id, int mode)
{
   char buf[256];
   if (SimGame::get()->getManager(SimGame::SERVER) == asVehicle(this)->getManager())
   {
      asVehicle(this)->unk708 = mode;
      asVehicle(this)->unk70c = id;
      asVehicle(this)->setMaskBits(0x40000);
      if (asVehicle(this)->isFlagged())
      {
         if (mode == 3)
            asVehicle(this)->nav->sub_42d834(true);
         if (asVehicle(this)->flags714 & 0x180)
         {
            switch (mode)
            {
            case 3:
               if (asVehicle(this)->flags714 & 0x80)
                  asVehicle(this)->probe3e4.sub_40e5d0(true, &asVehicle(this)->obj9c8);
               if (asVehicle(this)->flags714 & 0x100)
                  asVehicle(this)->probe3fc.setActive(true, &asVehicle(this)->obj9c8);
               break;
            case 1:
               if (asVehicle(this)->flags714 & 0x80)
                  asVehicle(this)->probe3e4.sub_40e5d0(false, &asVehicle(this)->obj9c8);
               if (asVehicle(this)->flags714 & 0x100)
                  asVehicle(this)->probe3fc.setActive(false, &asVehicle(this)->obj9c8);
               break;
            }
         }
      }
   }
   else if (id != 0 && id != 0x800)
   {
      SimManager *m = asVehicle(this)->getManager();
      dynamic_cast<PlayerManager *>(m->findObject(0x273))->findClient(id);
      int msg = 0;
      switch (mode)
      {
      case 0:
         SimTagDictionary::getString(0x20026);
         if (asVehicle(this)->list31c.size() < 1)
         {
            msg = 0x72c1d;
            asVehicle(this)->unk968 = id;
         }
         break;
      case 1:
         SimTagDictionary::getString(0x20027);
         if (id == asVehicle(this)->unk968)
         {
            asVehicle(this)->unk968 = 0;
            asVehicle(this)->flag964 = 0;
         }
         break;
      case 2:
         SimTagDictionary::getString(0x20028);
         if (!asVehicle(this)->flag964)
         {
            asVehicle(this)->unk968 = id;
            msg = 0x72c1a;
            asVehicle(this)->flag964 = 1;
         }
         break;
      case 3:
         if (asVehicle(this)->timer91c.getElapsed() < 3.0f)
            return;
         asVehicle(this)->timer91c.reset();
         SimTagDictionary::getString(0x20029);
         msg = 0x72c19;
         break;
      }
      asVehicle(this)->announce(msg, 0);
   }
   else
   {
      int msg = 0;
      switch (mode)
      {
      case 0:
         SimTagDictionary::getString(0x2002a);
         if (asVehicle(this)->list31c.size() < 1)
         {
            asVehicle(this)->unk968 = -1;
            msg = 0x72c1d;
         }
         break;
      case 1:
         SimTagDictionary::getString(0x2002b);
         if (id == asVehicle(this)->unk968)
         {
            asVehicle(this)->unk968 = 0;
            asVehicle(this)->flag964 = 0;
         }
         break;
      case 2:
         SimTagDictionary::getString(0x2002c);
         if (!asVehicle(this)->flag964)
         {
            asVehicle(this)->unk968 = -1;
            asVehicle(this)->flag964 = 1;
            msg = 0x72c1a;
         }
         break;
      case 3:
         if (asVehicle(this)->timer91c.getElapsed() < 3.0f)
            return;
         asVehicle(this)->timer91c.reset();
         SimTagDictionary::getString(0x2002d);
         msg = 0x72c19;
         break;
      }
      asVehicle(this)->announce(msg, 0);
   }
}

// 0x46a4fc (retail name Vehicle::onRemove, slot 4): lets go of the weapons (a server removes them through an empty list), the child part, the name, the team marker, the effect handle and the marker object
void Vehicle::onRemove()
{
   sub_46fe20();
   if (weapons)
   {
      clearNotify(weapons);
      if (weapons->getManager())
      {
         WeaponList wl;
         memset(&wl, 0, 13);
         wl.count = (char)weapons->mounts.size();
         weapons->applyList(&wl);
         weapons->deleteObject();
      }
      else
         delete weapons;
      weapons = 0;
   }
   if (part69c)
      clearNotify((SimObject *)part69c);
   part69c = 0;
   delete [] (char *)name59c;   // retail 0x46a59a calls operator delete[] 0x44854c (multi_resolve.py, 2026-11-29)
   name59c = 0;
   if (flag20b)
      removeFromSet(0xe);
   delete marker218;
   marker218 = 0;
   if (markerB1c)
      manager->deleteObject((SimObject *)markerB1c);
   if (effectHandle5c0)
   {
      Sfx::Manager *fx = Sfx::Manager::find(manager);
      if (fx)
      {
         fx->selectHandle((SFX_HANDLE) effectHandle5c0);
         fx->stop();
         fx->release();
      }
      effectHandle5c0 = 0;
   }
   if (gSaveGame.flag16f0 && controlType == 0x801)   // 0x74d85c (was the stand-in hudExtra)
      sub_42d8b8();
   SimContainer::onRemove();
}

// 0x46a654 (retail name Vehicle::onGroupAdd, slot 6): on a client, a remote-controlled vehicle that is a ghost becomes "player" (the former one "oldPlayer") and the camera is focused on it
void Vehicle::onGroupAdd()
{
   if (isFlagged())
   {
      if (manager != SimGame::get()->getManager(SimGame::SERVER) && isGhost())
      {
         SimGroup *ghosts = (SimGroup *)manager->findObject("GhostGroup");
         SimObject *old = manager->findObject("player");
         if (!old && ghosts)
            old = ghosts->findObject("player");
         if (old)
            old->assignName("oldPlayer");
         assignName("player");
         ((ActionCoordinator *)manager->findObject(ActionCoordinatorId))->onGameStart();
         Console->evaluate("focusCamera(\"player\");", false, 0, 0);
      }
   }
}

// 0x46a71c (retail name Vehicle::onDeleteNotify, slot 8): clears the references to the deleted object; when it was the controlling object the server sends itself an order event 2 (clear), a client drops the target
void Vehicle::onDeleteNotify(SimObject *obj)
{
   SimContainer::onDeleteNotify(obj);
   if (obj == (SimObject *)unk604)
   {
      if (SimGame::get()->getManager(SimGame::SERVER) == manager && isFlagged())
      {
         IssueOrderEvent ev;
         ev.playSound = true;
         ev.order = 2;
         ev.targetId = 0;
         ev.param = 0;
         ev.speed = 0;
         processEvent(&ev);
      }
      else
      {
         setTarget(0);
         if (isFlagged() && obj0af8.sub_40dee4())
            aimBlock.flag475 = 1;
      }
   }
   else if (obj == (SimObject *)terrain)
   {
      terrain = 0;
      pos5dc.terrain = 0;
   }
   else if (obj == (SimObject *)weapons)
      weapons = 0;
   else if (obj == (SimObject *)part69c)
   {
      xform2 = part69c->xf94;
      part69c = 0;
   }
   if (obj == (SimObject *)markerB1c)
      markerB1c = 0;
   if (nav)
      nav->sub_42a4b4(obj);
}
