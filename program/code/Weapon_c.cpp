// Reconstruction (work file c, Starsiege-only). Retail 1.000 0x497958-0x49a00c: Weapon (a SimObject with a muzzle flash image), its
// data lookups and the weapon mount calls. Written function by function; compiled and compared only (see Weapon_p1.cpp for the file
// bounds and the class evidence). Names GUESSES (see Weapon.h).
#include "Weapon.h"

extern void reactorAttach(void *reactor, float *value, int zero, float a, float b);   // 0x54ce24 (GUESS 0.2)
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
