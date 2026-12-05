// Reconstruction (partial file p1b of the 1999 Weapon/WeaponArray file, retail 1.000 0x495794-0x495b25; Starsiege-only; names are GUESSES,
// see Weapon.h and the work file Weapon_p1.cpp): WeaponArray::applyList and getList (0x495af0, exact 2026-12-04, c137_glist; fireGroup 0x49557c before it
// is not exact). Data: "Can't mount %s on this hard point of %s", retail 0x6c7744-0x6c776c. 2026-12-04 (workflow wf_fe05d631-0e3,
// agent al_D): exact once the server block names the image as a block-local (VehicleRenderImage *ri); that alone set retail's
// scratch-register rotation in the last condition (was functional since 2026-11-20, 95.5%).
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
