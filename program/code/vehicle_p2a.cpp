// Reconstruction (part a of the Vehicle file B, Starsiege-only; retail 1.000 0x47c498-0x47d2c8: the fire AI and the four AI net loaders; all names are GUESSES, see vehicle_p.h).
#include "grdBlock.h"
#include "grdFile.h"
#include "vehicle_p.h"
#include "BayesNet.h"
#include <string.h>
#include <stdlib.h>

// the manager's resource manager (the same inline helper as in herc_p2g.cpp)
inline ResourceManager *getResourceManager(SimManager *m)
{
   ResHolder *holder = (ResHolder *)m->findObject(2);
   return holder ? holder->rm : 0;
}

// 0x47c498 (GUESS name Vehicle::aiFire): the per-step fire AI. Artillery vehicles go through aiArtilleryFire first; then every mount with a weapon and a
// fire net is evaluated and fires when its Fire output exceeds 0.5
void Vehicle::aiFire()
{
   if (def->smooth && aiArtilleryFire())
      return;
   aiSetRange();
   aiSetReady();
   if (!flags750.test(0x8000000))
   {
      weapons->aimAll((float *)&aimBlock, &xform, 0);
      for (int i = 0; i < weapons->mounts.size(); i++)
      {
         Weapon *w = weapons->getWeapon(i);
         if (w && mountAI[i].net)
         {
            aiSetMountInputs(w, i);
            mountAI[i].net->evaluateNetwork();
            if (mountAI[i].fire > 0.5f)
            {
               setCloaked(false);
               setMaskBits(0x80000 << i);
               weapons->fire(i, (int)this, &mountAI[i].target, (int)unk604, 2);   // (W-060: Weapon.h's argument types, as turret_p1a)
               if (w->usesCooldown() && unk604->getType().test(0x200))
                  unk604->sub_46963c(controlType, 3);
               w->stampCooldown();
               aiSpreadFire(i);
            }
         }
      }
   }
}

// 0x47c638 (GUESS name Vehicle::aiSetRange): the Range input of each mount's fire net: the projectile range over a scale, plus a half, at most 1
void Vehicle::aiSetRange()
{
   float scale = aiRangeScale(unk604);
   for (int i = 0; i < weapons->mounts.size(); i++)
   {
      Weapon *w = weapons->getWeapon(i);
      if (w)
      {
         float r = w->projData->range;
         float q = r / scale;
         mountAI[i].range = min(1.0f, q + 0.5f);
      }
   }
}

// 0x47c6f4 (GUESS name Vehicle::aiSetReady): the Weapon Lock input of each mount's fire net: 1 for a weapon without a cooldown, else whether it is over
void Vehicle::aiSetReady()
{
   for (int i = 0; i < weapons->mounts.size(); i++)
   {
      Weapon *w = weapons->getWeapon(i);
      if (w && w->usesCooldown())
         mountAI[i].weaponLock = (float)(int)w->cooldownReady();
      else if (w)
         mountAI[i].weaponLock = 1.0f;
   }
}

// 0x47c7b4 (GUESS name Vehicle::aiSpreadFire): after mount `mount` fired: when several mounts hold weapons of its type and the reload time over their
// number is below the data limit, the other mounts of that type are delayed so that they do not all fire at once
void Vehicle::aiSpreadFire(int mount)
{
   Weapon *w = weapons->getWeapon(mount);
   int n = 0;
   for (int i = 0; i < weapons->mounts.size(); i++)
   {
      Weapon *x = weapons->getWeapon(i);
      if (x && x->typeId == w->typeId)
         n++;
   }
   if (n > 1)
   {
      float step = w->getReloadTime() / n;
      if (step < obj9c4->f10c)
      {
         int j = nextSameType(mount);
         while (j != mount)
         {
            Weapon *x = weapons->getWeapon(j);
            if (x && x->getReloadTime() != 0)
               x->setNextFireTime(manager->getCurrentTime() + step);
            j = nextSameType(j);
         }
      }
   }
}

// 0x47c8fc (GUESS name Vehicle::nextSameType): the next mount after `mount` (cyclic) whose weapon has the same type as that of `mount`; -1: none
int Vehicle::nextSameType(int mount)
{
   Weapon *w = weapons->getWeapon(mount);
   if (w == 0)
      return -1;
   int i;
   for (i = mount + 1; i < weapons->mounts.size(); i++)
   {
      Weapon *x = weapons->getWeapon(i);
      if (x && x->typeId == w->typeId)
         return i;
   }
   for (i = 0; i < mount; i++)
   {
      Weapon *x = weapons->getWeapon(i);
      if (x && x->typeId == w->typeId)
         return i;
   }
   return -1;
}

// 0x47c9d8 (retail name Vehicle::loadFireAI): loads the .ai net `name` once per weapon mount and binds its four state names to the mount's floats
bool Vehicle::loadFireAI(const char *name)
{
   if (*name == 0)
      return false;
   ResourceManager *rm = getResourceManager(manager);
   if (rm)
   {
      Resource<BayesNet> res = rm->load(name, true);
      if (res.operator bool())
      {
         bool ok = true;
         for (int i = 0; ok && i < weapons->mounts.size(); i++)
         {
            delete mountAI[i].net;
            mountAI[i].net = new BayesNetInstance(res);
            ok &= (mountAI[i].net != 0);
            ok &= mountAI[i].net->registerStateVariable("Range", &mountAI[i].range);
            ok &= mountAI[i].net->registerStateVariable("Weapon Lock", &mountAI[i].weaponLock);
            ok &= mountAI[i].net->registerStateVariable("Weapon Ready", &mountAI[i].weaponReady);
            ok &= mountAI[i].net->registerStateVariable("Fire", &mountAI[i].fire);
         }
         return ok;
      }
   }
   return false;
}

// 0x47cbc0 (retail name Vehicle::loadTargetPartAI): the net named in the vehicle data (+0xb0), kept at +0x768; binds the targetpart.ai states
bool Vehicle::loadTargetPartAI(const char *name)
{
   if (obj9c4 == 0)
      return false;
   if (*name == 0)
      return false;
   ResourceManager *rm = getResourceManager(manager);
   if (rm)
   {
      Resource<BayesNet> res = rm->load(name, true);
      if (res.operator bool())
      {
         netTargetPart = new BayesNetInstance(res);
         bool ok = (netTargetPart != 0);   // retail computes this and drops it: the function returns 0 on every path
         netTargetPart->registerStateVariable("Veteran", &ai_Veteran);
         netTargetPart->registerStateVariable("Rookie", &ai_Rookie);
         netTargetPart->registerStateVariable("armed", &ai_armed);
         netTargetPart->registerStateVariable("unarmed", &ai_unarmed);
         netTargetPart->registerStateVariable("Left", &ai_Left);
         netTargetPart->registerStateVariable("Right", &ai_Right);
         netTargetPart->registerStateVariable("Straight", &ai_Straight);
         netTargetPart->registerStateVariable("targetLeftBody", &ai_targetLeftBody);
         netTargetPart->registerStateVariable("targetRightBody", &ai_targetRightBody);
         netTargetPart->registerStateVariable("targetBody", &ai_targetBody);
         netTargetPart->registerStateVariable("targetWeapon", &ai_targetWeapon);
         netTargetPart->registerStateVariable("targetRandom", &ai_targetRandom);
      }
   }
   return false;
}

// 0x47cd94 (retail name Vehicle::loadManeuverAI): the net named at data+0xd0, kept at +0x76c; binds the 30 maneuver states
bool Vehicle::loadManeuverAI(const char *name)
{
   if (obj9c4 == 0)
      return false;
   if (*name == 0)
      return false;
   ResourceManager *rm = getResourceManager(manager);
   if (rm)
   {
      Resource<BayesNet> res = rm->load(name, true);
      if (res.operator bool())
      {
         netManeuver = new BayesNetInstance(res);
         bool ok = (netManeuver != 0);
         ok &= netManeuver->registerStateVariable("TrgtYes", &ai_TrgtYes);
         ok &= netManeuver->registerStateVariable("TrgtNo", &ai_TrgtNo);
         ok &= netManeuver->registerStateVariable("TFYes", &ai_TFYes);
         ok &= netManeuver->registerStateVariable("TFNo", &ai_TFNo);
         ok &= netManeuver->registerStateVariable("Undetected", &ai_Undetected);
         ok &= netManeuver->registerStateVariable("Detected", &ai_Detected);
         ok &= netManeuver->registerStateVariable("Targetuers1", &ai_Targetuers1);
         ok &= netManeuver->registerStateVariable("Targetuers2", &ai_Targetuers2);
         ok &= netManeuver->registerStateVariable("Targetuersn", &ai_Targetuersn);
         ok &= netManeuver->registerStateVariable("AgrHi", &ai_AgrHi);
         ok &= netManeuver->registerStateVariable("AgrLo", &ai_AgrLo);
         ok &= netManeuver->registerStateVariable("fitHi", &ai_fitHi);
         ok &= netManeuver->registerStateVariable("fitLo", &ai_fitLo);
         ok &= netManeuver->registerStateVariable("Frontal", &ai_Frontal);
         ok &= netManeuver->registerStateVariable("Behind", &ai_Behind);
         ok &= netManeuver->registerStateVariable("armed", &ai_armed);
         ok &= netManeuver->registerStateVariable("unarmed", &ai_unarmed);
         ok &= netManeuver->registerStateVariable("DmgHi", &ai_DmgHi);
         ok &= netManeuver->registerStateVariable("DmgMed", &ai_DmgMed);
         ok &= netManeuver->registerStateVariable("DmgLo", &ai_DmgLo);
         ok &= netManeuver->registerStateVariable("circle", &ai_circle);
         ok &= netManeuver->registerStateVariable("flank", &ai_flank);
         ok &= netManeuver->registerStateVariable("zigzag", &ai_zigzag);
         ok &= netManeuver->registerStateVariable("snipe", &ai_snipe);
         ok &= netManeuver->registerStateVariable("ram", &ai_ram);
         ok &= netManeuver->registerStateVariable("straffe", &ai_straffe);
         ok &= netManeuver->registerStateVariable("straightstop", &ai_straightstop);
         ok &= netManeuver->registerStateVariable("Veteran", &ai_Veteran);
         ok &= netManeuver->registerStateVariable("Rookie", &ai_Rookie);
         return ok;
      }
   }
   return false;
}

// 0x47d130 (retail name Vehicle::loadRetreatAI): the net named at data+0xf0, kept at +0x770; binds the retreat states
bool Vehicle::loadRetreatAI(const char *name)
{
   if (obj9c4 == 0)
      return false;
   if (*name == 0)
      return false;
   ResourceManager *rm = getResourceManager(manager);
   if (rm)
   {
      Resource<BayesNet> res = rm->load(name, true);
      if (res.operator bool())
      {
         netRetreat = new BayesNetInstance(res);
         bool ok = (netRetreat != 0);
         ok &= netRetreat->registerStateVariable("agrHi", &ai_AgrHi);
         ok &= netRetreat->registerStateVariable("agrLo", &ai_AgrLo);
         ok &= netRetreat->registerStateVariable("imArmed", &ai_imArmed);
         ok &= netRetreat->registerStateVariable("imUnarmed", &ai_imUnarmed);
         ok &= netRetreat->registerStateVariable("fitHi", &ai_fitHi);
         ok &= netRetreat->registerStateVariable("fitLo", &ai_fitLo);
         ok &= netRetreat->registerStateVariable("retreat", &ai_retreat);
         return ok;
      }
   }
   return false;
}
