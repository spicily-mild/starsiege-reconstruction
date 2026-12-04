// Reconstruction (partial file of the Flyer, Starsiege-only; retail 1.000 0x43b4f4: a vector helper). Names are GUESSES (see flyer_ub.h).
#include "code/flyer_ub.h"

// 0x43b4f4 (GUESS 0.2 name: copies a vector and negates x unless bit 0 of the flags is set, y if bit 1 is set, and always z; a free function
// of the Flyer file (arguments in eax/edx/ecx, no this); called three times by 0x43b53c)
void flyerMirror(Point3F *out, unsigned char flags, const Point3F *in)
{
   *out = *in;
   if (!(flags & 1))
      out->x *= -1.0f;
   if (flags & 2)
      out->y *= -1.0f;
   out->z *= -1.0f;
}
