// Reconstruction (part m4c of the Vehicle file A between 0x46ab2c and 0x46d6c4, Starsiege-only; retail 1.000 0x46d0c0-0x46d2b8: the message senders; matcher veh9). A copy of the functions of vehicle_m4.cpp (draft, which holds the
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

// 0x46d0c0 (GUESS 0.2): the +0xa04 object's float goes through the helper at +0xac0 together with the +0xa24 value; message 0xa or 0xb (by its answer) is sent to the controller, on the server only
void Vehicle::sub_46d0c0()
{
   int msg;
   if (sub0a04.pbc.sub_40e204(&sub0a04.f20, this, sub0a04.getCapacity(), SimGame::get()->getManager(SimGame::SERVER) == manager))
      msg = 0xb;
   else
      msg = 0xa;
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      sub0a04.f3c = 1;
      sub_46d208(msg);
   }
}

// 0x46d13c (GUESS 0.2): the +0x9c8 object's two floats: when the first is above 0.01 the product goes through the helper at +0xab0 (message 0xd or 0xe by its answer) and
// the object is set to the ratio; message 0xc otherwise; sent to the controller, on the server only (the net object is marked for an update first)
void Vehicle::sub_46d13c()
{
   int msg = 0xc;
   float a = obj9c8.sub_54cb44();
   float b = obj9c8.sub_54ca58() * a;
   if (a > 0.01)
   {
      if (sub0a04.p60.o4c.sub_40e204(&b, this, a, SimGame::get()->getManager(SimGame::SERVER) == manager))
         msg = 0xe;
      else
         msg = 0xd;
      obj9c8.sub_54cabc(b / a);
   }
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      setMaskBits(0x40);
      sub_46d208(msg);
   }
}

// 0x46d208 (GUESS 0.2, declared in vehicle_p.h): sends the message `a` to the machine of the controlling client, as a guaranteed message to this vehicle's ghost there
void Vehicle::sub_46d208(int a)
{
   SimMessageEvent *ev = new SimMessageEvent;
   ev->flags |= 0x19;
   ev->message = a;
   ClientObj *c = (ClientObj *)manager->findObject(controlType);
   int index = c ? c->gm->getGhostIndex(this) : -1;
   if (index >= 0)
   {
      ev->address.set(index, controlType);
      manager->postCurrentEvent(ev);
   }
}
