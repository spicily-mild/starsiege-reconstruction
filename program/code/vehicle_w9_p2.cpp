// Reconstruction (vehw9 part 2 of the Vehicle file A, Starsiege-only; retail 1.000 0x4728fc-0x4738f4: Vehicle::sub_4728fc (explode, GUESS name 0.4) alone, 4088 B; owns the literal
// "Vehicle::explode: componentId out of range." at 0x6c6001). File bounds and evidence: vehicle_m2.cpp / vehicle_m1.cpp head comments (middle of Vehicle file A). Names are GUESSES.
// 0x4728fc: destruction of one vehicle part (called by unpackUpdate 0x47fd5c): the part number must lie in [unk660, unk660+unk664); on a normal-mode vehicle the shape is broken up
// (inline inverse of the node transform, breakShape), every piece becomes a SimPartDebris thrown with the vehicle's velocity, the part's own piece gets the explosion/bounce sound
// settings and, when the vehicle is flagged, keeps the node transform; a SimPartDebrisCloud holds the pieces; the part's sound plays at the vehicle.
#include "vehicle_w9_p.h"
#include "hudManager_p.h"
#include "vehicleRenderImage_p.h"
#include "actionCoordinator.h"
#include "soundFX.h"
#include <string.h>
#include <stdlib.h>
#include "console.h"
#include <m_base.h>
#include <m_trig.h>
#include <m_euler.h>
#include <m_dot.h>
#include <m_mul.h>
#include <m_mat3.h>
#include <math.h>

// inline in retail (GUESS name): a random float in [lo, hi) from the global generator (unsigned / 2^32)
inline ResourceManager *getResourceManager(SimManager *m)
{
   ResHolder *holder = (ResHolder *)m->findObject(2);
   return holder ? holder->rm : 0;
}

inline float randIn(float lo, float hi) { return globalRandom.getInt() * 2.3283064e-10f * (hi - lo) + lo; }

void Vehicle::sub_4728fc(int part)
{
   char ghostSide = type.test(0x200000);
   if (def->f180 == 0)
      return;
   if (part < unk660 || unk660 + unk664 <= part)
   {
      CMDConsole::getLocked()->printf("Vehicle::explode: componentId out of range.");
   }
   else if (mode == 0)
   {
      Vector<TS::PartInstance *> parts(5);
      ResourceManager *rm = getResourceManager(manager);
      sub_472724(1);
      if (isFlagged())
      {
         ((ActionCoordinator *)manager->findObject(ActionCoordinatorId))->sub_45990c(this);
      }
      if (isFlagged())
      {
         if (node5c8(this) != -1 && node5cc(this) != -1)
         {
            TMat3F inv = obj594->xformAt(nodeIndex);
            inv.inverse();
            obj594->animateDetail(node5cc(this));
            TMat3F node = obj594->xformAt(node5c8(this));
            node.p.y = 0;
            m_mul(node, inv, &xf6d4(this));
         }
         else
            xf6d4(this).identity();
         obj9c8.remove(key510(this));
         computerOn = false;
      }
      ((VehicleRenderImage *)image)->clearSkin();
      SimObject *root = manager->findObject(7);
      float light;
      bool lit = sub_482b68(&light, &xform, obj594, root);
      for (int i = 0; i < obj594->collDetail; i++)
         obj594->animateDetail(i);
      TS::ShapeInstance::NodeInstance *start = obj594->getDetail(0);
      TS::ShapeInstance::NodeInstance *brk = sub_4688fc(part, 0);
      if (brk == 0)
         brk = start;
      TS::ShapeInstance::NodeInstance *cl = 0;
      if (((VehDefW9 *)def)->pad0[0xc] == 0)
      {
         VehicleRenderImage *im = (VehicleRenderImage *)image;
         if (obj594 && im && im->nodesA.size() != 0)
            cl = obj594->getNode(im->nodesA[0]);
      }
      else
         cl = brk;
      bool found = false;
      if (((VehDefW9 *)def)->pad0[0xc] == 0)
         TS::PartInstance::breakShape((TS::ShapeInstance *)obj594, start, brk, parts, true, *rm);
      else
         TS::PartInstance::breakShape((TS::ShapeInstance *)obj594, start, 0.85f, parts, *rm);
      bool special;
      if (((VehDefW9 *)def)->flag111)
         special = true;
      else
         special = part == unk660;
      int explId = 0x55c1e;
      float prob;
      float impulse;
      SimDebrisPartInfo *info;
      if (!special)
      {
         explId += 0x4f;
         impulse = 600.0f;
         prob = 0.75f;
         info = &vehPartInfoA[0];
      }
      else
      {
         impulse = 1200.0f;
         prob = 1.0f;
         info = &vehPartInfoB[0];
      }
      info->p = 0.8f - 0.6f * debrisDetail;
      SimPartDebris **list = new SimPartDebris *[parts.size()];
      for (int i = 0; i < parts.size(); i++)
      {
         TS::PartInstance *pi = parts[i];
         TMat3F tm;
         m_mul(pi->fRootDeltaTransform, xform, &tm);
         SimPartDebris *d = new SimPartDebris(pi, info, 1000.0f);
         list[i] = d;
         d->setPosition(tm, true);
         d->setLinearVelocity(getLinearVelocity());
         if (lit)
            d->setLighting(light);
         if (pi->getNode(1)->fNode.fName == brk->fNode.fName)
         {
            hitPos() += xform.p;
            hitPos() -= tm.p;
            d->applyImpulse(hitPos(), hitMomentum());
            if (debrisIdOf(d) != 0x5dfeb)
            {
               float one = 1.0f;
               if (randIn(0.0f, 1.0f) * one < prob)
                  d->setDuration(0.0f);
            }
         }
         else if (((VehDefW9 *)def)->impulse114 != 0.0f)
         {
            if ((getType() & 0x2000000) == 0)
            {
               Point3F imp(0.0f, 0.0f, ((VehDefW9 *)def)->impulse114 * d->getMass());
               d->applyImpulse(hitPos(), imp);
            }
            else
            {
               float m = ((VehDefW9 *)def)->impulse114 * d->getMass();
               Point3F imp;
               imp.x = randIn(-m, m) * 0.5f;
               imp.y = randIn(-m, m) * 0.5f;
               imp.z = randIn(-m, m) * 0.5f;
               d->applyImpulse(imp);
            }
         }
         pi->fRootDeltaTransform.identity();
         if (!found && cl)
         {
            for (int j = 0; j < pi->getNumNodes(); j++)
            {
               if (pi->getNode(j)->fNode.fName == cl->fNode.fName)
               {
                  d->setExplosion(explId, impulse);
                  d->setBounceSound(0x706e3, 8.0f, 0.25f);
                  if (part == unk660)
                     d->setDuration(0.0f);
                  else
                  {
                     part69c = (Part69c *)d;
                     if (ghostSide)
                     {
                        Point3F av;
                        av.x = randIn(-4.712389f, 4.712389f + 4.712389f);
                        av.y = randIn(-4.712389f, 4.712389f + 4.712389f);
                        av.z = randIn(-4.712389f, 4.712389f + 4.712389f);
                        d->setAngulerVelocity(av);
                     }
                     if (isFlagged())
                        m_mul(xf6d4(this), *pi->getNode(j)->fpTransform, &xform6a0);
                  }
                  found = true;
                  break;
               }
            }
         }
      }
      SimPartDebrisCloud *cloud = new SimPartDebrisCloud(list, parts.size());
      manager->addObject(cloud);
      if (part69c)
         deleteNotify((SimObject *)part69c);
      if (unk668 && part - unk660 < unk668->size())
      {
         int sid = (*unk668)[part - unk660];
         if (sid)
         {
            Sfx::Manager *sm = (Sfx::Manager *)manager->findObject(0x15);
            if (sm)
               sm->playAt(sid, getTransform(), Vector3F(0, 0, 0));
         }
      }
   }
}
