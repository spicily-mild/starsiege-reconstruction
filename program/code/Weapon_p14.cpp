// Reconstruction (partial file p14, Starsiege-only). Retail 1.000 from 0x496d64: WeaponGroup constructor and members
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
