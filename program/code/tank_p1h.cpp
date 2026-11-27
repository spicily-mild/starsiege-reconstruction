// Reconstruction (partial file of the Tank head, Starsiege-only; retail 1.000 0x42fa44-0x42fbb3: soundStart, soundStop, soundUpdate). A
// contiguous run of the exact functions of tank_p1.cpp, just before tank_p1b.cpp (read tank_p1.cpp for the file bounds and the evidence;
// all names are GUESSES, see tank_p.h). Exact since 2026-11-26 (74th session): the sound manager is Sfx::Manager of soundFX.h (was the
// stand-in EffectManager) and the definition's soundId is at +0x1a0 (tank_p.h slotsTail[10]).
#include "tank_p.h"
#include "soundFX.h"

// 0x42fa44 (GUESS names 0.3): start the vehicle's looping sound when it has one and none is playing
void Tank::soundStart()
{
   sndStopped = false;
   if (!sndPlaying && !disabled && def->soundId != -1)
   {
      Sfx::Manager *fx = Sfx::Manager::find(manager);   // was the stand-in EffectManager (soundFX.h inline)
      if (fx)
      {
         int h = (int) fx->playAt(def->soundId, getTransform(), Point3F(0, 0, 0));
         if (fx->selectHandle((SFX_HANDLE) h))
         {
            sndHandle = h;
            sndPlaying = true;
         }
      }
   }
}

// 0x42fadc: stop it
void Tank::soundStop()
{
   sndStopped = true;
   if (sndPlaying)
   {
      sndPlaying = false;
      if (sndHandle)
      {
         Sfx::Manager *fx = Sfx::Manager::find(manager);   // was the stand-in EffectManager (soundFX.h inline)
         if (fx)
         {
            fx->selectHandle((SFX_HANDLE) sndHandle);
            fx->stop();
            fx->release();
         }
         sndHandle = 0;
      }
   }
}

// 0x42fb3c: keep the sound at the vehicle (start it again when it is missing)
void Tank::soundUpdate(TMat3F *tm, const Point3F &vel)
{
   if (!sndPlaying && !sndStopped)
      soundStart();
   if (sndPlaying && sndHandle)
   {
      Sfx::Manager *fx = Sfx::Manager::find(manager);   // was the stand-in EffectManager (soundFX.h inline)
      if (fx)
      {
         if (!fx->selectHandle((SFX_HANDLE) sndHandle))
            soundStop();
         else
            fx->setTransform(*tm, vel);
      }
   }
}
