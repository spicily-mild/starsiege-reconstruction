// Reconstruction (partial file p7, Starsiege-only). Retail 1.000 from 0x495fc8: WeaponArray::clearAll, setWeaponAt, aimAll, updateAll, setupClient
// The functions are the exact ones of a contiguous run of Weapon_p1.cpp (read Weapon_p1.cpp for the file bounds and the evidence; all names
// are GUESSES); neighbours that do not match yet are only there.
#include "Weapon.h"
#include "vehicle_p.h"             // Vehicle (W-060: was the stub in Weapon.h)
#include <string.h>
#include <stdlib.h>

extern void detachMountedShape(TSShapeInstance *parent, WeaponMount *mount, TSShapeInstance *child);   // 0x4bc924 (GUESS 0.2)
extern void attachMountedShape(TSShapeInstance *parent, WeaponMount *mount, TSShapeInstance *child, const TMat3F &tm);   // 0x4bc858 (GUESS 0.2)

extern void animateDetail0(TSShapeInstance *s);   // 0x61e5b8 (TS::ShapeInstance::animateDetail)
extern WeaponData *findWeaponData(int id);        // 0x49839c (below)
extern void hudSetShape(void *hud, int slot, TSShapeInstance *s);    // 0x462f20 (GUESS 0.2)
extern void hudAdd(void *hud, WeaponHudItem *item);                   // 0x463460 (GUESS 0.2)
extern void hudRemove(void *hud, int slot);                           // 0x463164 (GUESS 0.2)
extern void flushWeaponEffects();
extern void notifyVehicle(void *unk598);                              // 0x482b60 (GUESS 0.1)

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
