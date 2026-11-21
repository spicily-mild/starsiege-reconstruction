// Reconstruction (partial file of the middle of the Tank sources, Starsiege-only; retail 1.000 0x43296c-0x432ae0: slot 59, slot 71, sub_432a58, sub_432a80, slot 53 addForce). A contiguous run of the exact
// functions of tank_p2.cpp (read that file for the bounds and the evidence; all names are GUESSES, see tank_p.h).
#include "tank_p.h"
#include <string.h>

// 0x43296c (vtable slot 59, GUESS 0.3): build the damage lookup of the vehicle; three of its entries are cleared, and the global list is
// filled once with one entry per slot
void Tank::vfunc59()
{
   buildDamageLookup(0xd, 0x23, true);
   unk67c[0x15 - unk660] = 0;
   unk67c[0x1a - unk660] = 0;
   unk67c[0x1b - unk660] = 0;
   unk668 = &tankDamageLists;
   if (tankDamageLists.empty())
   {
      for (int i = 0; i < unk664; i++)
      {
         int z = 0;
         tankDamageLists.push_back(z);
      }
   }
}

// 0x432a30 (vtable slot 71, scripting-table name getMountPosition): the three weapon mounts 0, 1, 2 are the shape nodes -16, -18, -15
void Tank::getMountPosition(int mount, Point3F *out)
{
   switch (mount)
   {
   case 2:
      mount = -15;
      break;
   case 0:
      mount = -16;
      break;
   case 1:
      mount = -18;
      break;
   }
   Vehicle::getMountPosition(mount, out);
}

// 0x432a58 (GUESS 0.1; nothing calls it): hand out the vehicle transform, lifted by the definition's height
bool Tank::sub_432a58(SimImageTransformQuery *q)
{
   q->transform = xform;
   q->transform.p.z += def->pos48.z;
   return true;
}

// 0x432a80 (processQuery case 0x495)
bool Tank::sub_432a80(SimQuery *q)
{
   sub_46cd58(q);
   return true;
}

// 0x432a88 (SimMovement vtable slot 53, addForce): forces of kind 1 are strengthened by 2.5
bool Tank::addForce(int ftype, const Point3F &vector, bool ignoreMass)
{
   Point3F v = vector;
   if (ftype == 1)
   {
      v.x = 2.5f * v.x;
      v.y = 2.5f * v.y;
      v.z = 2.5f * v.z;
   }
   return SimMovement::addForce(ftype, v, ignoreMass);
}
