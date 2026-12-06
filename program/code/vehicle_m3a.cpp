// Reconstruction (part m3a of the Vehicle file A between 0x46d6c4 and 0x4701c4, Starsiege-only; retail 1.000 0x46eed0-0x46f0c8: the lock reset (sub_46f0ac); matcher veh8). A copy of the functions of vehicle_m3.cpp (draft, which holds the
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

// 0x46eed0 (slot 23, SimNetObject::getUpdatePriority; GUESS 0.4: the Tribes GameBase form, simplified in Starsiege): the camera object itself and a camera at the vehicle's position get 9999, the vehicle the camera object is controlling gets 8888; otherwise 1 - distance / visible distance, times 0.7 when the vehicle is behind the camera's view direction, plus 0.05 per skipped update
// vehm round: 96.4%; left: retail takes &camInfo->pos (lea ebx+4 -> [ebp-0x30]) BEFORE copying getTransform().p into the temp; tried named locals, reference to pos, operator-, cast spelling (all worse)
float Vehicle::getUpdatePriority(CameraInfo *camInfo, DWORD updateMask, int updateSkips)
{
   if (posNear(camInfo->pos, getTransform().p) || this == camInfo->camera)
      return 9999.0f;
   if (camInfo->camera && (camInfo->camera->getType() & 0x200) && this == (Vehicle *)((Vehicle *)camInfo->camera)->unk604)
      return 8888.0f;
   // 2026-12-06 (190th): Tribes' inline m_distf (Ml/Inc/m_dist.h:68), not a hand-written `(Point3F(a) -= b).lenf()` (96.4%): retail binds the
   // second argument's reference (lea eax,[ebx+4] -> [ebp-0x30]) BEFORE it copies the first point, as the inline's parameters are bound first.
   float priority = 1.0f - m_distf(getTransform().p, camInfo->pos) / (float)visibleDistance;
   Point3F w = getTransform().p;
   w -= camInfo->pos;
   if (!(m_dot(w, camInfo->orientation) > 0.0f))
      priority *= 0.7f;
   priority = updateSkips * 0.05f + priority;
   return priority;
}

// 0x46f0ac (GUESS 0.2): resets the weapons' cooldowns (WeaponArray 0x496c94) and makes the current target the locked one
void Vehicle::sub_46f0ac()
{
   weapons->resetCooldowns();
   unk608 = unk604;
}
