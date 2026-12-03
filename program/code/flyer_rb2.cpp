// Reconstruction (partial file of the Flyer head, Starsiege-only; retail 1.000 0x437a50: sound keeper). Names are GUESSES (see flyer_rb.h).
#include "code/flyer_rb.h"

// 0x437a50 (GUESS 0.3: the looping sound moves between the definition's sounds 1fc/200/204/208 with the thrust, and follows the vehicle)
void Flyer::sub_437a50()
{
   if (sndId)
   {
      Sfx::Manager *fx = Sfx::Manager::find(manager);
      if (fx)
      {
         fx->selectHandle((SFX_HANDLE) sndHandle);
         if (((FlyerDef *) def)->snd1fc == sndId)
         {
            if (fx->isDone())
               sub_4379bc(((FlyerDef *) def)->snd204);
         }
         if (((FlyerDef *) def)->snd204 == sndId)
         {
            if (thrustCac < 0.5f)
               sub_4379bc(((FlyerDef *) def)->snd208);
         }
         else if (((FlyerDef *) def)->snd208 == sndId)
         {
            if (thrustCac > 0.5f)
               sub_4379bc(((FlyerDef *) def)->snd204);
         }
         else if (((FlyerDef *) def)->snd200 == sndId)
         {
            if (fx->isDone())
               sub_4379bc(0);
         }
         fx->setTransform(getTransform(), getLinearVelocity());
      }
   }
}
