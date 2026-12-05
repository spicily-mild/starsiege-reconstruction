// Reconstruction (draft of the Vehicle file A between 0x46d6c4 and 0x4701c4, Starsiege-only; retail 1.000; matcher veh8, 2026-11-21). All names are GUESSES (see vehicle_p.h, vehicle_m3.h).
// Bounds: no file boundary inside the range (no static ctor/dtor pair, no type descriptors, no helper-set copy, no template group); every function uses Vehicle members. The Targeteur event
// (RTTI TargeteurChangedEvent, 40 B, vtable 0x6c62a4, descriptor 0x47ad24 inside file A's end block) is built inline by 0x46f30c (setTarget): that part emits its communals.
// Written (retail order): getUpdatePriority 0x46eed0 (slot 23), 0x46f0ac, getEyePosition 0x46f0c8 (slot 72), 0x46f10c, 0x46f1bc, 0x46f244, 0x46f844, 0x46f9c0, 0x46fb34, 0x46fc4c, 0x46fc80, 0x46fca4, 0x46fd84,
// 0x46fe20, 0x46fe98, 0x46ff84. Exact and swapped: vehicle_m3a (0x46f0ac), m3b (0x46f10c, 0x46f1bc), m3c (0x46fb34, 0x46fc4c, 0x46fc80). Exact but unswappable (their literals start at 0x6c5e9b, mid-dword, after
// the unwritten inspectWrite): 0x46fe20, 0x46fe98, 0x46ff84. DIFF at the stop rule: see recon/notes/reports/veh8_2026-11-21.md. Not written: inspectRead 0x46d6c4, inspectWrite 0x46dad4, 0x46e174 (slot 27),
// setTarget 0x46f30c (builds the TargeteurChangedEvent 0x452 and DamageChangedEvent 0x451 inline, sends a SimMessageEvent 0x17; layout and flow read off the decompilation, see the report).
#include "vehicle_m3.h"
#include "PlayerManager.h"
#include <string.h>
#include <stdlib.h>
#include "console.h"
#include <m_base.h>
#include "simTagDictionary.h"
#include <stdarg.h>
#include <memstrm.h>
#include <stdio.h>
#include <m_trig.h>
#include <m_quat.h>
#include <m_euler.h>
#include "simAction.h"
#include "netGhostManager.h"
#include "simTerrain.h"
#include "simDamageEv.h"
#include <m_dot.h>
#include <m_mul.h>
#include <m_mat3.h>

// 0x46f0ac (GUESS 0.2): resets the weapons' cooldowns (WeaponArray 0x496c94) and makes the current target the locked one
void Vehicle::sub_46f0ac()
{
   weapons->resetCooldowns();
   unk608 = unk604;
}

// 0x46f0c8 (vtable slot 72, scripting-table name getEyePosition; GUESS 0.3: Vehicle's own form: the translation of the eye transform)
Point3F Vehicle::getEyePosition()
{
   Point3F p;
   TMat3F eye;
   getEyeTransform(&eye);
   p = eye.p;
   return p;
}

// 0x46f10c (GUESS 0.2): the position of the target (copied to out when given) lies in front of the eye position (dot product of the eye position with the offset to the target > 0)
bool Vehicle::sub_46f10c(Point3F *out)
{
   if (unk604 == 0)
      return false;
   Point3F eye = getEyePosition();
   Point3F p = unk604->getTransform().p;
   if (out)
      *out = p;
   p -= xform.p;
   return m_dot(eye, p) > 0.0f;
}

// 0x46f1bc (GUESS 0.2): the current target is the locked one, the current weapon is ready (cooldown over, ammunition left) and the target is in front
bool Vehicle::sub_46f1bc()
{
   if (unk604 == 0 || unk604 != unk608)
      return false;
   Weapon *w = weapons->getCurrentWeapon();
   if (w)
   {
      if (w->cooldownReady() && (!w->data->useAmmo || w->ammo > 0))
         return sub_46f10c(0);
   }
   return false;
}

// 0x46f244 (GUESS 0.2): lock-on test: a target that is not the locked one resets the lock; on a machine other than the server's the lock is simply reported; on the server a weapon must be ready and the target in front, and a vehicle target (bit 0x200) is told once
bool Vehicle::sub_46f244()
{
   if (unk604 == 0)
      return false;
   if (unk604 != unk608)
   {
      sub_46f0ac();
      flag710 = 0;
      return false;
   }
   if (SimGame::get()->getManager(SimGame::SERVER) != manager)
      return true;
   if (!computerOn)
   {
      sub_46f0ac();
      return false;
   }
   if (weapons->anyCooldownReady() && sub_46f10c(0))
   {
      if (!flag710)
      {
         if (unk604->getType() & 0x200)
         {
            unk604->sub_46963c(controlType, 2);
            flag710 = 1;
         }
      }
      return true;
   }
   flag710 = 0;
   return false;
}

// 0x46fc4c (GUESS 0.2): the second word of an element of the vector at +0x31c is the id
bool Vehicle::sub_46fc4c(int id)
{
   for (TargetEntry *it = list31c.begin(); it != list31c.end(); it++)
      if (id == it->value)
         return true;
   return false;
}

// 0x46fc80 (GUESS 0.2): the index of the element of the vector at +0x31c whose first word is the id, -1 when there is none
int Vehicle::sub_46fc80(int id)
{
   int i = 0;
   TargetEntry *it = list31c.begin();
   for (; i < list31c.size(); i++, it++)
      if (id == it->id)
         return i;
   return -1;
}

// 0x46fca4 (GUESS 0.2): the name shown for this vehicle to the machine of team `team`: for a player's vehicle (controlType != 0x800) the name of the player's record, for an AI vehicle (0x800) the pilot's name (+0x9c4 record) or the string at +0x9c0; an AI vehicle of a hostile team that is not targeted by us gets the tag text of its definition instead
int Vehicle::sub_46fca4(int team)
{
   if (controlType == 0x800 && team != -1)
   {
      BYTE viewer = team;
      BYTE mine = unk428;
      if (!((viewer == 0 || mine == 0) ? false : (hostileMask[sub_4194c4(viewer)] & mine) == 0) && !flag20c)
         goto shortName;
   }
   if (controlType != 0x800)
   {
      SimManager *m = manager;
      SimObject *po = m->findObject(0x273);
      PlayerManager *pm = dynamic_cast<PlayerManager *>(po);
      PlayerManager::PlayerRep *rep = pm->findClient(controlType);
      return (int)rep->name;
   }
   if (obj9c4 && obj9c4->name)
      return (int)obj9c4->name;
   char *s = str9c0;
   if (s)
      return (int)s;
shortName:
   return (int)SimTagDictionary::getString(manager, def->nameTag);
}

// 0x46fd84 (GUESS 0.2): the id of whoever last damaged the vehicle (the vehicle's own id when there is none, it is the vehicle itself, or the attacker is a vehicle or static shape (type bits 0x4200) of a hostile team)
int Vehicle::sub_46fd84()
{
   int r = getId();
   if (attackerId != 0 && attackerId != getId())
   {
      SimObject *o = manager->findObject(attackerId);
      if (o)
      {
         if ((o->getType() & 0x4200) == 0)
            r = attackerId;
         else
         {
            bool hostile = isAllied(((Obj604 *)o)->getTeam(), unk428);
            if (!hostile)
               r = attackerId;
         }
      }
   }
   return r;
}

// 0x46fb34 (GUESS 0.3): updates the sensor (Sensor 0x54d938) and targets the first contact of the type bits 0x800200 (vehicle or static shape) that is hostile to this side (`friendly` set: not hostile); no contact: no target
void Vehicle::sub_46fb34(char friendly)
{
   sensor.sub_54d938(this, 1, getTransform().p, 0.0f);
   SensorList &l = sensor.contacts;
   for (SensorEntry *e = l.begin(); e != l.end(); e++)
   {
      if (e->type.test(0x800200))
      {
         if (friendly)
         {
            if (isHostile(unk428, e->team))
               goto pick;
         }
         if (!friendly)
         {
            if (isAllied(unk428, e->team))
            {
pick:
               setTarget(manager->findObject(e->id));
               return;
            }
         }
      }
   }
   setTarget(0);
}

// 0x46f844 (GUESS 0.3): the next contact (type bits 0x800200) after the current target, wrapping around, that is hostile to this side (`friendly` set: not hostile); coming back to the current target ends in no target; no contact list entries or no target: see sub_46fb34
void Vehicle::sub_46f844(char friendly)
{
   if (unk604 == 0)
      sub_46fb34(friendly);
   else
   {
      SensorList &l = sensor.contacts;
      if (l.size() == 0)
         setTarget(0);
      else
      {
         SensorEntry *e;
         for (e = l.begin(); e != l.end(); e++)
            if (unk604->getId() == e->id)
               break;
         SensorEntry *n = e + 1;
         if (e + 1 == l.end())
            n = l.begin();
         e = n;
         do
         {
            do
            {
               do
               {
                  if (unk604->getId() == e->id)
                  {
                     setTarget(0);
                     return;
                  }
                  {
                     SensorEntry *t = l.end();
                     e++;
                     if (e == t)
                        e = l.begin();
                  }
               } while (!e->type.test(0x800200));
               if (friendly)
               {
                  if (isHostile(unk428, e->team))
                     goto pick;
               }
            } while (friendly);
         } while (!isAllied(unk428, e->team));
pick:
         setTarget(manager->findObject(e->id));
      }
   }
}

// 0x46f9c0 (GUESS 0.3): as sub_46f844, walking backwards from the current target
void Vehicle::sub_46f9c0(char friendly)
{
   if (unk604 == 0)
      sub_46fb34(friendly);
   else
   {
      SensorList &l = sensor.contacts;
      if (l.size() == 0)
         setTarget(0);
      else
      {
         SensorEntry *e;
         for (e = l.begin(); e != l.end(); e++)
            if (unk604->getId() == e->id)
               break;
         if (e == l.begin())
            e = l.end();
         e--;
         for (;;)
         {
            if (unk604->getId() == e->id)
            {
               setTarget(0);
               return;
            }
            SensorEntry *c = e;
            if (e == l.begin())
               c = l.end();
            e = c - 1;
            if (!c[-1 + 0].type.test(0x800200))
               continue;
            if (friendly)
            {
               if (isHostile(unk428, c[-1].team))
                  break;
               continue;
            }
            if (isAllied(unk428, c[-1].team))
               break;
         }
         setTarget(manager->findObject(e->id));
      }
   }
}

// 0x46fe20 (GUESS 0.3): on a machine other than the server's, for the vehicle of the local client without AI pilot (flag +0x9b8 clear): writes the sensor settings to the console variables $hudPref::sensorActive and ::sensorRange, then the weapon groups
void Vehicle::sub_46fe20()
{
   if (SimGame::get()->getManager(SimGame::SERVER) != manager && !hudExtra)
   {
      if (manager->getId() == controlType && !unk9b8)
      {
         Console->setIntVariable("$hudPref::sensorActive", sensor.sub_54d5d0());
         Console->setFloatVariable("$hudPref::sensorRange", sensor.sensorRange);
         sub_46fe98();
      }
   }
}

// 0x46fe98 (GUESS 0.3): for each of the 4 weapon groups writes $hudPref::weaponGroup%dSelected (the current mount), ...%dMode and, except for the 4th group, one ...%dWeapon%d flag per mount; finally $hudPref::weaponGroup (the current group)
void Vehicle::sub_46fe98()
{
   if (weapons)
   {
      int g;
      for (g = 0; g <= 3; g++)
      {
         WeaponGroup *grp = weapons->getGroup(g);
         if (grp)
         {
            char name[80];
            sprintf(name, "$hudPref::weaponGroup%dSelected", g);
            Console->setIntVariable(name, grp->getCurrent());
            sprintf(name, "$hudPref::weaponGroup%dMode", g);
            Console->setIntVariable(name, grp->mode);
            if (g != 3)
            {
               for (int i = 0; i < weapons->mounts.size(); i++)
               {
                  sprintf(name, "$hudPref::weaponGroup%dWeapon%d", g, i);
                  Console->setBoolVariable(name, grp->isMember(i));
               }
            }
         }
      }
      Console->setIntVariable("$hudPref::weaponGroup", weapons->curGroup);
   }
}

// 0x46ff84 (GUESS 0.3): the reverse of sub_46fe20: on a machine other than the server's, for the vehicle of the local client without AI pilot, reads the $hudPref:: variables back into the sensor and the weapon groups (the sensor range is clamped to 0.01..1); then a ghost that is flagged (isFlagged) and has exactly two mounts is sent the weapon command 0x7a126 once
void Vehicle::sub_46ff84()
{
   if (SimGame::get()->getManager(SimGame::SERVER) != manager && !hudExtra)
   {
      if (manager->getId() == controlType && !unk9b8)
      {
         sensor.sub_54d5bc(Console->getIntVariable("$hudPref::sensorActive", 0));
         float range = Console->getFloatVariable("$hudPref::sensorRange", 1.0f);
         sensor.sensorRange = max(0.01f, min(range, 1.0f));
         if (weapons)
         {
            int g;
            for (g = 0; g <= 3; g++)
            {
               WeaponGroup *grp = weapons->getGroup(g);
               if (grp)
               {
                  char name[80];
                  sprintf(name, "$hudPref::weaponGroup%dSelected", g);
                  grp->setCurrent(Console->getIntVariable(name, 0));
                  sprintf(name, "$hudPref::weaponGroup%dMode", g);
                  grp->mode = Console->getIntVariable(name, 0);
                  if (g != 3)
                  {
                     for (int i = 0; i < weapons->mounts.size(); i++)
                     {
                        sprintf(name, "$hudPref::weaponGroup%dWeapon%d", g, i);
                        grp->setMember(i, Console->getBoolVariable(name, true));
                     }
                  }
               }
            }
            weapons->curGroup = Console->getIntVariable("$hudPref::weaponGroup", 0);
         }
      }
   }
   if (isGhost() && (hudExtra || !unk6c5b1c) && isFlagged())
   {
      if (SimGame::get()->getManager(SimGame::SERVER) != manager && weapons && weapons->mounts.size() == 2)
      {
         weapons->command(0x7a126, 1.0f);
         unk6c5b1c = true;
      }
   }
}

// 0x46eed0 (slot 23, SimNetObject::getUpdatePriority; GUESS 0.4: the Tribes GameBase form, simplified in Starsiege): the camera object itself and a camera at the vehicle's position get 9999, the vehicle the camera object is controlling gets 8888; otherwise 1 - distance / visible distance, times 0.7 when the vehicle is behind the camera's view direction, plus 0.05 per skipped update
// vehm round: 96.4%; left: retail takes &camInfo->pos (lea ebx+4 -> [ebp-0x30]) BEFORE copying getTransform().p into the temp; tried named locals, reference to pos, operator-, cast spelling (all worse)
float Vehicle::getUpdatePriority(CameraInfo *camInfo, DWORD updateMask, int updateSkips)
{
   if (posNear(camInfo->pos, getTransform().p) || this == camInfo->camera)
      return 9999.0f;
   if (camInfo->camera && (camInfo->camera->getType() & 0x200) && this == (Vehicle *)((Vehicle *)camInfo->camera)->unk604)
      return 8888.0f;
   float priority = 1.0f - (Point3F(getTransform().p) -= camInfo->pos).lenf() / (float)visibleDistance;
   Point3F w = getTransform().p;
   w -= camInfo->pos;
   if (!(m_dot(w, camInfo->orientation) > 0.0f))
      priority *= 0.7f;
   priority = updateSkips * 0.05f + priority;
   return priority;
}
