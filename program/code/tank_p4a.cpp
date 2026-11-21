// Reconstruction (partial file of the head of the third Tank file, Starsiege-only; retail 1.000 0x433154-0x43337c: sub_433154, sub_43329c). A contiguous run of the exact functions of
// tank_p4.cpp (read that file for the bounds and the evidence; all names are GUESSES, see tank_p.h).
#include "tank_p.h"
#include <m_dot.h>

// 0x433154 (GUESS 0.3): builds the frame handed to the ground query: the two vectors at +4 and +0x10 are the unit cross products of the vector given
// at +0x10 with the vector at +0xcc8 (the second one flipped), then the vector at +0xcc8 itself is copied to +0x1c
void Tank::sub_433154(TankFrame *out)
{
   Point3F r1, a, r2;
   a.x = out->b.x;
   a.y = out->b.y;
   a.z = out->b.z;
   m_cross(a, vCc8, &r1);
   float l1 = r1.len();
   float s1 = 1.0f / l1;
   r1.x *= s1; r1.y *= s1; r1.z *= s1;
   m_cross(r1, vCc8, &r2);
   float l2 = r2.len();
   float s2 = 1.0f / l2;
   r2.x *= s2; r2.y *= s2; r2.z *= s2;
   r2.x *= -1.0f; r2.y *= -1.0f; r2.z *= -1.0f;
   out->a.x = r1.x; out->a.y = r1.y; out->a.z = r1.z;
   out->b.x = r2.x; out->b.y = r2.y; out->b.z = r2.z;
   out->setC(vCc8);
}

// 0x43329c (GUESS name, 0.2; a __stdcall function that is not a Tank member: four floats, the first is a direction, the three others are compared
// pairwise: true when the interval c..d crosses the value b the way the sign of a says)
bool __stdcall sub_43329c(float dir, float a, float b, float c)
{
   if (dir == 0.0f)
      return true;
   if (dir > 0.0f)
   {
      if (c < a && b >= a)
         return true;
      if (c > b && b >= a)
         return true;
      if (c > b && a > c)
         return true;
   }
   else if (dir < 0.0f)
   {
      if (c > a && b <= a)
         return true;
      if (c < b && b <= a)
         return true;
      if (c < b && a < c)
         return true;
   }
   return false;
}
