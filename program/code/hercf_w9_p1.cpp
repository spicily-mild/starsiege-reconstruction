// Reconstruction (partial file of the Herc float file 1; retail 1.000 0x49e6b4, 524 B). Names GUESSES (0.3).
#include "hercf_w9_p.h"

static inline HercW *wv(Herc *h) { return (HercW *)h; }   // the view of herc_p.h's padding
static inline HercV *tail(Herc *h) { return (HercV *)h; }

void Herc::sub_49e6b4()   // the name herc_p.h and the swapped callers (herc_p1a) use
{
   if (lastStep > wv(this)->stepTime && (!gSaveGame.flag16f0 || flag2fd))
   {
      if (prevStep < wv(this)->stepTime)
      {
         float k = 1.0f / stepDelta;
         float a = (wv(this)->stepTime - prevStep) * k;
         float b = (lastStep - wv(this)->stepTime) * k;
         if (wv(this)->isBit2())
         {
            wv(this)->vel194.x = wv(this)->vel194.x * a + wv(this)->tgtVel.x * b;
            wv(this)->vel194.y = wv(this)->vel194.y * a + wv(this)->tgtVel.y * b;
            wv(this)->vel194.z = wv(this)->vel194.z * a + wv(this)->tgtVel.z * b;
            wv(this)->f4f0 = wv(this)->f4f0 * a + wv(this)->tgtC10 * b;
            unkCcc = 0;
         }
         if (!isFlagged())
         {
            wv(this)->f1c0() = wv(this)->f1c0() * a + wv(this)->tgtC0c * b;
            wv(this)->f4f4 = wv(this)->f4f4 * a + wv(this)->tgtC14 * b;
            wv(this)->f4f8 = 0;
         }
      }
      else
      
      {
         if (wv(this)->isBit2())
         {
            wv(this)->vel194 = wv(this)->tgtVel;
            wv(this)->f4f0 = wv(this)->tgtC10;
            unkCcc = 0;
         }
         if (flags5d8.test(1))
         {
            bool b = tail(this)->netFlag || flag2fd;
            if (!b)
               return;
         }
         wv(this)->f1c0() = wv(this)->tgtC0c;
         wv(this)->f4f4 = wv(this)->tgtC14;
         wv(this)->f4f8 = 0;
      }
   }
}
