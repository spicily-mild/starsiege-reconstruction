// Reconstruction (Starsiege-only; the work file for 0x4943d0-0x497760, compiled and compared function by function, NOT swapped as
// a whole: the exact runs are swapped as the partial files Weapon_p2.cpp ... Weapon_p23.cpp, each holding contiguous functions of
// this file). Retail 1.000. Names are GUESSES (confidence 0.3-0.5), see Weapon.h.
//
// File bounds (evidence). The first function of this 1999 file is 0x4943d0 (WeaponMount::setShape): the swapped file before it
// (ESBeam2, 0x493170) ends there (0x494250 + 384 B = 0x4943d0). The file runs to the end of its communal block: the Vector<WeaponMount>
// and Vector<Weapon*> template instances (0x4974a0-0x497630), the type descriptors of WeaponArray and WeaponCollisionImage
// (0x49766c, 0x4976c8) and WeaponCollisionImage's implicit virtuals (destructor 0x497728, collide 0x497750). What follows at 0x497760
// is another file's descriptor data and small accessors (0x4977b0-0x4978a4: ESBeam-like getters), so the Weapon functions
// 0x497958-0x49a00c (Weapon_c.cpp) are a second 1999 file (the vtables show it too: WeaponArray 0x6c77c8 and WeaponCollisionImage
// 0x6c7838 are together at 0x6c77c8-0x6c785c, Weapon's is at 0x6c793c). Data: literals "" (shared, 0x6c7737), coll0, head0 (0x495174, 0x495280),
// "Can't mount ..." (0x495794), "$Client::..." and "true"/"false" (0x496f88): 0x6c7737-0x6c77bc, then the WeaponArray vtable.
// The first literal run (".sae" of simAction.h, "", coll0, head0: 0x6c7732-0x6c7744) ends ON a dword (an older note here said one byte
// past it); since 2026-12-04 0x4943d0-0x495326 is the part Weapon_p0.cpp and applyList the part Weapon_p1b.cpp.
//
// Status (retail 1.000, this file, 78 functions incl. WeaponGroup, setCurrentMode and the collide function): 47 exact or exact but call targets (second pass: updateGroupTime and setCurrentMode now exact; canFire is 82 B like retail with `getWeapon(i)` but differs),
// the rest DIFF. Not exact (canFire and applyList exact since 2026-12-04): fire and trigger
// (the inline cooldownReady keeps its redundant test in retail; ours drops it), fireGroup, getList, getTotalMass/Mass (this stays in eax), getMaxTechLevel, readSelection,
// writeSelection, readIds, onRemove, processEvent, processQuery, selectInitial, selectBest, inspectRead, inspectWrite
// (all close, register or branch order), WeaponGroup::next/prev, command (jump table order), updateEffects, getMaxRange, removeMultiplier,
// setMultiplier and collide. Not written: the template instances and descriptors come from the compiler.
#include "Weapon.h"
// #include "esDamage.h"   // 2026-12-04: vehicle_p.h declares the Damage/ESDamage view; both together do not compile, nothing here needs esDamage.h
#include "vehicle_p.h"             // Vehicle (W-060: was the stub in Weapon.h)
#include "vehicleRenderImage_p.h"   // VehicleRenderImage::clearSkinned (was notifyVehicle, 2026-12-04)
#include <string.h>
#include <stdlib.h>

// was extern void detachMountedShape(TSShapeInstance *parent, WeaponMount *mount, TSShapeInstance *child);   // 0x4bc924 (GUESS 0.2)   // (stand-in, 2026-12-04; real name above)
// was extern void attachMountedShape(TSShapeInstance *parent, WeaponMount *mount, TSShapeInstance *child, const TMat3F &tm);   // 0x4bc858 (GUESS 0.2)   // (stand-in, 2026-12-04; real name above)

// was extern void animateDetail0(TSShapeInstance *s);   // 0x61e5b8 (TS::ShapeInstance::animateDetail)   // (stand-in, 2026-12-04; real name above)
extern WeaponData *findWeaponData(int id);        // 0x49839c (below)
// 0x462f20 is Damage::addProfile (esDamage.h; was the stand-in free function hudSetShape(void *hud, int slot, TSShapeInstance *s), 151st)
extern void hudAdd(void *hud, WeaponHudItem *item);                   // 0x463460 (GUESS 0.2)
extern void hudRemove(void *hud, int slot);                           // 0x463164 (GUESS 0.2)
extern void flushWeaponEffects();
// was extern void notifyVehicle(void *unk598);                              // 0x482b60 (GUESS 0.1)   // (stand-in, 2026-12-04; real name above)

// 0x4943d0
void WeaponMount::setShape(TSShapeInstance *s)
{
   node = s->getShape().findNode(name);
   shapeInst = s;
}

// 0x4943ec
void WeaponMount::update()
{
   if (node != -1 && weapon)
      weapon->update();
}

// 0x494408: points the mount: copies the vehicle transform, clamps the two angles to the hard point's ranges and rotates aimMat
// by them in the order the hard point's type gives; the result goes to the weapon's shape instance, and the weapon is ready only
// when no angle was clamped or the caller forces it.
void WeaponMount::aim(float *angles, TMat3F *base, char force)
{
   if (node != -1 && weapon)
   {
      fixed = *base;
      bool inRange = true;
      aimMat.identity();
      if (!weapon->flag65)
      {
         float a = angles[0];
         if (a > info->maxAngleA)
         {
            a = info->maxAngleA;
            inRange = false;
         }
         else if (a < info->minAngleA)
         {
            a = info->minAngleA;
            inRange = false;
         }
         float b = angles[2];
         if (b > info->maxAngleB)
         {
            b = info->maxAngleB;
            inRange = false;
         }
         else if (b < info->minAngleB)
         {
            b = info->minAngleB;
            inRange = false;
         }
         switch (info->type)
         {
            case 0:
            case 4:
               aimMat.postRotateX(a);
               aimMat.postRotateZ(b);
               break;
            case 1:
               aimMat.postRotateX(-a);
               aimMat.postRotateZ(-b);
               break;
            case 2:
               aimMat.postRotateZ(-a);
               aimMat.postRotateX(b);
               break;
            case 3:
               aimMat.postRotateZ(a);
               aimMat.postRotateX(-b);
               break;
         }
      }
      if (!weapon->noShape)
      {
         TMat3F m = aimMat;
         weapon->shapeInst->offset = m;
      }
      bool r = inRange || force;
      weapon->ready = r;
      dirty = true;
      weapon->update();
   }
}

// 0x494dd0: the base rotation of the mount by its type (1: turned round, 2 and 3: a quarter turn to either side)
EulerF WeaponMount::getBaseRotation()
{
   switch (info->type)
   {
      case 1:
         return EulerF(0, M_PI, 0);
      case 2:
         return EulerF(0, -M_PI_2, 0);
      case 3:
         return EulerF(0, M_PI_2, 0);
   }
   return EulerF(0, 0, 0);
}

// 0x494e34
TMat3F WeaponMount::getLocalTransform()
{
   TMat3F m(getBaseRotation(), Point3F(0, 0, 0));
   m.postTranslate(info->position);
   return m;
}


// 0x494ee0: the world transform of the mount: the local transform times the vehicle node, the root delta, the fixed
// transform and the aimed rotation.
TMat3F *WeaponMount::getTransform()
{
   if (dirty)
   {
      dirty = false;
      TMat3F local(getBaseRotation(), Point3F(0, 0, 0));
      local.postTranslate(info->position);
      shapeInst->animateDetail(0);
      TMat3F t1, t2, t3;
      TMat3F nodeT = shapeInst->getTransform(node);
      m_mul(local, nodeT, &t1);
      m_mul(t1, shapeInst->fRootDeltaTransform, &t2);
      m_mul(t2, fixed, &t3);
      m_mul(aimMat, t3, &world);
      world.flags = 3;
   }
   return &world;
}

// 0x495058
WeaponMount::WeaponMount()
{
   info = 0;
   strcpy(name, "");
   dirty = true;
   weapon = 0;
   shapeInst = 0;
   fixed.identity();
   aimMat.identity();
   world.identity();
}

// 0x495174: puts a weapon on the mount (null: removes the one on it); the old weapon is returned in *old. A weapon whose level
// is higher than the hard point's is refused.
bool WeaponMount::setWeapon(Weapon *w, Weapon **old)
{
   if (w != 0 && w->data->size > info->level)
      return false;
   if (weapon)
   {
      if (shapeInst && !weapon->noShape)
         ((ESShapeInstance *)shapeInst)->RemovePluginObject(name, (ESShapeInstance *)weapon->shapeInst);   // was detachMountedShape(shapeInst, this, child) (stand-in, 2026-12-04): ESShapeInstance::RemovePluginObject 0x4bc924
      weapon->setMount(0);
   }
   *old = weapon;
   weapon = w;
   if (weapon)
      weapon->setMount(this);
   Weapon *cur = weapon;
   if (cur && !cur->noShape)
   {
      TSShapeInstance *si = shapeInst;
      if (si)
      {
         ((ESShapeInstance *)si)->AddPluginObject(name, (ESShapeInstance *)cur->shapeInst, getLocalTransform());   // was attachMountedShape(si, this, child, tm) (stand-in, 2026-12-04): ESShapeInstance::AddPluginObject 0x4bc858
      }
      image.shapeInst = weapon->shapeInst;
      image.collisionDetail = image.shapeInst->getShape().findDetail("coll0");
   }
   else
   {
      image.shapeInst = 0;
      image.collisionDetail = -1;
   }
   return true;
}

// 0x49526c
unsigned char WeaponMount::getWeaponId()
{
   if (weapon)
      return weapon->typeId;
   return 0;
}

// 0x495280: sets the hard point and the node name (a hard point without a name is the "head0" node)
void WeaponMount::setInfo(MountInfo *i)
{
   info = i;
   if (strlen(info->name) != 0)
      strcpy(name, info->name);
   else
      strcpy(name, "head0");
}


// 0x4952d4
bool WeaponArray::canFire(int i)
{
   // the size test returns at once (retail: cmp edx,[eax+0x60] / jl / xor eax,eax / ret), not through the getWeapon inline (2026-12-04)
   if (i >= mounts.size())
      return false;
   Weapon *w = mounts[i].weapon;
   return w && w->isReady();
}

// 0x495328
bool WeaponArray::groupReady()
{
   WeaponGroup *g = getGroup(curGroup);
   return manager->getCurrentTime() > g->nextTime;
}

// 0x495354: fires the weapon on a mount (a weapon with a cooldown only after it has run down, unless flagE5)
bool WeaponArray::fire(int i, int a, Point3F *p, int c, int b)
{
   if (i >= mounts.size())
      return false;
   Weapon *w = mounts[i].weapon;
   if (w == 0)
      return false;
   if (!flagE5 && w->usesCooldown())
   {
      if (!w->cooldownReady())
         return false;
   }
   if (w->usesCooldown())
   {
      if (!w->cooldownReady())
         c = 0;
   }
   if (!w->fire(a, p, c, b))
      return false;
   if (w->usesCooldown())
      w->stampCooldown();
   return true;
}

// 0x49545c
bool WeaponArray::trigger(int i, char force)
{
   if (i >= mounts.size() || i < 0)
      return false;
   Weapon *w = mounts[i].weapon;
   // one early return for the missing weapon and the cooldown test (c137_trig, 2026-12-04: retail has no final return; the nested
   // `if (w) {...} return false;` form was 98.6%)
   if (!w || (!flagE5 && w->usesCooldown() && (!w->cooldownReady() || !force)))
      return false;
   if (!w->trigger())
      return false;
   firedMask |= 1 << i;
   if (w->usesCooldown())
      w->stampCooldown();
   return true;
}

// 0x495520
bool WeaponArray::forceTrigger(int i)
{
   if (i >= mounts.size() || i < 0)
      return false;
   Weapon *w = mounts[i].weapon;
   if (w == 0)
      return false;
   if (!w->forceTrigger())
      return false;
   if (w->usesCooldown())
      w->stampCooldown();
   return true;
}

// 0x49557c: fires the current group: mode 0 one weapon (the next that can), 1 all, 2 only the current one
void WeaponArray::fireGroup(char force)
{
   if (groupReady())
   {
      WeaponGroup *g = getGroup(curGroup);
      int mode = g->mode;
      int cur = g->getCurrent();
      if (g->isMember(cur))
      {
         switch (mode)
         {
            case 0:
            {
               flagE5 = false;
               if (!trigger(cur, force))
               {
                  int n = g->next();
                  while (cur != n)
                  {
                     if (trigger(n, force))
                     {
                        updateGroupTime();
                        selectBest(force);
                        return;
                     }
                     n = g->next();
                  }
               }
               else
               {
                  updateGroupTime();
                  selectBest(force);
               }
               break;
            }
            case 1:
            {
               flagE5 = true;
               for (int k = 0; k < mounts.size(); k++)
               {
                  if (g->isMember(k))
                     trigger(k, 1);
               }
               break;
            }
            case 2:
               flagE5 = true;
               trigger(cur, 1);
               break;
         }
      }
   }
}

// 0x495684: adds the weapon on mount i to the HUD list (the shape first, when the weapon has one)
void WeaponArray::addToHud(int i, Weapon *w)
{
   if (!w->noShape)
      ((Damage *)hud)->addProfile(i + 1, (DamageShapeOwner *)w->shapeInst);
   WeaponHudItem *item = new WeaponHudItem;
   if (w->noShape)
      item->type = 0x44;
   else
      item->type = 0x36;
   WeaponMount *m = &mounts[i];
   item->slot = i + 0x38;
   item->id = m->info->id;
   item->unk10 = -1;
   item->weaponType = w->data->longNameTag;
   if (m->info->value > 0.0f)
      item->valueA = item->valueB = m->info->value;
   else
      item->valueA = item->valueB = w->data->damage;
   hudAdd(hud, item);
}


// 0x495794: makes the mounts carry the weapons of an id list (the first byte is the count; a mount whose id differs gets a new
// weapon, or none). Weapons that cannot be mounted are deleted again (with a console message).
void WeaponArray::applyList(WeaponList *list)
{
   SimObject *obj = manager->findObject(ownerId);
   Vehicle *owner = 0;
   if (obj)
   {
      BitSet32 t = obj->getType();
      if (t & SimVehicleObjectType)
         owner = (Vehicle *)obj;
   }
   for (int i = 0; i < ((list->count < mounts.size()) ? (int)list->count : mounts.size()); i++)
   {
      if (mounts[i].getWeaponId() != list->ids[i])
      {
         Weapon *neww = 0;
         if (list->ids[i] != 0)
         {
            neww = new Weapon(list->ids[i]);
            if (mounts[i].info->isShapeless())
               neww->setNoShape();
            manager->addObject(neww);
            neww->setOwner(ownerId);
            neww->attachToReactor(reactor);
            neww->setEffectList(effects);
         }
         Weapon *old;
         if (mounts[i].setWeapon(neww, &old))
         {
            if (old)
            {
               SimSet::removeObject(old);
               old->detachFromReactor(reactor);
               old->setOwner(0);
               manager->deleteObject(old);
               if (hud)
                  hudRemove(hud, i + 0x38);
            }
            if (neww)
            {
               addObject(neww);
               neww->setOwner(ownerId);
               neww->attachToReactor(reactor);
               if (hud)
                  addToHud(i, neww);
               if (multiplier != 1)
                  applyMultiplier(multiplier, neww);
               if (SimGame::get()->getManager(SimGame::SERVER) != manager)
               {
                  Vehicle *v = (Vehicle *)manager->findObject(ownerId);
                  if ((v->getType() & SimVehicleObjectType) && v->isFlag20())
                  {
                     // the image as a named block-local (al_D, 2026-12-04): this alone sets retail's scratch rotation in the last condition (old in eax, owner in ecx)
                     VehicleRenderImage *ri = (VehicleRenderImage *)v->image;
                     ri->clearSkinned();   // was notifyVehicle(v->image) (stand-in, 2026-12-04): VehicleRenderImage::clearSkinned 0x482b60
                  }
               }
            }
            if (old && !neww && owner && owner->isFlagged())
               SimMessageEvent::post(owner, 5);
         }
         else
         {
            if (neww)
            {
               neww->detachFromReactor(reactor);
               neww->setOwner(0);
               Console->printf("Can't mount %s on this hard point of %s", SimTagDictionary::getString(neww->data->longNameTag), obj->getName());
               manager->deleteObject(neww);
            }
         }
      }
   }
   if (owner)
      owner->recalcMass();
}

// 0x495af0
void WeaponArray::getList(WeaponList *out)
{
   // plain indexing (c137_glist, 2026-12-04; a walking pointer p++ was 88.5%)
   out->count = mounts.size();
   for (int i = 0; i < mounts.size(); i++)
      out->ids[i] = mounts[i].getWeaponId();
}

// 0x495b28
int WeaponArray::getCount()
{
   return size();
}

// 0x495b2c: the ammunition of every weapon that uses it (7 bits, or 15 when there is more than 127)
void WeaponArray::writeAmmo(BitStream *s)
{
   for (int i = 0; i < mounts.size(); i++)
   {
      Weapon *w = mounts[i].weapon;
      if (w && w->data->useAmmo)
      {
         int a = w->ammo;
         if (s->writeFlag(a >= 0x80))
            s->writeInt(a, 15);
         else
            s->writeInt(a, 7);
      }
   }
}

// 0x495bac
void WeaponArray::readAmmo(BitStream *s)
{
   for (int i = 0; i < mounts.size(); i++)
   {
      Weapon *w = mounts[i].weapon;
      if (w && w->data->useAmmo)
      {
         if (s->readFlag())
            w->ammo = s->readInt(15);
         else
            w->ammo = s->readInt(7);
      }
   }
}

// 0x495c58: the cost of the weapons of the selection (the client part of the loop does nothing in retail)
float WeaponArray::getTotalMass()
{
   float total = 0;
   if (isClient)
   {
      for (int i = 0; i < mounts.size(); i++)
      {
         Weapon *w = getWeapon(i);
         if (w)
            total += w->data->mass;
      }
   }
   else
   {
      if (hasSel)
      {
         WeaponList *l = &sel;
         unsigned char *p = l->ids;
         for (int i = 0; i < l->count; i++)
         {
            if (*p)
            {
               WeaponData *d = findWeaponData(*p);
               if (d)
                  total += d->mass;
            }
            p++;
         }
      }
   }
   return total;
}

// 0x495cf0
float WeaponArray::getTotalCombatValue()
{
   float total = 0;
   if (isClient)
   {
      for (int i = 0; i < mounts.size(); i++)
      {
         Weapon *w = getWeapon(i);
         if (w)
            total += w->data->combatValue;
      }
   }
   else
   {
      if (hasSel)
      {
         WeaponList *l = &sel;
         unsigned char *p = l->ids;
         for (int i = 0; i < l->count; i++)
         {
            if (*p)
            {
               WeaponData *d = findWeaponData(*p);
               if (d)
                  total += d->combatValue;
            }
            p++;
         }
      }
   }
   return total;
}

// 0x495d88
int WeaponArray::getMaxTechLevel()
{
   int best = 0;
   if (isClient)
   {
      for (int i = 0; i < mounts.size(); i++)
      {
         Weapon *w = getWeapon(i);
         if (w)
            best = max(w->data->techLevel, best);
      }
   }
   else
   {
      if (hasSel)
      {
         WeaponList *l = &sel;
         unsigned char *p = l->ids;
         for (int i = 0; i < l->count; i++)
         {
            if (*p && findWeaponData(*p))
               best = max(findWeaponData(*p)->techLevel, best);
            p++;
         }
      }
   }
   return best;
}

// 0x495e48
void WeaponArray::readSelection(StreamIO *s)
{
   unsigned char *count = &sel.count;
   hasSel = true;
   s->read(1, count);
   for (int i = 0; i < *count; i++)
      s->read(1, &count[i + 1]);
}

// 0x495e94
void WeaponArray::writeSelection(StreamIO *s)
{
   WeaponList list;
   if (!isClient)
   {
      if (!hasSel)
         list.count = 0;
      else
         list = sel;
   }
   else
      getList(&list);
   unsigned char n = list.count;
   s->write(1, &n);
   unsigned char *p = &list.count;
   for (int i = 0; p++, i < list.count; i++)
   {
      unsigned char b = *p;
      s->write(1, &b);
   }
}

// 0x495f30
void WeaponArray::writeIds(BitStream *s)
{
   for (int i = 0; i < mounts.size(); i++)
      s->writeInt(mounts[i].getWeaponId(), 8);
}

// 0x495f6c
void WeaponArray::readIds(BitStream *s)
{
   WeaponList list;
   list.count = mounts.size();
   unsigned char *p = list.ids;
   for (int i = 0; i < mounts.size(); i++)
   {
      *p = s->readInt(8);
      p++;
   }
   applyList(&list);
   if (!flagE7)
   {
      selectInitial();
      flagE7 = true;
   }
}

// 0x495fc8
void WeaponArray::clearAll()
{
   Weapon *old;
   for (int i = 0; i < mounts.size(); i++)
   {
      if (setWeaponAt(i, 0, &old) && old)
         manager->deleteObject(old);
   }
}

// 0x496000: puts a weapon on mount i (null: takes the weapon off); the old one is returned in *old
bool WeaponArray::setWeaponAt(int i, Weapon *w, Weapon **old)
{
   if (i < mounts.size())
   {
      if (w != 0 && mounts[i].info->isShapeless())
         w->setNoShape();
      if (mounts[i].setWeapon(w, old))
      {
         if (*old != 0)
         {
            SimSet::removeObject(*old);
            (*old)->detachFromReactor(reactor);
            (*old)->setOwner(0);
            if (hud)
               hudRemove(hud, i + 0x38);
         }
         if (w != 0)
         {
            addObject(w);
            if (hud)
               addToHud(i, w);
            w->setOwner(ownerId);
            w->attachToReactor(reactor);
            if (multiplier != 1)
               applyMultiplier(multiplier, w);
         }
         SimObject *o = manager->findObject(ownerId);
         if (o != 0 && (o->getType() & SimVehicleObjectType))
            ((Vehicle *)o)->recalcMass();
         return true;
      }
   }
   return false;
}

// 0x496128
void WeaponArray::aimAll(float *angles, TMat3F *base, char force)
{
   for (int i = 0; i < mounts.size(); i++)
      mounts[i].aim(angles, base, force);
}

// 0x496168
void WeaponArray::updateAll()
{
   for (int i = 0; i < mounts.size(); i++)
      mounts[i].update();
}

// 0x496190: client side setup (the vehicle's shape, the HUD list, the reactor and the owner id)
void WeaponArray::setupClient(TSShapeInstance *shape, void *h, int owner, void *r)
{
   isClient = true;
   hud = h;
   reactor = r;
   ownerId = owner;
   for (int i = 0; i < mounts.size(); i++)
      mounts[i].setShape(shape);
   if (hasSel)
   {
      applyList(&sel);
      selectInitial();
   }
}

// 0x496204
WeaponArray::WeaponArray() : SimSet(false)
{
   isClient = false;
   hasSel = false;
   flagE7 = false;
   ownObjects = true;
   curGroup = 0;
   firedMask = 0;
   flagE5 = true;
   effects = 0;
   multiplier = 1;
}

// 0x496284
void WeaponArray::setSelection(WeaponList *src)
{
   hasSel = true;
   sel = *src;
}

// 0x4962a0
WeaponArray::~WeaponArray()
{
   delete effects;
   effects = 0;
}

// 0x4962f0
void WeaponArray::removeObject(SimObject *obj)
{
   for (int i = 0; i < mounts.size(); i++)
   {
      if (obj == mounts[i].weapon)
      {
         Weapon *w = (Weapon *)obj;
         setWeaponAt(i, 0, &w);
         return;
      }
   }
   SimSet::removeObject(obj);
}

// 0x496330
void WeaponArray::onRemove()
{
   if (reactor != 0)
   {
      for (int i = 0; i < size(); i++)
         ((Weapon *)objectList[i])->detachFromReactor(0);
   }
   SimSet::onRemove();
}

// 0x496368
bool WeaponArray::processEvent(const SimEvent *ev)
{
   if (ev->type == 0x44a)
   {
      const WeaponArrayMountEvent *e = (const WeaponArrayMountEvent *)ev;
      if (e->weaponType == 0)
      {
         Weapon *old;
         if (setWeaponAt(e->mount, 0, &old) && old != 0)
            manager->deleteObject(old);
      }
      else
      {
         if (findWeaponData(e->weaponType))
         {
            Weapon *w = new Weapon(e->weaponType);
            manager->addObject(w);
            Weapon *old;
            if (!setWeaponAt(e->mount, w, &old))
               manager->deleteObject(w);
            else if (old != 0)
               manager->deleteObject(old);
         }
      }
      return true;
   }
   return SimSet::processEvent(ev);
}

// 0x496434
bool WeaponArray::processQuery(SimQuery *q)
{
   int type = q->type;
   if (type == 0x402)
   {
      for (int i = 0; i < mounts.size(); i++)
      {
         Weapon *w = mounts[i].weapon;
         if (w)
            w->processQuery(q);
      }
   }
   else
   {
      if (type == SimCollisionImageQueryType)
      {
         SimCollisionImageQuery *cq = (SimCollisionImageQuery *)q;
         int i;
         for (i = 0; i < mounts.size(); i++)
         {
            WeaponMount *m = &mounts[i];
            m->image.transform = *m->getTransform();
            cq->image[cq->count] = &m->image;
            cq->count++;
         }
         return true;
      }
      if (type == 0x492)
      {
         WeaponSetQuery *sq = (WeaponSetQuery *)q;
         return setWeaponAt(sq->mount, sq->weapon, &sq->old);
      }
   }
   return SimObject::processQuery(q);
}

// 0x4964f4: makes a mount for every hard point of the definition list and sets the groups up
void WeaponArray::configure(void *p)
{
   Vector<MountInfo> &list = *(Vector<MountInfo> *)p;   // Weapon.h: void * (W-060)
   for (int i = 0; i < list.size(); i++)
   {
      while (mounts.size() < list[i].index + 1)
      {
         mounts.increment();
         new (&mounts.last()) WeaponMount;
      }
      mounts[list[i].index].setInfo(&list[i]);
   }
   int g = 0;
   do
   {
      getGroup(g)->setCount(mounts.size());
      g++;
   } while (g < 4);
   getGroup(3)->mode = 2;
}

// 0x4965e8
WeaponGroup *WeaponArray::getGroup(int i)
{
   return &groups[i];
}

// 0x4965f8
Weapon *WeaponArray::getCurrentWeapon()
{
   int i = getGroup(curGroup)->getCurrent();
   if (i >= 0)
      return mounts[i].weapon;
   return 0;
}

// 0x49662c: after a group fired, the time at which it may fire again (the sum of the weapons' reload times over the square of
// their number; 0 for the other modes)
void WeaponArray::updateGroupTime()
{
   WeaponGroup *g = getGroup(curGroup);
   float now = manager->getCurrentTime();
   if (now >= g->nextTime)
   {
      if (g->mode == 0)
      {
         float sum = 0;
         int n = 0;
         for (int i = 0; i < mounts.size(); i++)
         {
            if (g->isMember(i))
            {
               Weapon *w = mounts[i].weapon;
               if (w)
               {
                  sum += w->getReloadTime();
                  n++;
               }
            }
         }
         if (n != 0)
         {
            float t = sum / ((float)n * (float)n) + now;
            g->nextTime = t;
         }
         else
         {
            float t2 = now;
            g->nextTime = t2;
         }
      }
      else
         g->nextTime = 0;
   }
}

// 0x4966fc
void WeaponArray::setCurrentMode(int m)
{
   WeaponGroup *g = getGroup(curGroup);
   int v = m;
   g->mode = v;
}

// 0x496714
int WeaponArray::getCurrentMode()
{
   WeaponGroup *g = getGroup(curGroup);
   return g->mode;
}

// 0x496724: the previous weapon of the current group that is there
void WeaponArray::prevInGroup()
{
   WeaponGroup *g = getGroup(curGroup);
   int start = g->getCurrent();
   g->prev();
   while (start != g->getCurrent() && getCurrentWeapon() == 0)
      g->prev();
   g->getCurrent();
}

// 0x496774
void WeaponArray::nextInGroup()
{
   WeaponGroup *g = getGroup(curGroup);
   int start = g->getCurrent();
   g->next();
   while (start != g->getCurrent() && getCurrentWeapon() == 0)
      g->next();
   if (!g->isMember(g->getCurrent()))
      g->setCurrent(-1);
   g->getCurrent();
}

// 0x4967e0: selects the first weapon that is in one of the three user groups
void WeaponArray::selectInitial()
{
   int i = 0;
   do
   {
      if (mounts.size() <= i)
      {
         getGroup(curGroup)->getCurrent();
         return;
      }
      if (getWeapon(i) != 0)
      {
         int g = 0;
         do
         {
            if (getGroup(g)->isMember(i))
            {
               curGroup = g;
               getGroup(g)->setCurrent(i);
               getGroup(g)->getCurrent();
               return;
            }
            g++;
         } while (g < 3);
      }
      i++;
   } while (true);
}

// 0x496870: the weapon of the current group that is ready first (or at once)
int WeaponArray::selectBest(char allowCooldown)
{
   WeaponGroup *g = getGroup(curGroup);
   g->next();
   int start = g->getCurrent();
   int k = 0;
   int n = mounts.size();
   float best = 1e+21f;
   int pick = start;
   if (0 < n)
   {
      do
      {
         int idx = (start + k) % n;
         if (g->isMember(idx))
         {
            Weapon *w = getWeapon(idx);
            if (w != 0 && (allowCooldown != 0 || !w->data->hasCooldown) && (!w->data->useAmmo || 0 < w->ammo))
            {
               float t = w->nextFireTime;
               if (w->data->hasCooldown)
               {
                  float c = w->data->cooldownTime + w->cooldownTime;
                  if (t < c)
                     t = c;
               }
               if (w->ready && t < g->nextTime)
               {
                  pick = idx;
                  break;
               }
               if (w->ready && t < best)
               {
                  best = t;
                  pick = idx;
               }
            }
         }
         k++;
      } while (k < n);
   }
   g->setCurrent(pick);
   return pick;
}

// 0x4969d4: reads back which weapon the inspector chose for each mount (the tag of the weapon type to the weapon id)
void WeaponArray::inspectRead(Inspect *inspector)
{
   WeaponList list;
   list.count = mounts.size();
   unsigned char *p = list.ids;
   int *counts = inspectCounts;
   int i = 0;
   do
   {
      if (mounts.size() <= i)
      {
         applyList(&list);
         return;
      }
      int n = *counts;
      int val;
      inspector->read(i + 0x3f805, val, n, (Inspect::SimTagValPair *)0);
      *p = 0;
      for (int j = 0; j < weaponDataCount; j++)
      {
         if (val == weaponDataList[j]->shortNameTag || val == weaponDataList[j]->longNameTag)
         {
            *p = weaponDataList[j]->id;
            break;
         }
      }
      i++;
      p++;
      counts++;
   } while (true);
}

// 0x496ad0: tells the inspector, for every mount, the weapon types that fit it
void WeaponArray::inspectWrite(Inspect *inspector)
{
   int *counts = inspectCounts;
   for (int i = 0; i < mounts.size(); i++)
   {
      Weapon *w = getWeapon(i);
      int cur;
      if (w == 0)
         cur = -1;
      else
         cur = w->data->longNameTag;
      bool found = false;
      Inspect::SimTagValPair *pairs = new Inspect::SimTagValPair[weaponDataCount + 5];
      pairs[0].tag = 0x1fc21;
      pairs[0].val = -1;
      int n = 1;
      Inspect::SimTagValPair *q = &pairs[1];
      for (int j = 0; j < weaponDataCount; j++)
      {
         WeaponData *d = weaponDataList[j];
         if ((mounts[i].info->type == 4 || d->loadName[0] != 0) && d->size <= mounts[i].info->level)
         {
            int tag = d->longNameTag;
            if (tag == cur)
               found = true;
            q->tag = tag;
            q->val = tag;
            n++;
            q++;
         }
      }
      if (!found && cur != -1)
      {
         pairs[n].tag = cur;
         pairs[n].val = cur;
         n++;
      }
      *counts = n;
      inspector->write(i + 0x3f805, cur, n, pairs);
      delete[] pairs;
      counts++;
   }
}

// 0x496c94
void WeaponArray::resetCooldowns()
{
   for (int i = 0; i < mounts.size(); i++)
   {
      Weapon *w = getWeapon(i);
      if (w && w->data->hasCooldown)
         w->stampCooldown();
   }
}

// 0x496ce4
bool WeaponArray::anyCooldownReady()
{
   int i = 0;
   do
   {
      if (mounts.size() <= i)
         return false;
      Weapon *w = getWeapon(i);
      if (w && w->data->hasCooldown)
      {
         if (w->cooldownReady())
            return true;
      }
      i++;
   } while (true);
}

// 0x496d64
WeaponGroup::WeaponGroup()
{
   current = 0;
   nextTime = 0;
   mode = 0;
   count = 0;
   for (int i = 0; i < 12; i++)
      mask[i] = true;
}

// 0x496d88
void WeaponGroup::setMember(int i, bool v)
{
   if (i < 12 && 0 <= i)
      mask[i] = v;
}

// 0x496d98
void WeaponGroup::toggle(int i)
{
   if (i < 12 && 0 <= i)
      mask[i] = !mask[i];
}

// 0x496db0
bool WeaponGroup::isMember(int i)
{
   if (i < 12 && 0 <= i)
      return mask[i];
   return false;
}

// 0x496dc0
void WeaponGroup::setCount(int n)
{
   count = n;
}

// 0x496dc4
int WeaponGroup::countMembers()
{
   int n = 0;
   for (int i = 0; i < count; i++)
   {
      if (isMember(i))
         n++;
   }
   return n;
}

// 0x496dec
void WeaponGroup::clear()
{
   int i = 0;
   bool *p = mask;
   do
   {
      *p = false;
      i++;
      p++;
   } while (i < 12);
}

// 0x496dfc
void WeaponGroup::setCurrent(int i)
{
   if (i >= 0 && i < count)
   {
      current = i;
      return;
   }
   current = -1;
}

// 0x496e14
int WeaponGroup::getCurrent()
{
   if (count <= 0)
      return current = -1;
   if (current < 0 || current >= count)
      current = 0;
   if (!isMember(current))
      next();
   return current;
}

// 0x496e58
int WeaponGroup::next()
{
   if (current < 0)
      current = 0;
   for (int k = 1; k <= count; k++)
   {
      if (mask[(current + k) % count])
         return current = (current + k) % count;
   }
   return current = -1;
}

// 0x496ea4
int WeaponGroup::prev()
{
   if (current < 0)
      current = 0;
   for (int k = 1; k <= count; k++)
   {
      if (mask[(count + current - k) % count])
         return current = (count + current - k) % count;
   }
   return current = -1;
}

// 0x496ef8
void WeaponArray::writeFiredMask(BitStream *s)
{
   s->writeInt(firedMask, 12);
   s->writeFlag(flagE5);
   firedMask = 0;
}

// 0x496f2c
void WeaponArray::readFiredMask(BitStream *s)
{
   firedMask |= s->readInt(12);
   flagE5 = s->readFlag();
}

// 0x496f88: console commands for the weapon selection; the HUD script variables are kept up to date through evaluatef
void WeaponArray::command(int id, float arg)   // (was (int, int unused, float), W-060: the callers load no ecx)
{
   switch (id)
   {
      case 0x7a122:
         if (getWeapon((int)arg) != 0)
         {
            curGroup = 3;
            getGroup(3)->setCurrent((int)arg);
         }
         break;
      case 0x7a123:
         if (arg >= 0.0f && arg < 3.0f)
         {
            curGroup = (int)arg;
            if (getCurrentWeapon() == 0)
               nextInGroup();
         }
         break;
      case 0x7a124:
         if (arg <= 0.0f)
            prevInGroup();
         else
            nextInGroup();
         break;
      case 0x7a125:
      {
         int g;
         if (arg <= 0.0f)
            g = curGroup + 2;
         else
            g = curGroup + 1;
         curGroup = g % 3;
         if (getCurrentWeapon() == 0)
            nextInGroup();
         break;
      }
      case 0x7a126:
         if (curGroup != 3)
         {
            WeaponGroup *gp = getGroup(curGroup);
            gp->mode = (gp->mode + 1) & 1;
            Console->evaluatef("$Client::WeaponGroup%dMode = %d;", curGroup, gp->mode);
         }
         break;
      case 0x7a127:
         if (arg >= 0.0f && arg < (float)mounts.size() && curGroup < 3)
         {
            WeaponGroup *gp = getGroup(curGroup);
            int idx = (int)arg;
            if (gp->isMember(idx))
               gp->setMember(idx, false);
            else
            {
               if (arg >= 0.0f && arg < (float)mounts.size())
               {
                  idx = (int)arg;
                  gp->setMember(idx, true);
                  gp->setCurrent(idx);
               }
            }
            idx = (int)arg;
            Console->evaluatef("$Client::Weapon%dInGroup%d = %s;", idx, curGroup, gp->isMember(idx) ? "true" : "false");
         }
         break;
   }
}

// 0x49720c
void WeaponArray::removeAt(int i)
{
   Weapon *old;
   setWeaponAt(i, 0, &old);
   if (old != 0)
      manager->deleteObject(old);
}

// 0x497230: the client switches the muzzle effects on or off (an argument near 1 means on)
void WeaponArray::updateEffects(float arg)   // (was (int, int, float), W-060: the callers load no edx/ecx)
{
   float d = arg - 1.0f;
   if (d * d < 1e-12f)
   {
      delete effects;
      effects = 0;
   }
   else
   {
      if (effects == 0)
      {
         effects = new WeaponEffectList;
         for (int i = 0; i < mounts.size(); i++)
         {
            Weapon *w = getWeapon(i);
            if (w)
               w->setEffectList(effects);
         }
      }
      effects->init(manager, arg);
   }
}

// 0x497310
float WeaponArray::getMaxRange()
{
   float best = 0;
   WeaponMount *m = &mounts[0];
   for (int i = 0; i < mounts.size(); i++)
   {
      Weapon *w = m->weapon;
      if (w)
      {
         float v = w->projData->range;
         best = max(best, v);
      }
      m++;
   }
   return best;
}

// 0x49736c
void WeaponArray::applyMultiplier(int m, Weapon *w)
{
   if (w != 0 && w->data->useAmmo)
   {
      w->maxAmmo = w->data->maxAmmo * m;
      int a = w->ammo;
      w->ammo = a + w->data->maxAmmo * (m - 1);
   }
}

// 0x4973b0
void WeaponArray::removeMultiplier(Weapon *w)
{
   if (w != 0 && w->data->useAmmo)
   {
      w->maxAmmo = w->data->maxAmmo;
      int a = w->ammo;
      a = a - w->data->maxAmmo * (multiplier - 1);
      w->ammo = (a > 0) ? a : 0;
   }
}

// 0x4973fc: switches the ammunition multiplier between 1 and another value (only from or to 1)
bool WeaponArray::setMultiplier(int m)
{
   if (multiplier == 1 && m != 1)
   {
      for (int i = 0; i < mounts.size(); i++)
         applyMultiplier(m, getWeapon(i));
      multiplier = m;
      return true;
   }
   else if (multiplier == 1 || m != 1)
      return false;
   else
   {
      for (int i = 0; i < mounts.size(); i++)
         removeMultiplier(getWeapon(i));
      multiplier = 1;
      return true;
   }
}

// 0x497750
bool WeaponCollisionImage::collide(SimCollisionImage *image, CollisionSurfaceList *list)
{
   if (shapeInst == 0)
      return false;
   return SimCollisionTS3Image::collide(image, list);
}
