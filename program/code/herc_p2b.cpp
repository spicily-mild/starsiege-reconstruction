// Reconstruction (partial file of the Herc sources after the constructor file, Starsiege-only; retail 1.000 0x4a2b88, 0x4a2c48, 0x4a2c70). A contiguous run of the exact
// functions of herc_p2.cpp (read that file for the bounds and the evidence; all names are GUESSES, see herc_p.h).
#include "herc_p.h"
#include <string.h>
#include <m_mul.h>
#include "console.h"
#include "bitstream.h"
#include "streamio.h"
#include <lzhstrm.h>
#include <stdlib.h>

// 0x4a2b88 (vtable slot 59, GUESS 0.3; Tank twin 0x43296c): build the damage lookup of the vehicle; the entries of three parts are cleared,
// and the global list is filled once with one entry per slot
void Herc::vfunc59()
{
   buildDamageLookup(0, 0xc, 2);
   unk67c[2 - unk660] = 0;
   unk67c[3 - unk660] = 0;
   unk67c[0xc - unk660] = 0;
   unk668 = &hercDamageLists;
   if (hercDamageLists.empty())
   {
      for (int i = 0; i < unk664; i++)
      {
         int z = 0;
         hercDamageLists.push_back(z);
      }
   }
}

// 0x4a2c48 (GUESS 0.1; nothing calls it; Tank twin 0x432a58): hand out the vehicle transform, lifted by the definition's height
bool Herc::sub_4a2c48(SimImageTransformQuery *q)
{
   q->transform = xform;
   q->transform.p.z += def->pos48.z;
   return true;
}

struct Query495                          // the reply of processQuery case 0x495 (GUESS 0.2: a position at +0x50)
{
   char    pad[0x50];
   Point3F pos;
};

// 0x4a2c70 (processQuery case 0x495, GUESS 0.3): let the base answer, then hand out the position of the eye node of the shape
// instance when the vehicle is in state 3 and the nodes exist, else the query's height is kept (+0.0)
bool Herc::sub_4a2c70(SimQuery *qq)
{
   sub_46cd58(qq);
   if (unkC54 == 3 && nodeA != -1 && nodeB != -1)
   {
      ((TS::ShapeInstance *)obj594)->animateDetail(nodeB);
      ((Query495 *)qq)->pos = obj594->xformAt(nodeA).p;
   }
   else
      ((Query495 *)qq)->pos.z = 0.0f + ((Query495 *)qq)->pos.z;
   return true;
}
