// Reconstruction (partial file zb of projectile, Starsiege-only): retail 1.000 0x44ee04. See projectile.cpp and projectile_w.h.
#include "projectile_p.h"

// 0x44ee04 (guess 0.2; a member that does not use this): the part of a that is not along b, squared, over |a|^2; *forward = a.b > 0.
// Spelling found with cpp_permuter (hoist_decl+inline_var): g declared first, assigned from r; operators of Point3F inline.
float Projectile::perpRatio(Point3F &a, Point3F &b, bool *forward)
{
   Point3F g;
   float d = m_dot(a, b);
   *forward = d > 0.0f;
   Point3F e = b * d;
   Point3F r = a - e;
   g = r;

   return (m_dot(g, g)) / m_dot(a, a);
}
