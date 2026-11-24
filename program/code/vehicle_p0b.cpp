// Reconstruction (part b of the middle of the Vehicle file A, Starsiege-only; retail 1.000 0x4757d4-0x475b18: the collision damage sub_4757d4 and Vehicle::setMode, the base of
// Tank::setMode; a copy of the functions of vehicle_p0.cpp, which holds the evidence and the functions that are not exact; all names are GUESSES, see vehicle_p.h).
#include "vehicle_p.h"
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

// 0x4757d4 (GUESS name 0.3): damage from a collision: the excess of the speed over a limit (18, and with a hazard-type other object whose value is not above 10 a bonus 18) times
// the mass gives the damage that a SimDamageEvent (type 1) carries to the other object; then the radius damage around the hit point; unless the damage ran, the vehicle
// goes to mode 2
void Vehicle::sub_4757d4(Obj604 *other, const Point3F *p, char applyDamage)
{
   Point3F v = vel304;
   float excess = v.lenf();
   excess -= 18.0f;
   ObjHazard *hz = 0;
   BitSet32 t = other->getType();
   if (t & 0x1000)
   {
      hz = (ObjHazard *)other;
      if (hz->f20c <= 10.0f)
         excess += 18.0f;
   }
   if (applyDamage == 0 || excess < 0.0f)
   {
      setMode(2);
      return;
   }
   float dmg = coefficient.mass * excess * 2.0f;
   char plain = (hz == 0 || hz->notBit2());
   SimDamageEvent ev;
   ev.origin = id;
   ev.mv = *p;
   ev.mv -= getTransform().p;
   ev.damageValue = 0.25f * dmg;
   if (flags714 & 0x800000)
      ev.damageValue = 2.5f * ev.damageValue;
   ev.damageType = 1;
   ev.collisionInfo = new SimCollisionInfo;
   ev.collisionInfo->object = this;
   ev.collisionInfo->image = 0;
   other->processEvent(&ev);
   delete ev.collisionInfo;
   if (flags714 & 0x800000)
      dmg = 0.5f * dmg;
   sub_475dc0(p, id, obj594->getShape().fRadius, dmg);
   if (plain == 0 || hz == 0 || hz->notBit2())
      setMode(2);
}

// 0x475a30 (vtable slot 55, retail: the base of Tank::setMode, called by it and by Herc): tells every client that ghosts this vehicle about the new mode: a
// guaranteed, ordered message to the ghost on that client (the sender id is the client's)
void Vehicle::setMode(int newMode)
{
   SimSet *clients = (SimSet *)manager->findObject(0x24);
   for (int i = 0; i < clients->size(); i++)
   {
      Net::GhostManager *gm = (Net::GhostManager *)(*clients)[i];
      int index = gm->getGhostIndex(this);
      if (index != -1)
      {
         SimMessageEvent *ev = new SimMessageEvent;
         ev->flags |= 0x19;
         ev->message = newMode;
         ev->address.set(index, gm->getOwner()->getId());
         manager->postCurrentEvent(ev);
      }
   }
}

