// Reconstruction (partial file of the Herc sources after the constructor file, Starsiege-only; retail 1.000 0x4a2e60). A contiguous run of the exact
// functions of herc_p2.cpp (read that file for the bounds and the evidence; all names are GUESSES, see herc_p.h).
#include "herc_p.h"
#include <string.h>
#include <m_mul.h>
#include "console.h"
#include "bitstream.h"
#include "streamio.h"
#include <lzhstrm.h>
#include <stdlib.h>

// 0x4a2e60 (vtable slot 62, scripting-table name getEyeTransform; Tank twin 0x430df4): the eye transform: the aim rotation at the eye offset,
// times the node transform (the eye node, else the vehicle's own node), times the vehicle transform
void Herc::getEyeTransform(TMat3F *out)
{
   if (nodeB != -1)
      ((TS::ShapeInstance *)obj594)->animateDetail(nodeB);
   TMat3F node;
   if (nodeA != -1)
      node = obj594->xformAt(nodeA);
   else
      node = obj594->xformAt(nodeIndex);
   TMat3F rm(*(EulerF *)&aimBlock, eyePos);
   TMat3F tmp;
   m_mul(rm, node, &tmp);
   m_mul(tmp, xform, out);
}

extern void vehicleAttachCamera(SimObject *cam, Vehicle *v);   // 0x406cc0 (GUESS 0.2)
extern void sub_4053d4(SimObject *o);                          // 0x4053d4 (GUESS 0.1)
