// Reconstruction (partial file p3 of weaponArray.cpp, weaparr run 2026-11-26). Retail 1.000 0x49797c: Weapon::processQuery
// (0x402: render image query 0x497b2c, 0x403: the light query). File bounds: Weapon_c.cpp (second 1999 file 0x497958-0x49a00c).
#include "weaponArray_p.h"

extern bool weaponRenderQuery(Weapon *w, SimQuery *q);   // 0x497b2c (GUESS 0.2: Weapon member in the 1999 source, not yet written)

// 0x49797c
bool Weapon::processQuery(SimQuery *query)
{
   WeaponLightQuery *q = (WeaponLightQuery *)query;
   switch (q->type)
   {
      case 0x402:
         return weaponRenderQuery(this, q);
      case 0x403:
      {
         TMat3F tm = *mount->getTransform();
         tm.preTranslate(((WeaponDataMuzzle *)data)->muzzle);
         WeaponLightView *l = (WeaponLightView *)light;
         l->wpos = tm.p;
         l->flag4 = false;
         weaponLightReply(q, light);
         return true;
      }
   }
   return SimObject::processQuery(q);
}
