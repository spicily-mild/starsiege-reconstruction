// Reconstruction (partial file p11 of weaponArray.cpp, weaparr run 2026-11-26). Retail 1.000 0x498b54: Weapon::fireProjectile (called by Weapon::handleMessage with
// the message number, and by 0x498a70 for each barrel whose delay is 0). The int parameter picks the muzzle entry. Names GUESSES.
#include "weaponArray_p.h"

// retail indexes the muzzle offsets with shl 4: the definition holds an array of 16-byte entries from +0x148 (GUESS 0.2; entry 0 is the one 0x49797c and
// 0x498914 use, WeaponData::shots in Weapon.h; the fourth float is a delay in seconds, 0x498a70 compares +0x154 + 16 * i with 0)

extern void weaponFireDirect(Weapon *w, TMat3F *tm, Point3F *pos, int arg5, float charge);                       // 0x498c40 (GUESS 0.2)
extern void weaponFireHoming(Weapon *w, TMat3F *tm, int target, Point3F *pos, int arg5, float charge, int arg4);   // 0x498f78 (GUESS 0.2)

// 0x498b54: makes the shot the request stored by fire() (target, speed, mode: +0x1b0..+0x1c8) asks for
void Weapon::fireProjectile(int index)
{
   TMat3F tm = *mount->getTransform();
   tm.preTranslate(data->shots[index].fireOffset);
   if (projData->flag90)
      weaponFireDirect(this, &tm, pendingTargetPtr, pendingSpeed, chargeFraction);
   else
      weaponFireHoming(this, &tm, pending1b0, pendingTargetPtr, pendingSpeed, chargeFraction, pending1c8);
}
