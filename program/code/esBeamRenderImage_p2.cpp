// Reconstruction (partial file p2 of esBeamRenderImage.cpp, retail 1.000 0x4929c4-0x492cf8: three node-update functions of ESBeam, 820 B).
// File bounds and evidence: esBeamRenderImage_p1.cpp, layout esBeamRenderImage_p.h. Names are GUESSES.
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "esBeamRenderImage_p.h"

// min as the retail code compares (a < b ? a : b, by reference; GUESS: the 1999 helper)
inline const float &bmMin(const float &a, const float &b) { return a < b ? a : b; }
inline const float &bmMax(const float &a, const float &b) { return a > b ? a : b; }

// 0x4929c4 (guess stepA, 0.2): next position of node curNode = pos + vel * min(fe8, duration); the client keeps the fraction in f50
void ESBeam::stepA()
{
   float s = bmMin(fe8, data->duration);
   nodes[curNode].next = nodes[curNode].vel;
   nodes[curNode].next *= s;
   nodes[curNode].next += nodes[curNode].pos;
   if (SimGame::get()->getManager(SimGame::SERVER) != manager)
      nodes[curNode].f50 = s / data->duration;
}

// 0x492acc (guess stepB, 0.2): the same for node nextNode with fec, clamped at 0; the client keeps the fraction in f4c
void ESBeam::stepB()
{
   float v = bmMin(fec, data->duration);
   float z = 0.0f;
   v = bmMax(v, z);
   nodes[nextNode].prev = nodes[nextNode].vel;
   nodes[nextNode].prev *= v;
   nodes[nextNode].prev += nodes[nextNode].pos;
   if (SimGame::get()->getManager(SimGame::SERVER) != manager)
      nodes[nextNode].f4c = v / data->duration;
}

// 0x492bf4 (guess setupNode, 0.2): the first node's position (origin, through the target's transform when the target type mask & 0x804200),
// its velocity (second - pos) / duration (retail holds 1.0f at 0x492cf4 in the code segment) and prev = pos
void ESBeam::setupNode()
{
   if (target)
   {
      BitSet32 t = target->typeMask();
      if (t & 0x804200)
         m_mul(origin, target->tm, &nodes->pos);
      else
         nodes->pos = origin;
   }
   nodes->vel = second;
   nodes->vel -= nodes->pos;
   nodes->vel *= 1.0f / data->duration;
   nodes->prev = nodes->pos;
}
