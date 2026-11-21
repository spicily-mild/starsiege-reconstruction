// Reconstruction (part a of the Vehicle file A between 0x4701c4 and 0x4728fc, Starsiege-only; retail 1.000 0x47170c-0x471854: the smoothed level (sub_47170c, sub_471734); matcher veh7). A copy of the functions of vehicle_m2.cpp (draft, which holds the
// evidence and the other functions of the range). All names are GUESSES, see vehicle_p.h, vehicle_m.h and vehicle_m2.h.
#include "vehicle_m2.h"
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

// 0x47170c (GUESS 0.2): sets the goal of the smoothed level at +0x434 and starts the ramp
void Vehicle::sub_47170c(float goal)
{
   levelGoal = goal;
   levelRamp = 1;
   levelTime = manager->getCurrentTime();
}

// 0x471734 (GUESS 0.2): steps the smoothed level toward its goal (4/3 of the elapsed time per step) and returns it; it never falls below the value of the +0xaf8 object
float Vehicle::sub_471734()
{
   float t = manager->getCurrentTime();
   float v = obj0af8.sub_40e028();
   if (levelNow < v)
      levelNow = v;
   if (levelRamp)
   {
      if (levelGoal < v)
         levelGoal = v;
      float dt = t - levelTime;
      float diff = levelGoal - levelNow;
      float step = 1.3333334f * dt;
      if (diff > 0.0f)
      {
         if (diff > step)
            levelNow += step;
         else
         {
            levelNow = levelGoal;
            levelRamp = 0;
         }
      }
      else
      {
         if (-step > diff)
            levelNow -= step;
         else
         {
            levelNow = levelGoal;
            levelRamp = 0;
         }
      }
   }
   levelTime = t;
   return levelNow;
}
