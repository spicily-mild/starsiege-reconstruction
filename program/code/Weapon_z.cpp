// Reconstruction (partial file z, Starsiege-only; WeaponArray/Weapon second pass wd_weapon, 2026-12-03). Retail 1.000 0x498080: Weapon::unloadShape
// (vtable slot 24; name from Weapon.h). Weapon file B (Weapon_c.cpp; bounds in Weapon_p1.cpp). Names are GUESSES (Weapon.h).
// Evidence: ResourceManager::unlock(obj, 0) on [+0x6c] and [+0x88] (obj+0x40 is the manager: Resource<T>::unlock, Tribes resManager.h),
// then virtual deletes (slot 0, flag 3) of the instance at +0x70 and of the two flash shapes at +0x250/+0x254 (fxRenderImage
// translucentShape/nonTranslucentShape at +0x80/+0x84), then WeaponEffectList::remove (0x49a618) and the loaded flag cleared.
// The Weapon members shapeRes/flashRes are declared TSShape* in Weapon.h but retail's are Resource<TS::Shape> (a ResourceObject*):
// reached here through a reference cast (header request: Resource<TS::Shape> shapeRes, flashRes).
#include "Weapon.h"
#include <resManager.h>

void Weapon::unloadShape()
{
   if (!loaded)
      return;
   if (!noShape)
   {
      ((Resource<TS::Shape> &)shapeRes).unlock();
      if (shapeInst)
         delete shapeInst;
   }
   if (data->hasFlash)
   {
      ((Resource<TS::Shape> &)flashRes).unlock();
      if (image.translucentShape)
         delete image.translucentShape;
      if (image.nonTranslucentShape)
         delete image.nonTranslucentShape;
   }
   if (effects)
      effects->remove(this);
   effects = 0;
   loaded = false;
}
