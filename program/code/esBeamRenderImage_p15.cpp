// Reconstruction (partial file p15 of esBeamRenderImage.cpp, retail 1.000 0x4916c0-0x491d64: ESBeam::sub_4916c0, 1700 B). Pass 5 (beam5, 2026-11-28).
// File bounds: see esBeamRenderImage.cpp. Names GUESSES (0.2). What the code shows: the node count (ceil(ff8 / duration) + 1 when duration < f6c, else 1),
// `new ESBeamRenderImage[n]` (retail __vector_new_(0, 200, n, 0x213, ctor 0x49411c, 0, 0): this is the user that makes the implicit ESBeamRenderImage
// constructor), the nodes' vectors zeroed, on the server the target found by id f9c (deleteNotify) and the second point (origin through the target's
// transform query 0x401); on the client the node flags and the time fraction; the object added to the container 7 (slot 0x78); the second end
// pd0 (placed through the second object's query 0x495 when data->f10c < 1.0), the seed, and the first segment 0x491d64.
// sources.py ESBeam / RandomGen (2026-11-28): nothing beyond the earlier passes; 0x6458ac is Tribes' Random::setSeed (the call casts rng, a RandomGen).
#define ESBEAM_CTOR_PART
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "esBeamRenderImage_p.h"

void ESBeam::sub_4916c0()
{
   if (!(data->duration < data->f6c))
      nodeCount = 1;
   else
      nodeCount = (int)(ceil(data->ff8 / data->duration) + 1.0f);
   nodes = new ESBeamRenderImage[nodeCount];
   for (int i = 0; i < nodeCount; i++)
   {
      nodes[i].prev.set(0, 0, 0);
      nodes[i].next.set(0, 0, 0);
      nodes[i].pos.set(0, 0, 0);
      nodes[i].vel.set(0, 0, 0);
   }
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      target = (BeamVictim *)manager->findObject(f9c);
      if (target)
         deleteNotify(target);
   }
   Point3F pt;
   if (target)
   {
      SimObjectTransformQuery q;
      if (target->processQuery(&q))
         m_mul(origin, q.tmat, &pt);
      else
         pt = origin;
   }
   else
      pt = origin;
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      second = pb8;
      second *= data->duration;
      second += pt;
      SimContainer *root = 0;
      root = findObject(manager, 7, root);
      if (root)
         root->addObject(this);
   }
   else
   {
      for (int i = 0; i < nodeCount; i++)
      {
         nodes[i].b70 = f51c;
         nodes[i].fc0 = data->ff4;
      }
      f504 = data->f9c;
      f500 = (data->fa0 - data->f9c) / data->f6c;
      SimContainer *root = 0;
      root = findObject(manager, 7, root);
      if (root)
         root->addObject(this);
   }
   if (data->f10c < 1.0f)
   {
      if (data->f108 && notifyObj)
      {
         fe0 = (notifyObj->getType() & 0x200) != 0;
         if (!fe0)
         {
            BeamQuery495 q2;
            Point3F v;
            Point3F out;
            if (notifyObj->processQuery(&q2))
            {
               pd0 = q2.tm.p;
               RMat3F rm = q2.tm;
               m_mul(v, rm, &out);
               pd0 += out;
            }
            else
            {
               pd0 = pb8;
               pd0 *= data->f6c - data->duration;
               pd0 += second;
            }
         }
      }
      else
      {
         pd0 = pb8;
         pd0 *= data->f6c - data->duration;
         pd0 += second;
      }
   }
   if (data->f110 > 0.0f)
   {
      if (SimGame::get()->getManager(SimGame::SERVER) == manager)
         f100 = ((Random *)&beamRandom)->getInt();   // 0x645938 is Tribes' Random::getInt (name table)
      ((Random *)&rng)->setSeed(f100);   // 0x6458ac Random::setSeed (rng is a RandomGen, same size; the name table knows the Tribes class)
   }
   fe4 = 0;
   curNode = -1;
   nextNode = 0;
   fe8 = 0;
   fec = -data->ff8;
   sub_491d64(&pt, &pb8, 0);
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
      nodes->vel = pb8;
   else
   {
      nodes->vel = second;
      nodes->vel -= nodes->pos;
      nodes->vel *= 1.0f / data->duration;
   }
}
