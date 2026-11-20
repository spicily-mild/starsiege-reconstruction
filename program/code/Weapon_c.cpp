// Reconstruction (work file c, Starsiege-only). Retail 1.000 0x497958-0x49a00c: Weapon (a SimObject with a muzzle flash image), its
// data lookups and the weapon mount calls. Written function by function; compiled and compared only (see Weapon_p1.cpp for the file
// bounds and the class evidence). Names GUESSES (see Weapon.h).
#include "Weapon.h"

extern void reactorAttach(void *reactor, float *value, int zero, float a, float b);   // 0x54ce24 (GUESS 0.2)
extern void updateEsPlugin(ESPluginInstance *s);   // 0x4bc124 (GUESS 0.2: refreshes the plugin's copy of the animation)
extern void reactorDetach(void *reactor, float *value);                               // 0x54cea4 (GUESS 0.2)

// 0x497958: the message event (type 0x401) fires a projectile of the weapon's table
bool Weapon::handleMessage(const SimEvent *ev)
{
   fireProjectile(((const SimMessageEvent *)ev)->message);
   return true;
}

// 0x497964
bool Weapon::processEvent(const SimEvent *ev)
{
   switch (ev->type)
   {
      case 0x401:
         return handleMessage(ev);
   }
   return SimObject::processEvent(ev);
}

// 0x497d4c: the mount tells the weapon where it sits (null: it was taken off); the shape is loaded or released
void Weapon::setMount(WeaponMount *m)
{
   mount = m;
   if (mount)
      loadShape();
   else
      unloadShape();
   ready = false;
}

// 0x497d70
void Weapon::setNoShape()
{
   noShape = true;
}

// 0x497d78
void Weapon::setFlag65()
{
   flag65 = true;
}

// 0x497d80
bool Weapon::noProjectileFlag()
{
   if (projData->flag137)
      return false;
   return true;
}

// 0x49813c
bool Weapon::onAdd()
{
   if (!SimObject::onAdd())
      return false;
   loadShape();
   return true;
}

// 0x49815c
void Weapon::onRemove()
{
   SimObject::onRemove();
   if (flashInSet)
   {
      removeFromSet(0xe);
      flashInSet = false;
   }
}

// 0x498360: the id of the weapon definition with this tag
int findWeaponIdByTag(int tag)
{
   for (int i = 0; i < weaponDataCount; i++)
   {
      if (tag == weaponDataList[i]->tag)
         return weaponDataList[i]->id;
   }
   return 0;
}

// 0x49839c
WeaponData *findWeaponData(int id)
{
   for (int i = 0; i < weaponDataCount; i++)
   {
      if (id == weaponDataList[i]->id)
         return weaponDataList[i];
   }
   return 0;
}

// 0x4983d0: how far the weapon is charged (1 for a weapon without a charge time)
float Weapon::getChargeFraction()
{
   float t = data->chargeTime;
   if (IsZero(t))
      return 0;
   return charge / data->chargeTime;
}

// 0x49841c
void Weapon::setOwner(int id)
{
   ownerId = id;
}

// 0x498420: a weapon that does not use ammunition charges up through the reactor
void Weapon::attachToReactor(void *reactor)
{
   WeaponData *d = data;
   if (usesReactor() && reactor)
   {
      reactorAttach(reactor, &charge, 0, d->chargeRate, d->chargeTime);
      attached = true;
   }
}

// 0x498464
void Weapon::detachFromReactor(void *reactor)
{
   if (usesReactor() && reactor)
      reactorDetach(reactor, &charge);
   attached = false;
}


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

// 0x498618: fires: takes what canTrigger wants, plays the effect and starts the animation and the flash
bool Weapon::trigger()
{
   if (!canTrigger())
      return false;
   lastTime = manager->getCurrentTime();
   if (data->effectId != -1)
   {
      SimManager *m = manager;
      EffectManager *fx = (EffectManager *)m->findObject(0x15);
      if (fx)
      {
         if (fx->isPlaying(effectHandle))
         {
            fx->stop();
            fx->setTransform(mount->getTransform(), Point3F(0, 0, 0));
            fx->start();
         }
         else
         {
            SimManager *m2 = manager;
            int id = data->effectId;
            TMat3F *tm = mount->getTransform();
            EffectManager *f2 = (EffectManager *)m2->findObject(0x15);
            if (f2)
               effectHandle = f2->create(id, tm, Point3F(0, 0, 0));
            else
               effectHandle = 0;
         }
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

// 0x499ff4
float Weapon::getReloadTime()
{
   return data->reloadTime;
}

// 0x49a000
TMat3F *Weapon::getMountTransform()
{
   return mount->getTransform();
}
