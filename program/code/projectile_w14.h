// Reconstruction (private header of projectile_w14*.cpp; nothing else includes it). Not a 1999 header. Retail 1.000 0x44bfc8-0x44ed00
// holes of the Projectile file(s): ssApplyRadiusDamage, Projectile::spawnExplosion, Projectile::readInitialPacket. All names are GUESSES.
#ifndef _PROJECTILE_W14_H_
#define _PROJECTILE_W14_H_
#include "code/projectile_w.h"
#include <simContainer.h>
#include <simCollision.h>
#include <m_mul.h>
#include <m_base.h>
#include <m_dot.h>

// 0x44bfc8 (1564 B, guess 0.2 name; declared as in projectile_re2.cpp, which calls it)
void ssApplyRadiusDamage(const Point3F *pos, const Point3F &dir, SimDamageEvent *ev, float r2, float r1, SimContainerList *list, SimManager *m);
#endif
