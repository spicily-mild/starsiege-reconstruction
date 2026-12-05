// Reconstruction (Starsiege-only; retail 1.000 0x42e15c, 544 B): the slope response of the tank: from the z of the ground normal (+0xcd0, Tank
// vCc8.z) it picks the friction coefficient (+0x180: 2 on flat ground, 0 on a slope steeper than 40 degrees) and a slide factor u: between the
// cosines of 25 and 35 degrees u runs 1 -> 0.5 ... (see the code), below cos 35: 0.3 when the flag at +0x5d8 bit 0 is set, else an interpolation
// down to 0 at cos 40. Returns the new speed: unk500 - unk500 * (1 - max(0, cos of the angle between the velocity and the downhill
// direction, both flattened to xy)) * (1 - u). Names GUESSES (0.2).
#include "tank_w7_p.h"
#include <math.h>
#include <stdlib.h>

float W7Tank::setupFriction()
{
   float nz = vCc8.z;
   coefficient.friction = 2.0f;
   float u = 1.0f;
   if (cos(0.4363323152065277) > nz)
   {
      if (cos(0.6108652353286743) < nz)
         u = ((nz - cos(0.6108652353286743)) / (cos(0.4363323152065277) - cos(0.6108652353286743)) + 1.0f) * 0.5f;
      else if (ghostFlag())
         u = 0.3f;
      else if (cos(0.6981316804885864) < nz)
         u = (nz - cos(0.6981316804885864)) * 0.5f / (cos(0.6108652353286743) - cos(0.6981316804885864));
      else
      {
         coefficient.friction = 0.0f;
         u = 0.0f;
      }
   }
   Point3F a = lVelocity;
   a.z = 0;
   a.normalizef();
   Point2F dh;
   dh.x = vCc8.x;
   dh.y = vCc8.y;
   Point3F b;
   b.x = dh.x;
   b.y = dh.y;
   b.z = 0;
   b.normalizef();
   float d = a.x * b.x + a.y * b.y;
   d = 1.0f - max(d, 0.0f);
   return unk500 - unk500 * d * (1.0f - u);
}
