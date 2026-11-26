// Reconstruction (work file p9 of weaponArray.cpp, weaparr run 2026-11-26). Retail 1.000 0x498618: Weapon::trigger (copy of Weapon_c.cpp's with the
// effect creation as an inline helper: retail builds the arguments (mount transform, zero Point3F) before it looks the effect manager up).
#include "soundFX.h"
#include "weaponArray_p.h"   // (Weapon.h calls the sound manager EffectManager, a guess; the calls below use the real Sfx::Manager of soundFX.h, retail names selectHandle/stop/setTransform/play/playAt)

static inline Sfx::Manager *effectMgr(SimManager *m) { return static_cast<Sfx::Manager *>(m->findObject(SimSoundFXObjectId)); }   // GUESS 0.2

// 0x498618
bool Weapon::trigger()
{
   if (!canTrigger())
      return false;
   lastTime = manager->getCurrentTime();
   int eid = data->effectId;
   if (eid != -1)
   {
      Sfx::Manager *fx = effectMgr(manager);
      if (fx)
      {
         if (fx->selectHandle((SFX_HANDLE)effectHandle))
         {
            fx->stop();
            fx->setTransform(*mount->getTransform(), Point3F(0, 0, 0));
            fx->play();
         }
         else
            effectHandle = (int)Sfx::Manager::PlayAt(manager, data->effectId, *mount->getTransform(), Point3F(0, 0, 0));
      }
   }
   if (thread)
      firing = true;
   if (data->hasFlash)
   {
      flashActive = true;
      flashFlag98 = false;
      flashEndTime = lastTime + 10.0f;
      if (weaponFlashesInSet)
      {
         addToSet(0xe);
         flashInSet = true;
      }
   }
   flag19c = true;
   return true;
}

// 0x498768: fires without the readiness test (the ammunition or charge is taken, the shot time is only checked): GUESS name forceTrigger (0.3; the Weapon.h name)
bool Weapon::forceTrigger()
{
   float now = manager->getCurrentTime();
   if (data->useAmmo)
   {
      ammo -= data->roundsPerVolley;
      ammo = (ammo > 0) ? ammo : 0;
   }
   else
      charge = 0;
   if (now < nextFireTime)
      return false;
   nextFireTime = now + data->reloadTime;
   lastTime = now;
   int eid = data->effectId;
   if (eid != -1)
   {
      Sfx::Manager *fx = effectMgr(manager);
      if (fx)
      {
         if (fx->selectHandle((SFX_HANDLE)effectHandle))
         {
            fx->stop();
            fx->setTransform(*mount->getTransform(), Point3F(0, 0, 0));
            fx->play();
         }
         else
            effectHandle = (int)Sfx::Manager::PlayAt(manager, data->effectId, *mount->getTransform(), Point3F(0, 0, 0));
      }
   }
   if (thread)
      firing = true;
   if (data->hasFlash)
   {
      flashActive = true;
      flashFlag98 = false;
      flashEndTime = lastTime + 10.0f;
      if (weaponFlashesInSet)
      {
         addToSet(0xe);
         flashInSet = true;
      }
   }
   flag19c = true;
   return true;
}
