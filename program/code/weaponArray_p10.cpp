// Reconstruction (partial file p10 of weaponArray.cpp, weaparr run 2026-11-26). Retail 1.000 0x498914: Weapon::fire (fireProjectile 0x498b54 is weaponArray_p11.cpp; 0x498a70 between them is not written yet) (the Weapon.h signature, GUESS 0.3). The mount
// transform is copied, the muzzle offset of the definition (+0x148, weaponArray_p.h) is rotated into it, and the shot is made by one of the two projectile
// functions 0x498c40 / 0x498f78 (not written yet: externs, GUESS names 0.2); a multi-shot definition (shotCount >= 2) only stores the request
// (+0x1b0..+0x1c8) and 0x498a70 fires it later.
#include "weaponArray_p.h"

extern void weaponFireDirect(Weapon *w, TMat3F *tm, Point3F *pos, int arg5, float charge);                       // 0x498c40 (GUESS 0.2)
extern void weaponFireHoming(Weapon *w, TMat3F *tm, int target, Point3F *pos, int arg5, float charge, int arg4);   // 0x498f78 (GUESS 0.2)
extern void weaponFireDelayed(Weapon *w);                                                                          // 0x498a70 (GUESS 0.2)

// 0x498914
bool Weapon::fire(int target, Point3F *pos, int arg5, int arg4)
{
   if (!data->useAmmo)
      chargeFraction = getChargeFraction();
   if (!canTrigger())
      return false;
   if (data->shotCount > 1)
   {
      pending1b0 = target;
      if (pos)
      {
         pendingTarget = *pos;
         pendingTargetPtr = &pendingTarget;
      }
      else
         pendingTargetPtr = 0;
      *(int *)&pendingSpeed = arg5;   // Weapon.h declares +0x1c4 float; retail copies the int argument bitwise (header change requested: int)
      pending1c8 = arg4;
      weaponFireDelayed(this);
   }
   else
   {
      TMat3F tm = *mount->getTransform();
      tm.preTranslate(((WeaponDataMuzzle *)data)->muzzle);
      if (projData->flag90)
         weaponFireDirect(this, &tm, pos, arg5, chargeFraction);
      else
         weaponFireHoming(this, &tm, target, pos, arg5, chargeFraction, arg4);
   }
   return true;
}
