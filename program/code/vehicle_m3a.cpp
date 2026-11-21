// Reconstruction (part m3a of the Vehicle file A between 0x46d6c4 and 0x4701c4, Starsiege-only; retail 1.000 0x46f0ac-0x46f0c8: the lock reset (sub_46f0ac); matcher veh8). A copy of the functions of vehicle_m3.cpp (draft, which holds the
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

// 0x46f0ac (GUESS 0.2): resets the weapons' cooldowns (WeaponArray 0x496c94) and makes the current target the locked one
void Vehicle::sub_46f0ac()
{
   weapons->resetCooldowns();
   unk608 = unk604;
}
