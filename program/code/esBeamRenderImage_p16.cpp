// Reconstruction (UNSWAPPED draft p16 of esBeamRenderImage.cpp, retail 1.000 0x491d64-0x492364: ESBeam::sub_491d64, 1512 B; not exact, 67.7% similar). Pass 5 (beam5, 2026-11-28).
// File bounds: see esBeamRenderImage.cpp. Names GUESSES. Needs ESBEAM_CTOR_PART (RandomGen member rng).
// What differs (stop rule not yet reached: one round): retail's frame has one word less above the vector d (d at ebp-0x60, mine -0x64: one temp fewer in
// the getFloat expansion), retail copies *b through eax (`mov eax, edi` first), and builds d = pd0 - a as copy plus a -= with the copy first; the rest
// (queries, normalisation, the node stores) reads equal.
#define ESBEAM_CTOR_PART
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "esBeamRenderImage_p.h"

// retail inlines the normalisation (m_asm_dot3 = m_dot, m_sqrt, literals 1.0 and 0.01f at 0x49233c/40; a vector shorter than 0.1 becomes 0,0,1)
static inline void beamNormalize(Point3F &d)
{
   float l = m_dot(d, d);
   if (l > 0.01f)
   {
      float f = 1.0f / m_sqrt(l);
      d.x *= f;
      d.y *= f;
      d.z *= f;
   }
   else
      d.set(0.0f, 0.0f, 1.0f);
}

// 0x491d64 (1512 B; GUESS 0.2 roles). Starts node curNode: a = its start point, b = the base direction (unit). While f10c < 1.0 the direction is
// re-aimed at the second end pd0 (placed through the query 0x495 of notifyObj when the flags allow it), the turn limited by f10c (dot product against
// b), then up to +-f110 of noise per component from the beam's generator, each time normalised (a zero vector becomes 0,0,1).
// The literals after the function in retail (1.0, 1e-6-like, 0.0, 2^-32 at 0x49233c..) are the compiler's.
void ESBeam::sub_491d64(Point3F *a, Point3F *b, float c)
{
   curNode = (curNode + 1) % nodeCount;
   Point3F d;
   d = *b;
   if (data->f10c < 1.0f)
   {
      if (data->f108 && fe0 && notifyObj)
      {
         Point3F v;
         BeamQuery495 q2;
         Point3F out;
         if (notifyObj->processQuery(&q2))
         {
            pd0 = q2.tm.p;
            RMat3F rm = q2.tm;
            m_mul(v, rm, &out);
            pd0 += out;
         }
      }
      d = pd0;
      d -= *a;
      beamNormalize(d);
      float cosv = m_dot(d, *b);
      if (cosv < data->f10c)
      {
         float t = (data->f10c - cosv) / (1.0f - cosv);
         float u = 1.0f - t;
         d.x = t * b->x + u * d.x;
         d.y = t * b->y + u * d.y;
         d.z = t * b->z + u * d.z;
         beamNormalize(d);
      }
      if (data->f110 > 0.0f)
      {
         d.x = rng.getFloat(-data->f110, data->f110) + d.x;
         d.y = rng.getFloat(-data->f110, data->f110) + d.y;
         d.z = rng.getFloat(-data->f110, data->f110) + d.z;
         beamNormalize(d);
      }
   }
   nodes[curNode].vel = d;
   nodes[curNode].pos = *a;
   nodes[curNode].prev = *a;
   nodes[curNode].next = *a;
   nodes[curNode].i2c = c;
   if (SimGame::get()->getManager(SimGame::SERVER) != manager)
   {
      nodes[curNode].f50 = 0.0f;
      nodes[curNode].f4c = 0.0f;
      nodes[curNode].b30 = false;
      nodes[curNode].b31 = false;
   }
}
