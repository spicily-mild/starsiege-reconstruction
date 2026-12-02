// Reconstruction (partial file p40 of the AI pilot maneuver file, Starsiege-only; retail 1.000 0x428d34, 1288 B, ret 4). Names are GUESSES (0.2).
// The look-ahead of the avoid steps 0x4270b8 / 0x42752c: true when the way is blocked. t (at least 10 time units) scales the probe length (2 or 4 times it,
// goal.unk50 picks). A straight probe ahead (st100.unk168 grows by 1 and wraps to 0.1 above self.unk10f: the probe height) is tried first through 0x428668;
// when it hits, the hit is kept in st100 +0x128 (ptr104 points to it, bit 4 set) and the answer is true. Otherwise the bits of st100 +0x100 tell which side
// was blocked last time (0x10/0x8/0x80 left, 0x40/0x20/0x200 right) and a probe to that side is made: a ray starting half a width out, one width wide
// (+-2 * width), t * 2 long, once at the height of the pilot (then 0x428668's flag is 1) and once at 0.1 (flag 0). Results go to bits 9/0x11 (left) and
// 0x22/0x42 (right) of st100.unk100 with 0x80/0x100 (left) and 0x200/0x400 (right) as "probed" marks. If both sides were blocked, the side whose hit
// is nearer than the other by less than one unit decides which record ptr104 gets; one side only: that side's record; none: false.
#include "aiManeuver_p.h"

bool Navigator::sub_428d34(float t)
{
   NavRay ray;
   if (unk08)
      return false;
   t = t > 10.0f ? t : 10.0f;
   bool m = true, e2 = true;
   st100.unk100.clear(7);
   bool e1 = true;
   if (e1)
   {
      float len = goal.unk50 ? 2.0f * t : 4.0f * t;
      st100.unk168 = 1.0f + st100.unk168;
      if (st100.unk168 > self.unk10f)
         st100.unk168 = 0.1f;
      ray.start.set(0.0f, 0.0f, st100.unk168);
      ray.p.set(0.0f, len, st100.unk168);
      if (sub_428668(&ray, st100.hit128(), true, 0))
      {
         st100.unk16c = st100.unk168;
         st100.unk100.set(4);
         st100.ptr104 = (Nav104 *)st100.hit128();
         return true;
      }
   }
   bool b = false, a = false;
   if (e2)
   {
      if (st100.unk100.test(0x10))
         b = true;
      else if (st100.unk100.test(8))
         a = true;
      else if (st100.unk100.test(0x80))
         b = true;
      else
         a = true;
      st100.unk100.clear(0x198);
   }
   bool c = false, d = false;
   if (m)
   {
      if (st100.unk100.test(0x40))
         c = true;
      else if (st100.unk100.test(0x20))
         d = true;
      else if (st100.unk100.test(0x200))
         c = true;
      else
         d = true;
      st100.unk100.clear(0x660);
   }
   float w = 2.0f * self.unk10f;
   if (a)
   {
      ray.start.set(-self.unk10f * 0.5f, 0.0f, self.unk10f);
      ray.p.set(-2.0f * self.unk10f, 2.0f * t, self.unk10f);
      st100.unk100.set(9, sub_428668(&ray, &st100.h108, true, 0));
      st100.unk100.set(0x80);
   }
   else if (b)
   {
      ray.start.set(-self.unk10f * 0.5f, 0.0f, 0.1f);
      ray.p.set(-2.0f * self.unk10f, 2.0f * t, 0.1f);
      st100.unk100.set(0x11, sub_428668(&ray, &st100.h108, false, 0));
      st100.unk100.set(0x100);
   }
   if (d)
   {
      ray.start.set(self.unk10f * 0.5f, 0.0f, self.unk10f);
      ray.p.set(2.0f * self.unk10f, 2.0f * t, self.unk10f);
      st100.unk100.set(0x22, sub_428668(&ray, &st100.h148, true, 0));
      st100.unk100.set(0x200);
   }
   else if (c)
   {
      ray.start.set(self.unk10f * 0.5f, 0.0f, 0.1f);
      ray.p.set(2.0f * self.unk10f, 2.0f * t, 0.1f);
      st100.unk100.set(0x42, sub_428668(&ray, &st100.h148, false, 0));
      st100.unk100.set(0x400);
   }
   if (st100.unk100.test(0x18) && st100.unk100.test(0x60))
   {
      float dt = st100.h108.t - st100.h148.t;
      if (dt < 1.0f)
      {
         st100.unk100.clear(3);
         return false;
      }
      if (st100.h108.t < st100.h148.t)
      {
         st100.unk100.clear(2);
         st100.ptr104 = (Nav104 *)&st100.h108;
         return true;
      }
      st100.unk100.clear(1);
      st100.ptr104 = (Nav104 *)&st100.h148;
      return true;
   }
   else if (st100.unk100.test(2))
   {
      st100.ptr104 = (Nav104 *)&st100.h148;
      return true;
   }
   else if (st100.unk100.test(1))
   {
      st100.ptr104 = (Nav104 *)&st100.h108;
      return true;
   }
   return false;
}
// Compiler notes (aiman9): the three `true` tests of the original are three bool locals (m in memory at [ebp-1], e1 in al, e2 in bl; with one
// variable the compiler keeps it in bl and the frame is 0x18 smaller); one NavRay declared at the top of the function (one per block gives a
// frame of 0xb0); `bool b = false, a = false;` (b first) gives retail's `xor edx / xor eax`; BitSet32::set(mask, bool) takes the call result.
