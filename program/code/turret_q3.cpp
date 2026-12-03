// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x443094, 284 B; the setup called by setDef/processArguments). GUESS names (turret_q.h).
#include "code/turret_q.h"
#include "shieldState.h"
#include <stdlib.h>

void Turret::sub_443094()
{
   if (shapeInst)
   {
      addToSet(0xc);
      if (SimGame::get()->getManager(1) == manager)
      {
         range1 = 100.0f;
         range2 = 100.0f;
         sensor.sub_54de0c(0x19b, (int)sensorEnd);
         float range = 1.0f;
         sensor.sensorRange = max(0.01f, min(range, 1.0f));
         objE64.sub_54d06c(0xe6, 0);
         shield.initialise(1, 0);
         shield.attach((ShieldEffectList *)(void *)&objE64, (IntRef *)(void *)&target);
         showNotice();
      }
   }
   sub_4431b0();
   if (SimGame::get()->getManager(1) == manager)
      sub_4461e0(defString);
}
