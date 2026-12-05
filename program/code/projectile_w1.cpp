// Reconstruction (partial file w1 of projectile, Starsiege-only): retail 1.000 0x44c5e4. See projectile.cpp and projectile_w.h.
#include "code/projectile_w.h"

// 0x44c5e4 (guess 0.3): builds a SimDamageEvent (type 0x433) for the object hit and delivers it: damage = data+0x120 * f3d8, momentum =
// aim * data+0x68, origin = shooterId, team from the shooter's +0x428 / +0x360 by its type bits; projectileId = datId.
// 0x44c5e4 moved to projectile_w2.cpp (exact, 183rd: agent spelling round sr-near-drafts, lead re-check and preflight)
