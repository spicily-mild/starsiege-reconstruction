// Reconstruction (part i of the Vehicle file B, Starsiege-only; retail 1.000 0x47d2c8-0x47d93c: aiSetMountInputs and aiRangeScale; all names are GUESSES, see vehicle_p.h).
// Evidence (vehai1, 2026-12-02): both are called only from aiFire / aiSetRange (vehicle_p2a.cpp); the Fire net's other inputs are the Range and Weapon Lock
//   that aiSetRange/aiSetReady write (loadFireAI registers Range, Weapon Lock, Weapon Ready, Fire); this function writes the Weapon Ready input as a mean of up to
//   five weights. sources.py found no Tribes relative (Tribes' Vehicle has no AI). Literals: 1.0f 0.1f 10.0f 0.01 0.0f 0.9999f (floats/double), 0.4L and 1/15 (long doubles), 2.0f.
#include "vehicle_p.h"
#include "Weapon.h"
#include <m_mul.h>
#include <m_dot.h>
#include <stdlib.h>

// 0x47d2c8 (GUESS name Vehicle::aiSetMountInputs, 0.3): the Weapon Ready input of mount `mount` (weapon `w`): 0 unless the weapon is ready and the mount has an aim;
// then the mean of the weights of range, cooldown, ammunition, reactor charge, the angle of the aim line and the time to arrive against the reload
void Vehicle::aiSetMountInputs(Weapon *w, int mount)
{
   mountAI[mount].weaponReady = 0;
   if (w)
   {
      // vehaip2i 2026-12-03: isReady() inlined with an int flag: 92.7% strict (isReady() call 91.1%); retail still tests dl after a join (mov edx,1 / test dl,dl)
      int r = 1;
      if (!w->ready || w->getManager()->getCurrentTime() < w->nextFireTime) r = 0;
      if (r && mountAI[mount].hasAim)
      {
         int n = 0;
         float sum = 0;
         float range = aiRangeScale(unk604);
         float f = 1.0f - range / w->projData->range;
         mountAI[mount].weaponReady = 0;
         if (flags5d8.test(0x80) && range > w->projData->minRange && range <= w->projData->range)
         {
            char cd = w->data->hasCooldown;
            if (cd)
            {
               bool cr = cd ? (w->data->cooldownTime <= w->getManager()->getCurrentTime() - w->cooldownTime) : false;
               if (!cr)
                  return;
               sum = f + sum;
               n++;
            }
            char ua = w->data->useAmmo;
            if (ua)
            {
               int am = w->ammo;
               if (am == 0)
                  return;
               n++;
               sum = (float)am / w->maxAmmo * f + sum;
            }
            int reactor = ua == 0;
            if (reactor)
            {
               if (w->getChargeFraction() < 0.1f && (flags714 & 0x8000) && timer8e8.getElapsed() < 10.0f)
               {
                  float a = obj9c8.sub_54cb44();
                  float b = obj9c8.sub_54ca58() * a;
                  if (a <= 0.01)
                     return;
                  if (!part0ab0.sub_40e204(&b, this, a, SimGame::get()->getManager(SimGame::SERVER) == manager))
                     return;
                  obj9c8.sub_54cabc(b / a);
               }
               if (f > 0.0f)
                  sum += w->getChargeFraction() * f;
               else
                  sum = f + sum;
               n++;
            }
            Point3F v1, v2;
            TMat3F tm;
            getEyeTransform(&tm);
            float len = (Point3F(tm.p) -= mountAI[mount].target).len();
            Point3F fwd(0, len, 0);
            m_mul(fwd, tm, &mountAI[mount].aim);
            v1 = mountAI[mount].aim;
            v1 -= tm.p;
            v2 = aimCenter;
            v2 -= tm.p;
            float dot = m_dot(v1, v2);
            float cosA = dot / (v1.len() * v2.len());
            if (cosA < 0.0f)
               sum = -10000.0f;
            float ang;
            if (cosA * cosA >= 0.9999f)
               ang = 0;
            else
               ang = m_sqrt(1.0f - cosA * cosA) * len;
            if (w->data->hasCooldown)
               sum = 1.0f - 0.033333333333333333333L * ang + sum;
            else
               sum = 1.0f - 0.4L * ang + sum;
            n++;
            float t34 = manager->getCurrentTime() - w->cooldownTime;
            float t38 = range / w->projSpeed;
            if (w->data->hasCooldown)
               t38 = 2.0f * t38 * (1.0f - f) + t38;
            float one = 1.0f;
            float q = t34 / t38;
            sum += min(one, q);
            n++;
            if (def->smooth)
            {
               if (cosA < 0.9999f)
                  sum = 0;
               else
                  sum = 1.0f;
            }
            else
               sum = sum / n;
            mountAI[mount].weaponReady = sum;
         }
      }
   }
}

// 0x47d8cc (GUESS name Vehicle::aiRangeScale): the distance to the object `o`, 0 without one. NOT exact (63-64% strict, -S 91.9%): retail keeps `this` and `o` in edi/ebp
// and both position addresses in ebx/esi (pushes four registers); tried here: named const Point3F references (63.2%), the temporary form below (64.0%).
float Vehicle::aiRangeScale(Obj604 *o)
{
   if (o)
   {
      Point3F d = o->getTransform().p;
      return (d -= getTransform().p).len();
   }
   return 0;
}
