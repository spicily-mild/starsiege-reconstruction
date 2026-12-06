// Reconstruction (partial file p1 of projectile, Starsiege-only): retail 1.000 0x448b18. See projectile.cpp and projectile_p.h.
#include "projectile_p.h"

// (arm only) inline compare, see projectile.cpp
static inline bool isPositive(float f)
{
   return f > 0.0f;
}

// 0x448b18: sets every member to its start value (called by the constructors)
void Projectile::reset()
{
   datId = 0;
   data = 0;
   shooterId = -1;
   shooter = 0;
   b47d = false;
   b480 = false;
   type = 0x100;
   rimg.shape = 0;   // was i29c: +0x29c is fxRenderImage::shape (image +0x228, transform +0x268, size 0x34)
   b47e = false;
   b47f = false;
   f3dc = -1.0f;
   b47c = false;
   collisionMask = 0;
   forceMask = 0;
   f3d8 = 1.0f;
   f3b8 = 0;
   f3bc = 0;
   f3c0 = 0;
   f3d0 = 0;
   f3c8 = 0;
   b408 = false;
   b3c4 = false;
   b3cc = false;
   b3d4 = false;
   b3d5 = false;
   b40b = false;
   b409 = false;
   b40a = false;
   b40c = false;
   b414 = false;
   b1fc = false;
   i200 = -1;
   b483 = false;
   b484 = false;
   b3a8 = false;
   i204 = 0;
   b440 = false;
   b428 = false;
   b42a = false;
   f430 = 0;
   b485 = false;
   netFlags |= 0x100;
}
