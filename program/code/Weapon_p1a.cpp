// Partial file p1a: fire 0x495354 and (2026-12-04, c137_trig: one early return, exact) trigger 0x49545c; text 0x495354-0x49551d.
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
// The first literal run ends at 0x6c7744, one byte past a dword boundary in retail (the "Can't mount" literal continues it), so
// the part 0x4943d0-0x495794 cannot be cut before applyList (0x495794) either; applyList is not exact yet, hence the whole first
// part is not swapped (see "Status" below).
//
// Status (retail 1.000, this file, 78 functions incl. WeaponGroup, setCurrentMode and the collide function): 47 exact or exact but call targets (second pass: updateGroupTime and setCurrentMode now exact; canFire is 82 B like retail with `getWeapon(i)` but differs),
// the rest DIFF. Not exact: canFire (inline Weapon::isReady materialises a bool and keeps the Vector size in memory), fire and trigger
// (the inline cooldownReady keeps its redundant test in retail; ours drops it), fireGroup, applyList (functional since 2026-11-20, tables/functional.csv:
// only the scratch registers of its last condition rotate), getList, getTotalMass/Mass (this stays in eax), getMaxTechLevel, readSelection,
// writeSelection, readIds, onRemove, processEvent, processQuery, selectInitial, selectBest, inspectRead, inspectWrite
// (all close, register or branch order), WeaponGroup::next/prev, command (jump table order), updateEffects, getMaxRange, removeMultiplier,
// setMultiplier and collide. Not written: the template instances and descriptors come from the compiler.
#include "Weapon.h"
#include "vehicle_p.h"             // Vehicle (W-060: was the stub in Weapon.h)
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

// part: WeaponArray::fire only (0x495354), single-function partial file; rest of Weapon_p1 is not exact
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
