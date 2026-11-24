// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x443a2c-0x443a4c: the query handler the twin Turret_443a4c.cpp calls Turret_g::onObjectTransformQuery_g, for query type 0x402).
// In the swaps list since 2026-11-24: the lead renamed the twin Turret_443a4c.cpp stand-in to Turret::onObjectTransformQuery(SimQuery*). Names are GUESSES (turret_p.h).
#include "turret_p.h"

// 0x443a2c: the weapon array sees the query first, then StaticShape
bool Turret::onObjectTransformQuery(SimQuery *q)
{
   weapons->processQuery(q);
   return StaticShape::sub_453db8(q);   // was ((StaticShape *)this)->... on the stand-in
}
