// Reconstruction (partial file p4, Starsiege-only). Retail 1.000 from 0x495520: WeaponArray::forceTrigger
// The functions are the exact ones of a contiguous run of Weapon_p1.cpp (read Weapon_p1.cpp for the file bounds and the evidence; all names
// are GUESSES); neighbours that do not match yet are only there.
#include "Weapon.h"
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
