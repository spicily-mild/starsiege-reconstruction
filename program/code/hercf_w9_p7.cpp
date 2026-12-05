// Reconstruction (partial file of the Herc float file 1; retail 1.000 0x49d620, 2,228 B). Names GUESSES (0.3).
// The throttle / speed step of a Herc: for a ghost (flag word +0x4c bit 2) the speed fraction (+0x4f0) is moved towards 1 / -1 by the step
// time; otherwise it comes from the navigator (AI) or the throttle axis, is scaled by the booster and the movement input, and drives the
// target speed (+0xcd0) and, through the rate sub-object at +0x374, the acceleration (+0xcd8) that the speed (+0x500) follows within the
// definition's limits. Tank twin 0x433d9c (not written). No sources.py hit for the layout beyond herc_p.h / vehicle_p.h (BoosterState).
// STATE: functional (REGISTERS-ONLY: try_func.py -S 100%, strict 97.2%; size 2,228 B exact, 604 insns). What decided it: the +0x374 object is embedded
// (lea) with three inline rate functions (SpdSub); navOn() is `char f() { short r = 0; if (nav->unkA4) r++; return r; }` (a short variable gives
// xor reg / inc, then `test al`); NavF::isMode4 `char r = 1; if (a4 != 4) r--;` (mov dl,1 / dec edx); the definition is reloaded at every use
// (dd()), the min/max are written out twice. Left: retail takes the first scratch register edx (global byte tests, the booster test uses eax
// then dl/al) where mine takes ecx/edx/ecx; the second navOn site has its flag in ecx and the navigator in eax in retail. Tried: a local for
// the navigator, comma vs if/else for the speed fraction (if/else gives 97.7% but stores 0 as an integer, the ternary has retail's fld/fstp),
// bool / int / unsigned char / short variants of navOn, a boosting() inline (96.0%).
// Not swappable: gFlag6b8f98 (0x6b8f98, a byte global read as `!gFlag6b8f98 && missionStarted`) is not defined by any recon object.
#include "hercf_w9_p.h"

void HercF9::sub_49d620()
{
   bool powerKey = false;
   char navMode4 = 0;
   if (wv()->isBit2())
   {
      unk4f0 = stepDelta * unkCcc + unk4f0;
      if (unk4f0 > 0.99f)
         unk4f0 = 1.0f;
      else if (unk4f0 < -0.99f)
         unk4f0 = -1.0f;
      unkCd4 = unk4f0;
      isPoweredBit();
   }
   else
   {
      if (manager->getCurrentTime() - xv()->tCf0 > 0.5f)
      {
         if (isFlagged() || navOn())
         {
            NavF *n = nv();
            unk4f0 = (gFlag6b8f98 || !missionStarted) ? 0.0f : (navMode4 = n->isMode4(), n->f0);
            if (mv()->boost.rec && mv()->boost.on)
               unk4f0 = 1.0f;
            unkCd4 = unk4f0;
            unkCd4 = mv()->f3a8 * unkCd4;
         }
         else
         {
            if (mv()->boost.rec && mv()->boost.on)
               unk4f0 = 1.0f;
            else
            {
               Axis *a = axisB;
               unk4f0 = a->get() * a->scale;
            }
            float t = (unk9b0 + unk9ac) * 0.5f;
            unkCd4 = (t < 1.0f ? t : 1.0f) * unk4f0;
            unkCd4 = mv()->f3a8 * unkCd4;
            powerKey = flags5d0.test(0x20);
         }
      }
      else
         unkCd4 = 0;
      if (!mv()->sub.def)
      {
         unk500 = 0;
         return;
      }
      float lim = mv()->sub.getLimit();
      if (mv()->boost.rec)
         lim = mv()->boost.getFactor() * lim;
      if (!mv()->powered || (powerKey && !navOn()))
         tail()->fCd0 = 0;
      else
      {
         if (unkCd4 > dd()->f1a0 && unkCd4 < dd()->f19c)
            tail()->fCd0 = 0;
         else if (unkCd4 > 0.0f)
         {
            tail()->fCd0 = lim * unkCd4;
            tail()->fCd0 = tail()->fCd0 > dd()->f78 ? tail()->fCd0 : dd()->f78;
         }
         else
         {
            tail()->fCd0 = -dd()->f80 * unkCd4;
            tail()->fCd0 = -dd()->f78 > tail()->fCd0 ? tail()->fCd0 : -dd()->f78;
            tail()->fCd0 = -lim < tail()->fCd0 ? tail()->fCd0 : -lim;
         }
      }
      float dv = tail()->fCd0 - unk500;
      if ((dv > 0.0f ? dv : -dv) < 0.1 && mv()->thread->state == 1)
      {
         unkCd8 = 0;
         unk500 = tail()->fCd0;
      }
      else
      {
         float rate;
         if (tail()->fCd0 > unk500)
         {
            if (unkCd4 > 0.0f)
               rate = mv()->sub.rateA(unk500);
            else
               rate = mv()->sub.rateB(unk500);
         }
         else if (unkCd4 > 0.0f)
            rate = mv()->sub.rateB(unk500);
         else
            rate = mv()->sub.rateA(unk500);
         if (mv()->boost.rec)
            rate = mv()->boost.getFactor() * rate;
         float q = dv / (rate * stepDelta);
         if ((q > 0.0f ? q : -q) > 1.0f && !navMode4)
            unkCd8 = q > 0.0f ? rate : -rate;
         else
            unkCd8 = rate * q;
      }
      mv()->fCdc = unk500;
      unk500 = unkCd8 * stepDelta + unk500;
      if (unk500 > 0.0f)
      {
         if (tail()->fCd0 < 0.0f)
            unk500 = unk500 < lim ? unk500 : lim;
         else
         {
            unk500 = (unk500 > dd()->f78 ? unk500 : dd()->f78) < lim ? (unk500 > dd()->f78 ? unk500 : dd()->f78) : lim;
         }
      }
      else if (unk500 < 0.0f)
      {
         if (tail()->fCd0 > 0.0f)
         {
            unk500 = unk500 > dd()->f80 ? unk500 : dd()->f80;
         }
         else
         {
            unk500 = (-dd()->f78 > unk500 ? unk500 : -dd()->f78) > dd()->f80 ? (-dd()->f78 > unk500 ? unk500 : -dd()->f78) : dd()->f80;
            unk500 = -lim < unk500 ? unk500 : -lim;
         }
      }
   }
}
