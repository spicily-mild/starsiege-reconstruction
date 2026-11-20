// Reconstruction (partial file p11, Starsiege-only). Retail 1.000 from 0x4965e8: WeaponArray::getGroup .. nextInGroup (group selection)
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
