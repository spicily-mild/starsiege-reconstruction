// Reconstruction (partial file of the third Tank file "file C"; retail 1.000 0x433d9c, 1,688 B with its float pool 0x434410-0x434430; the next
// function 0x434434 is tank_vj3.cpp). Names GUESSES (0.3). Herc twin 0x49d620 (hercf_w9_p7.cpp, functional): this is its shape without the
// power key, the animation-thread test and the final clamps of the speed.
// The throttle / speed step of a Tank: for a ghost (flag word +0x4c bit 1) the speed fraction (+0x4f0) is moved towards 1 / -1 by the step
// time; otherwise it comes from the navigator (AI) or the throttle axis, is scaled by the booster and the movement input, and drives the
// target speed (+0xc90) and, through the rate sub-object at +0x374, the acceleration (+0xc98) that the speed (+0x500) follows.
// Views: the Tank header holds +0x374.., +0x3a8, +0xad0 and the definition's +0x78/+0x80/+0x194/+0x198 as padding or as other types
// (VehicleDef::slotsTail covers +0x194/+0x198); sources.py SpdSub/BoosterState: only the Herc twin's view header and vehicle_p.h (BoosterState).
// STATE (183rd, lead): DIFF at the stop rule, strict 96.7%, try_func -S 99.8% (1,692 B against 1,688). Left: retail builds the navigator's mode-4
// flag directly in ebx (mov bl,1 / dec ebx); ours builds it in edx and copies it (mov ebx,edx), which also shifts the float pool by 4 B. What
// decided the rest: the ghost test and the +0x5d8 test are bool inlines (setne / and 1 / test dl), the ghost branch first; +0x714 is a raw mask
// test; navOn is the Herc twin's member inline (xor / inc, test al). Tried for the copy (3 rounds, 12 spellings: work list in PROGRESS_LOG 183rd):
// NavF::get(char &), an inline that sets the reference, navMode4 as bool / int / unsigned char, a short or int isMode4, the navigator pointer as a
// local declared first, through the member, the ternary inverted. Not swappable before 0x6b8f98 has a defining object either (aiManeuver data head).
#include "tank_p.h"

extern bool missionStarted;       // 0x6b764c (PlayerManager.cpp)
extern bool gFlag6b8f98;          // 0x6b8f98 (a byte global at the head of the aiManeuver file's data; name GUESS 0.1)

struct TSpdDef { char pad00[0xbc]; float fBc; };
struct TSpdPart { char pad00[0x1c]; float f1c; };
struct TSpdSub
{
   TSpdDef *def;                         // +0x374
   float  f04, f08, f0c, f10;            // +0x378 .. +0x384
   char   pad14[0x24 - 0x14];
   TSpdPart *part;                       // +0x398
   float  f28;                           // +0x39c
   float  getLimit() { if (!def) return 0.0f; return !part ? 0.0 : (part->f1c * f28 + 1.0f) * f04 * 0.5f; }
   float  rateA(float v) { if (!def) return 0.0f; float a = (v > 0.0f ? v : -v) * f08; float t = (1.0f - a) + a * def->fBc; return (part->f1c * f28 + 1.0f) * t * 0.5f * f0c; }
   float  rateB(float v) { if (!def) return 0.0f; float a = (v > 0.0f ? v : -v) * f08; float t = (1.0f - a) + a * def->fBc; return (part->f1c * f28 + 1.0f) * t * 0.5f * f10; }
};
struct TBoost { char pad0[4]; bool on; char pad5[3]; void *rec; char pad0c[0x14 - 0xc]; float getFactor(); };   // Vehicle +0xad0 (vehicle_p.h BoosterState)
struct TSpdDefV { char pad00[0x78]; float f78; char pad7c[4]; float f80; char pad84[0x194 - 0x84]; float f194, f198; };
struct TankM
{
   char  pad000[0x374];
   TSpdSub sub;                          // +0x374
   char  pad3a0[0x3a8 - 0x3a0];
   float f3a8;                           // +0x3a8
   char  pad3ac[0xad0 - 0x3ac];
   TBoost boost;                         // +0xad0
};
struct TNavF { float f0; char pad04[0xa4 - 4]; int a4; char isMode4() { char r = 1; if (a4 != 4) r--; return r; } };

struct TankW { char pad000[0x4c]; BitSet32 flags4c; char pad50[0x5d8 - 0x50]; BitSet32 flags5d8;
   bool isBit2() const { return flags4c.test(2); } bool isRemote() const { return flags5d8.test(1); } };   // inline bool tests in retail (setne / and 1 / test dl)

static inline TankM *mv(Tank *t) { return (TankM *)t; }
static inline TankW *wv(Tank *t) { return (TankW *)t; }
struct TankF : public Tank { char navOn() { short r = 0; if (nav->unkA4) r++; return r; } };   // inline in retail (as the Herc twin's navOn: xor / inc, then test al)

void Tank::sub_433d9c()
{
   char navMode4 = 0;
   if (wv(this)->isBit2())
   {
      unk4f0 = stepDelta * unkC8c + unk4f0;
      if (unk4f0 > 0.99f)
         unk4f0 = 1.0f;
      else if (unk4f0 < -0.99f)
         unk4f0 = -1.0f;
      unkC94 = unk4f0;
   }
   else
   {
      if (!(flags714.mask() & 0x800000) || manager->getCurrentTime() - unkCd8 >= 0.5f)
      {
         if (wv(this)->isRemote() || ((TankF *)this)->navOn())
         {
            TNavF *n = (TNavF *)nav;
            unk4f0 = (gFlag6b8f98 || !missionStarted) ? 0.0f : (navMode4 = n->isMode4(), n->f0);
            if (mv(this)->boost.rec && mv(this)->boost.on)
               unk4f0 = 1.0f;
            unkC94 = unk4f0;
         }
         else
         {
            if (mv(this)->boost.rec && mv(this)->boost.on)
               unk4f0 = 1.0f;
            else
            {
               Axis *a = axisB;
               unk4f0 = a->get() * a->scale;
            }
            float t = (unk9b0 + unk9ac) * 0.5f;
            unkC94 = (t < 1.0f ? t : 1.0f) * unk4f0;
            unkC94 = mv(this)->f3a8 * unkC94;
         }
      }
      else
         unkC94 = 0;
      if (!mv(this)->sub.def)
      {
         unk500 = 0;
         return;
      }
      float lim = mv(this)->sub.getLimit();
      if (mv(this)->boost.rec)
         lim = mv(this)->boost.getFactor() * lim;
      TSpdDefV *d = (TSpdDefV *)def;
      if ((unkC94 > d->f198 && unkC94 < d->f194) || !powered)
         unkC90 = 0;
      else if (unkC94 > 0.0f)
      {
         unkC90 = lim * unkC94;
         unkC90 = unkC90 > ((TSpdDefV *)def)->f78 ? unkC90 : ((TSpdDefV *)def)->f78;
      }
      else
      {
         unkC90 = -((TSpdDefV *)def)->f80 * unkC94;
         unkC90 = -((TSpdDefV *)def)->f78 > unkC90 ? unkC90 : -((TSpdDefV *)def)->f78;
         unkC90 = -lim < unkC90 ? unkC90 : -lim;
      }
      float dv = unkC90 - unk500;
      if ((dv > 0.0f ? dv : -dv) < 0.1)
      {
         unkC98 = 0;
         unk500 = unkC90;
      }
      else
      {
         float rate;
         if (unkC90 > unk500)
         {
            if (unkC94 > 0.0f)
               rate = mv(this)->sub.rateA(unk500);
            else
               rate = mv(this)->sub.rateB(unk500);
         }
         else if (unkC94 > 0.0f)
            rate = mv(this)->sub.rateB(unk500);
         else
            rate = mv(this)->sub.rateA(unk500);
         if (mv(this)->boost.rec)
            rate = mv(this)->boost.getFactor() * rate;
         float q = dv / (rate * stepDelta);
         if ((q > 0.0f ? q : -q) > 1.0f && !navMode4)
            unkC98 = q > 0.0f ? rate : -rate;
         else
            unkC98 = rate * q;
      }
      unkC9c = unk500;
      unk500 = unkC98 * stepDelta + unk500;
   }
}
