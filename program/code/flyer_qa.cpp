// Reconstruction (partial file of the Flyer head; retail 1.000 0x4379bc: sub_4379bc). Names are GUESSES (see flyer_q.h).
#include "flyer_p.h"   // was code/flyer_q.h (merged into flyer_p.h, 154th R10)

// 0x4379bc (GUESS 0.3: switch the vehicle's looping sound to sound `id`; a disabled vehicle or a negative id stops it)
void Flyer::sub_4379bc(int id)
{
   char dis = disabled;
   if (dis || id < 0)
      id = 0;
   if (id != sndId)
   {
      Sfx::Manager *fx = Sfx::Manager::find(manager);
      if (!fx)
      {
         sndId = 0;
         return;
      }
      int h = sndHandle;
      if (h)
      {
         fx->selectHandle((SFX_HANDLE) h);
         fx->stop();
         fx->release();
         sndHandle = 0;
      }
      if (id)
         sndHandle = (int) fx->playAt(id, getTransform(), getLinearVelocity());
      sndId = id;
   }
}

