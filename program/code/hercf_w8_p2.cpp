// Reconstruction (partial file of the Herc float file; retail 1.000 0x49caf0, 544 B, no Tank twin found). Names GUESSES (0.2).
// Retail 0x6ad8b0 is the library cos(double); the constants are the doubles of the float literals 0.31415927 (18 deg), 0.61086524 (35 deg), 0.69813168 (40 deg).
// Result: unk500 reduced by the agreement of the velocity heading (lVelocity, z cleared) with the heading (unkD04 x,y) times a factor from the angle between
// the controlled (unkD04.z) cosine and the three thresholds; also sets the friction coefficient (+0x180: 2.0, or 0 when far outside the cone).
#include "hercf_w8_p.h"
#include <math.h>
#include <m_dot.h>

float HercF8::sub_49caf0()
{
   float f = unkD04.z;
   coefficient.friction = 2.0f;
   float k = 1.0f;
   if (cos(0.31415927f) > f)
   {
      if (cos(0.61086524f) < f)
         k = ((f - cos(0.61086524f)) / (cos(0.31415927f) - cos(0.61086524f)) + 1.0f) * 0.5f;
      else if (isFlagged())
         k = 0.3f;
      else if (cos(0.69813168f) < f)
         k = ((f - cos(0.69813168f)) * 0.5f) / (cos(0.61086524f) - cos(0.69813168f));
      else
      {
         coefficient.friction = 0;
         k = 0;
      }
   }
   Point3F v = lVelocity;
   v.z = 0;
   v.normalizef();
   float u2[2];
   u2[0] = unkD04.x;
   u2[1] = unkD04.y;
   Point3F w;
   w.x = u2[0];
   w.y = u2[1];
   w.z = 0;
   w.normalizef();
   float dot = v.x * w.x + v.y * w.y;
   float zero = 0;
   dot = 1.0f - max(dot, zero);
   return unk500 - unk500 * dot * (1.0f - k);
}
