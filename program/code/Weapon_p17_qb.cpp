// Reconstruction (part Weapon_p17_qb, 152nd we_weapon). Retail 1.000 0x497750: WeaponCollisionImage::collide (slot 1; false without a shape instance, else SimCollisionTS3Image::collide).
#include "Weapon.h"
// 0x497750
bool WeaponCollisionImage::collide(SimCollisionImage *image, CollisionSurfaceList *list)
{
   if (shapeInst != 0)
      return SimCollisionTS3Image::collide(image, list);
   return false;
}
