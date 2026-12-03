// Reconstruction (partial file of the Herc, Starsiege-only; retail 1.000 0x4a27e0: setMode, slot 55; Tank twin 0x432328 in tank_p2.cpp). Names GUESSES.
#include "code/herc_qh.h"
#include "soundFX.h"
#include <m_mul.h>
#include "console.h"
#include <string.h>

extern void sub_49f438(Herc *self, bool a);   // 0x49f438 (Herc member in retail, GUESS 0.2; sets up the 0x1c-byte state block)

void Herc::setMode(int newMode)
{
   float prev = unkCf0;
   unkCf0 = manager->getCurrentTime();
   unk4f0 = 0;
   unkCd0 = 0;
   unk500 = 0;
   if (unkC54 != 0 && lVelocity.y != 0.0f)
   {
      unkC58 = 0;
      sub_49f438(this, true);
   }
   float zero = 0;
   lVelocity.z = min(zero, lVelocity.z);
   unkC58 = 2;
   if (SimGame::get()->getManager(SimGame::SERVER) != manager)
   {
      if (unkCf0 - prev > 1.7f)
      {
         Point3F v = lVelocity;
         v.x = -v.x;
         v.y = -v.y;
         v.z = -v.z;
         vfunc58(&v);
         switch (newMode)
         {
         case 2:
         case 3:
            {
               Point3F p;
               p.set();
               Sfx::Manager *fx = Sfx::Manager::find(manager);
               if (fx)
                  fx->playAt(0x706d8, xform, p);
            }
            break;
         case 4:
            {
               Point3F p;
               p.set();
               Sfx::Manager *fx = Sfx::Manager::find(manager);
               if (fx)
                  fx->playAt(0x706d7, xform, p);
            }
            break;
         }
      }
   }
   Vehicle::setMode(newMode);
}
