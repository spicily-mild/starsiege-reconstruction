// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x443b78 onCollisionImageQuery (60 B)). Names are GUESSES (wa_turret_p.h, a copy of turret_p.h with these members).
#include "wa_turret_p.h"

// 0x443b78 (processQuery case 0x407, GUESS name): StaticShape answers first; when it did and the query kind (+4) is 3 the weapon array sees it too
bool Turret::onCollisionImageQuery(SimQuery *q)
{
   if (StaticShape::processQuery(q))
   {
      if (((int *)q)[1] == 3 && weapons != 0)
         weapons->processQuery(q);
      return true;
   }
   return false;
}
