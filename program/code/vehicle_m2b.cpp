// Reconstruction (part b of the Vehicle file A between 0x4701c4 and 0x4728fc, Starsiege-only; retail 1.000 0x471ee4-0x471ef0: the regen event handler (sub_471ee4); matcher veh7). A copy of the functions of vehicle_m2.cpp (draft, which holds the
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

// 0x471ee4 (GUESS 0.2): the handler of the regen event (part number at +0x20)
bool Vehicle::sub_471ee4(const SimEvent *ev)
{
   sub_472688(((const ESRegenEvent *)ev)->part);
   return true;
}
