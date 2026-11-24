// Reconstruction (part m4b of the Vehicle file A between 0x46ab2c and 0x46d6c4, Starsiege-only; retail 1.000 0x46c930-0x46cdc0: the processQuery case helpers, with 0x46cd58 since 2026-11-21 (one name for its Tank/Herc callers); matcher veh9). A copy of the functions of vehicle_m4.cpp (draft, which holds the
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

// 0x46c930 (processQuery case 0x401, GUESS 0.2): hands out the transform of the vehicle (that of the part it rides on, advanced to now, when there is one; on a ghost the
// extrapolated copy), less the centre of the shape
bool Vehicle::sub_46c930(SimQuery *q)
{
   Query401 *r = (Query401 *)q;
   if (mode == 0)
   {
      r->tm = getTransform();
      if (obj594)
         r->off = obj594->getShape().fCenter;
      else
         r->off.set(0, 0, 0);
   }
   else if (part69c)
   {
      r->tm = part69c->xf94;
      float dt = manager->getCurrentTime() - part69c->t308;
      r->tm.p += part69c->vel194 * dt;
      if (obj594)
         r->tm.p -= obj594->getShape().fCenter;
   }
   else
   {
      if (SimGame::get()->getManager(SimGame::SERVER) != manager && isFlagged())
      {
         r->tm = xform2;
         if (obj594)
            r->tm.p -= obj594->getShape().fCenter;
      }
      else
         r->tm = getTransform();
   }
   return true;
}

// 0x46caf0 (processQuery case 0x493, GUESS 0.2): the status of the vehicle for the HUD: type bits, team, a float of the +0xaa8 object plus the definition's, the powered/sensor
// flags and the speed class (the flags 4, 8, 0x10 from the length of the velocity), the two probe floats when the systems at +0x3e4 / +0x3fc are on
// (the query is cast at every use: a local pointer for it takes the other register)
bool Vehicle::sub_46caf0(SimQuery *q)
{
   BitSet32 t = type;
   ((Query493 *)q)->bits = t;
   ((Query493 *)q)->team = unk428;
   ((Query493 *)q)->f0c = sub0a04.p60.o44.sub_466f1c() + def->f68;
   ((Query493 *)q)->flags = 0;
   ((Query493 *)q)->flags.set(1, !flags5d4.test(0x40));
   ((Query493 *)q)->flags.set(0x40, isFlag5d4_20());
   ((Query493 *)q)->flags.set(0x100, sub0a04.f30);
   ((Query493 *)q)->flags.set(0x20, flags5d4.test(0x800));
   ((Query493 *)q)->flags.set(0x80, flags5d4.test(0x1000));
   ((Query493 *)q)->flags.set(0x400, flag20b);
   float l = lVelocity.lenf();
   if (l * l >= 1e-12f)
   {
      ((Query493 *)q)->flags.set(8, l < 5.5f);
      ((Query493 *)q)->flags.set(0x10, !((Query493 *)q)->flags.test(8));
   }
   else
      ((Query493 *)q)->flags |= 4;
   if (probe3e4.on)
   {
      ((Query493 *)q)->f10 = probe3e4.sub_466f74();
      ((Query493 *)q)->flags.set(0x80, true);
   }
   if (probe3fc.on)
   {
      ((Query493 *)q)->f14 = probe3fc.sub_466fb8();
      ((Query493 *)q)->flags.set(0x200, true);
   }
   return true;
}

// 0x46cd0c (processQuery case 0x494, GUESS 0.2): hands out the type bits, the team, the control type, the definition's name tag, the shape and what slot 56 returns
bool Vehicle::sub_46cd0c(SimQuery *q)
{
   Query494 *r = (Query494 *)q;
   BitSet32 t = type;
   r->bits = t;
   r->team = unk428;
   r->nameTag = def->nameTag;
   r->ctlType = controlType;
   r->shape = obj594;
   r->mode = vfunc56();
   return true;
}

// 0x46cd58 (processQuery case 0x495, GUESS 0.2): hands out the transform and three vectors of the movement state
bool Vehicle::sub_46cd58(SimQuery *q)
{
   Query495 *r = (Query495 *)q;
   r->tm = getTransform();
   r->v38 = lVelocity;
   r->v44 = aVelocity;
   r->v50 = pos5dc.lastPos;
   return true;
}
