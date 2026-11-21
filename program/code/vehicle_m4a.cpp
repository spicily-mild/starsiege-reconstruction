// Reconstruction (part m4a of the Vehicle file A between 0x46ab2c and 0x46d6c4, Starsiege-only; retail 1.000 0x46b474-0x46b4cc: the first two event helpers; matcher veh9). A copy of the functions of vehicle_m4.cpp (draft, which holds the
// evidence and the other functions of the range). All names are GUESSES, see vehicle_p.h, vehicle_m.h, vehicle_m2.h and vehicle_m4.h.
#include "vehicle_m4.h"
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

// 0x46b474 (GUESS 0.2): an event naming an object: the onScan script (+0x35c) is called with this vehicle's id string, the object's id and the display name for no team
bool Vehicle::sub_46b474(const SimEvent *ev)
{
   char buf[8];
   itoa(((const ObjEvent *)ev)->obj->getId(), buf, 10);
   executeVehicleScript(this, 4, &scr35c, idString, buf, sub_46fca4(-1));
   return true;
}

// 0x46b4c0 (GUESS 0.2): remembers the event's flag (read and cleared by processQuery case 0x496)
bool Vehicle::sub_46b4c0(const SimEvent *ev)
{
   flag63c = ((const FlagEvent *)ev)->flag;
   return true;
}
