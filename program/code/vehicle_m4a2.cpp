// Reconstruction (part m4a2 of the Vehicle file A, Starsiege-only; retail 1.000 0x46b474-0x46b6f8: the two event helpers of m4a plus sub_46b4cc). Replaces vehicle_m4a. Functions copied from vehicle_m4a.cpp and vehicle_m4.new.cpp (wf_46b4cc); all names are GUESSES.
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
#include "simLightGrp.h"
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

// 0x46b4cc (GUESS 0.2): another vehicle enters (ev->add) or leaves the vector of contacts at +0x31c (the ids and control types); an AI vehicle far away (>= 1500) is not
// reported to the controller; the script at +0x368 (onTargeted) is told of an arrival
bool Vehicle::sub_46b4cc(const ContactEvent *ev)
{
   if (ev->add)
   {
      Vector<TargetEntry> &l = list31c;
      int id = ev->other->getId();
      int ct = ev->other->controlType;
      TargetEntry p;
      p.id = id;
      p.value = ct;
      l.push_back(p);
      setMaskBits(8);
      char buf[8];
      int dist[1];
      if (ev->other->controlType != 0x800 || (Point3F(ev->other->getTransform().p) -= getTransform().p).len() < 1500.0f)
         ((Obj604 *)this)->sub_46963c(ev->other->controlType, 0);
      itoa(ev->other->getId(), buf, 10);
      executeVehicleScript(this, 3, &scr368, idString, buf);
   }
   else
   {
      int id = ev->other->getId();
      for (TargetEntry *it = list31c.begin(); it != list31c.end(); it++)
      {
         if (id == it->id)
         {
            list31c.erase(it);
            if (ev->other->controlType != 0x800 || (Point3F(ev->other->getTransform().p) -= getTransform().p).len() < 1500.0f)
               ((Obj604 *)this)->sub_46963c(ev->other->controlType, 1);
            break;
         }
      }
   }
   return true;
}
