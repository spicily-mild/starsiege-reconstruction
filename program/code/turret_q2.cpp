// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x442e20 fnResolve, 200 B; slot 65, the Turret twin of StaticShape::fnResolve 0x4506d0 with five script functions "turret::..."). Names are GUESSES (turret_q.h).
#include "code/turret_q.h"

void Turret::fnResolve()
{
   if (resolveFns)
   {
      delete [] fn[0];
      delete [] fn[1];
      delete [] fn[2];
      delete [] fn[3];
      delete [] fn[4];
      const char *n = getName();
      fnLookup("turret::onAdd", n, &fn[0]);
      fnLookup("turret::onAttacked", n, &fn[1]);
      fnLookup("turret::onEnabled", n, &fn[2]);
      fnLookup("turret::onDisabled", n, &fn[3]);
      fnLookup("turret::onDestroyed", n, &fn[4]);
      resolveFns = 0;
   }
}
