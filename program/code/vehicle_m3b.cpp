// Reconstruction (part m3b of the Vehicle file A between 0x46d6c4 and 0x4701c4, Starsiege-only; retail 1.000 0x46f10c-0x46f244: target in front, lock and ready (sub_46f10c, sub_46f1bc); matcher veh8). A copy of the functions of vehicle_m3.cpp (draft, which holds the
// evidence and the other functions of the range). All names are GUESSES, see vehicle_p.h, vehicle_m.h, vehicle_m2.h and vehicle_m3.h.
#include "vehicle_m3.h"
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
