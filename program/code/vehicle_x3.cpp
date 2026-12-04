// Reconstruction (part x2 of the Vehicle file A tail, Starsiege-only; retail 1.000 from 0x47a090: clearAmmo; a copy of the functions of vehicle_p1.cpp, which holds the
// file bounds, the evidence and the functions that are not exact; all names are GUESSES, see vehicle_p.h).
#include "vehicle_p.h"
#include <string.h>
#include <stdlib.h>
#include "console.h"
#include <m_base.h>
#include "simTagDictionary.h"
#include <stdarg.h>
#include <memstrm.h>
#include <stdio.h>
#include <m_trig.h>
#include <m_quat.h>
#include <m_euler.h>
#include "simPreLoadManager.h"
#include "code/projectile_rd.h"   // Projectile::findDef 0x4487dc (was the stand-in sub_4487dc, 2026-12-04)

// the vehicle lab compares limits rounded to a tenth (GUESS name; the constants 0.05, 10 and 0.1 are in retail's code segment after each function). Retail
// shows it as a macro: an inline function copies a float argument taken through a call result into a stack temporary, retail's code does not.
#define tenth(x) ((int)(((x) + 0.05f) * 10.0f) * 0.1L)
WeaponData *findWeaponData(int id);            // 0x49839c (was the stand-in sub_49839c, 2026-12-04; free function of weaponArray_p4.cpp)
CompRec *findComponent(int id);            // 0x4192a8 (GUESS name 0.3: the component record of an id, 0 when unknown)
const char *componentTypeLabel(unsigned mask);   // 0x419278 (compType_p1.cpp; was int sub_419278(int mask, float a, float b, float c): retail reads only eax, the three floats are the stack arguments of Damage::addPart; headers H-003 2026-11-30)
// 0x479da4 (retail name Vehicle::onPreLoad): preloads the vehicle's shapes (a fixed one, the definition's) and, for each weapon of the id list, its shapes, its
// effect's shapes and its sounds
void Vehicle::onPreLoad(SimPreLoadManager *plm)
{
   plm->preLoadTSShape(SimTagDictionary::getString(0x55d16), 0);
   if (def && def->shapeName[0])
      plm->preLoadTSShape(def->shapeName, 0);
   if (weapons)
   {
      WeaponList wl = weapons->sel;
      int i = 0;
      unsigned char *p = wl.ids;
      for (; i < wl.count; i++, p++)
         if (*p)
         {
            WeaponData *wd = findWeaponData(*p);
            if (wd->muzzleShape)
               plm->preLoadTSShape(wd->muzzleShape, 0);
            if (wd->transMuzzleShape)
               plm->preLoadTSShape(wd->transMuzzleShape, 0);
            FxData *fx = (FxData *)Projectile::findDef(wd->projectileId)   /* was sub_4487dc (stand-in), 2026-12-04 */;
            if (fx->shape1)
               plm->preLoadTSShape(fx->shape1, 0);
            if (fx->shape2)
               plm->preLoadTSShape(fx->shape2, 0);
            if (fx->hasSounds)
            {
               if (fx->sound1[0])
                  plm->preLoad(fx->sound1, 0);
               if (fx->sound2[0])
                  plm->preLoad(fx->sound2, 0);
            }
         }
   }
}
