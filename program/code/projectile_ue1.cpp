// Reconstruction (partial file ue1 of projectile, Starsiege-only): retail 1.000 0x44dc14, Projectile::getClass (virtual slot 5, GUESS 0.5:
// same 8-byte form as ScoreRowInfoEvent::getClass in PlayerManager_e3.cpp). The static `t` stays in the delinked part (its ctor is 0x44f0ec, C30).
#include "code/projectile_ue.h"
Persistent::AbstractTaggedClass * Projectile::getClass() { return &Projectile::t; }
