// Reconstruction (part b of the Vehicle file A between 0x4728fc and 0x475220, Starsiege-only; retail 1.000 0x474d68-0x474d98: sub_474d68; matcher veh6).
// A copy of the function of vehicle_m1.cpp (draft, which holds the evidence and the other functions of the range). All names are GUESSES, see vehicle_p.h and vehicle_m.h.
#include "vehicle_m.h"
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


// 0x474d68 (GUESS 0.2)
void Vehicle::sub_474d68()
{
   if (!manager->isServer())
   {
      if (obj9c8.sub_54cb00())
         announce(0x72bfa, 0);
   }
}

