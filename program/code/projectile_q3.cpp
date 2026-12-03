// Reconstruction (partial file q3 of projectile, Starsiege-only): retail 1.000 0x44b9ec (134 B; the status table splits it 2 + 134 at
// 0x44b9ee, a false start: the code at 0x44b9ee is the middle of the prologue). See projectile.cpp and projectile_p.h.
// 152nd we_proj. Names are guesses (0.2).
#include "projectile_p.h"

extern int projMask;   // retail 0x6b9cb8 (GUESS name 0.2; a bit mask tested against the argument; no declaration known)

// 0x44b9ec (guess 0.3): true when the definition allows it (data->b101), the fuse condition (isArmed, inline) is false, the velocity
// is not short (isShort) and the global mask has a bit of `mask`. Retail materialises isArmed as a value, so it is the inline here.
bool Projectile::canExplode(int mask)
{
   return data->b101 && !isArmed() && !isShort((Point3F *)&getLinearVelocity()) && (projMask & mask) != 0;
}
