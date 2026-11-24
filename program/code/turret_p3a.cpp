// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x442ee8-0x442f84: shapeFlagsChanged override). Names are GUESSES (turret_p.h).
#include "turret_p.h"

// 0x442ee8 (vtable slot 56): on the server, when the shape is flagged, every mounted weapon is detached and removed
void Turret::shapeFlagsChanged()
{
   StaticShape::shapeFlagsChanged();   // was ((StaticShape *)this)->... on the stand-in
   SimManager *m = manager;
   if (m != 0)
   {
      if (m == SimGame::get()->getManager(SimGame::SERVER) && testShapeFlag(2))
      {
         for (int i = 0; i < def->mountCount; i++)
         {
            Weapon *w = weapons->getWeapon(i);
            if (w != 0)
            {
               detachMount(i, 0);
               weapons->removeAt(i);
            }
         }
         setMaskBits(0x100000);
      }
   }
}
