// Reconstruction (partial file p5, Starsiege-only). Retail 1.000 from 0x495684: WeaponArray::addToHud
// The functions are the exact ones of a contiguous run of Weapon_p1.cpp (read Weapon_p1.cpp for the file bounds and the evidence; all names
// are GUESSES); neighbours that do not match yet are only there.
#include "Weapon.h"
#include "esDamage.h"
#include <string.h>
#include <stdlib.h>

extern void detachMountedShape(TSShapeInstance *parent, WeaponMount *mount, TSShapeInstance *child);   // 0x4bc924 (GUESS 0.2)
extern void attachMountedShape(TSShapeInstance *parent, WeaponMount *mount, TSShapeInstance *child, const TMat3F &tm);   // 0x4bc858 (GUESS 0.2)

extern void animateDetail0(TSShapeInstance *s);   // 0x61e5b8 (TS::ShapeInstance::animateDetail)
extern WeaponData *findWeaponData(int id);        // 0x49839c (below)
// 0x462f20 is Damage::addProfile (esDamage.h; was the stand-in free function hudSetShape(void *hud, int slot, TSShapeInstance *s), 151st)
extern void hudAdd(void *hud, WeaponHudItem *item);                   // 0x463460 (GUESS 0.2)
extern void hudRemove(void *hud, int slot);                           // 0x463164 (GUESS 0.2)
extern void flushWeaponEffects();
extern void notifyVehicle(void *unk598);                              // 0x482b60 (GUESS 0.1)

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
