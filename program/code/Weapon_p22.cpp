// Reconstruction (partial file p22, Starsiege-only). Retail 1.000 from 0x498494: Weapon::update, canTrigger
// The functions are the exact ones of a contiguous run of Weapon_c.cpp (read Weapon_p1.cpp for the file bounds and the evidence; all names
// are GUESSES); neighbours that do not match yet are only there.
#include "Weapon.h"

extern void reactorAttach(void *reactor, float *value, int zero, float a, float b);   // 0x54ce24 (GUESS 0.2)
extern void updateEsPlugin(ESPluginInstance *s);   // 0x4bc124 (GUESS 0.2: refreshes the plugin's copy of the animation)
extern void reactorDetach(void *reactor, float *value);                               // 0x54cea4 (GUESS 0.2)

// 0x498494: runs the firing animation and the flash timer
void Weapon::update()
{
   if (firing || flashActive)
   {
      float now = manager->getCurrentTime();
      float dt = now - lastTime;
      lastTime = now;
      if (firing)
      {
         if (!(now < nextFireTime))
         {
            thread->SetPosition(0);
            firing = false;
         }
         else
            thread->AdvanceTime(dt);
         shapeInst->animateRoot();
         updateEsPlugin(shapeInst);
      }
      if (now >= flashEndTime)
      {
         if (flashInSet)
         {
            removeFromSet(0xe);
            flashInSet = false;
         }
         flashActive = false;
      }
   }
}

// 0x498540: can the weapon fire now? Takes the ammunition or the charge, and sets the time of the next shot
bool Weapon::canTrigger()
{
   if (!ready)
      return false;
   float now = manager->getCurrentTime();
   if (now < nextFireTime)
      return false;
   if (data->useAmmo)
   {
      if (ammo <= 0)
         return false;
      ammo -= data->ammoCost;
      ammo = (ammo > 0) ? ammo : 0;
   }
   else
   {
      if (charge < 0.25f)
         return false;
      charge = 0;
   }
   nextFireTime = now + data->reloadTime;
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
      nextFireTime -= 0.1f;
   return true;
}
